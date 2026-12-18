#include "data/GestorDados.h"

#include "data/AuxiliarJson.h"
#include "data/ConversorFinancas.h"
#include "data/ConversorMercado.h"
#include "data/ConversorPlantel.h"
#include "services/Jogo.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QSaveFile>

namespace {
constexpr int VERSAO = 1;
}

GestorDados::GestorDados(const QString& caminho)
    : m_caminho(caminho)
{
}

bool GestorDados::existe() const
{
    return QFile::exists(m_caminho);
}

Resultado GestorDados::guardar(const Jogo& jogo) const
{
    QJsonObject raiz {
        { "versao", VERSAO },
        { "dataAtual", dataParaJson(jogo.dataAtual()) },
        { "saldoInicial", jogo.financas().financas().saldoInicial() },
        { "ultimoMesPago", dataParaJson(jogo.financas().ultimoMesPago()) },
    };
    ConversorPlantel::escrever(jogo, raiz);
    ConversorMercado::escrever(jogo, raiz);
    ConversorFinancas::escrever(jogo, raiz);

    // QSaveFile so substitui o ficheiro antigo no commit(): se a gravacao
    // falhar a meio, o jogo anterior mantem-se intacto.
    QDir().mkpath(QFileInfo(m_caminho).absolutePath());
    QSaveFile ficheiro(m_caminho);
    if (!ficheiro.open(QIODevice::WriteOnly)
        || ficheiro.write(QJsonDocument(raiz).toJson()) < 0
        || !ficheiro.commit())
        return Resultado::erro(QStringLiteral("Não foi possível gravar o jogo: %1")
                                   .arg(ficheiro.errorString()));
    return Resultado::sucesso();
}

std::unique_ptr<Jogo> GestorDados::carregar(QString& erro) const
{
    QFile ficheiro(m_caminho);
    if (!ficheiro.open(QIODevice::ReadOnly)) {
        erro = QStringLiteral("Não foi possível abrir o ficheiro: %1").arg(ficheiro.errorString());
        return nullptr;
    }
    const QJsonDocument documento = QJsonDocument::fromJson(ficheiro.readAll());
    if (!documento.isObject()) {
        erro = QStringLiteral("O ficheiro não contém JSON válido.");
        return nullptr;
    }

    const QJsonObject raiz = documento.object();
    const QDate dataAtual = dataDeJson(raiz["dataAtual"]);
    const QDate ultimoMesPago = dataDeJson(raiz["ultimoMesPago"]);
    if (raiz["versao"].toInt() != VERSAO || !dataAtual.isValid() || !ultimoMesPago.isValid()
        || !raiz["saldoInicial"].isDouble()) {
        erro = QStringLiteral("O ficheiro não é um jogo gravado por esta versão.");
        return nullptr;
    }

    auto jogo = std::make_unique<Jogo>(dataAtual, raiz["saldoInicial"].toInteger(), ultimoMesPago);
    // O plantel vem primeiro: os outros dados referem jogadores e clubes.
    for (auto ler : { ConversorPlantel::ler, ConversorMercado::ler, ConversorFinancas::ler }) {
        const Resultado resultado = ler(raiz, *jogo);
        if (!resultado.ok()) {
            erro = resultado.mensagem();
            return nullptr;
        }
    }
    erro = jogo->erroConsistencia();
    return erro.isEmpty() ? std::move(jogo) : nullptr;
}
