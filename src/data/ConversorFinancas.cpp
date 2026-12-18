#include "data/ConversorFinancas.h"

#include "data/AuxiliarJson.h"
#include "services/Jogo.h"

void ConversorFinancas::escrever(const Jogo& jogo, QJsonObject& raiz)
{
    QJsonArray movimentos;
    for (const MovimentoFinanceiro& m : jogo.financas().financas().movimentos()) {
        movimentos.append(QJsonObject {
            { "tipo", paraTexto(m.tipo()) },
            { "valor", m.valor() },
            { "data", dataParaJson(m.data()) },
            { "descricao", m.descricao() },
        });
    }
    raiz["movimentos"] = movimentos;

    QJsonArray olheiros;
    for (const Olheiro& o : jogo.olheiros().olheiros()) {
        olheiros.append(QJsonObject {
            { "id", o.id() },
            { "nome", o.nome() },
            { "especialidade", paraTexto(o.especialidade()) },
            { "custoObservacao", o.custoObservacao() },
            { "duracaoSemanas", o.duracaoSemanas() },
            { "capacidade", o.capacidade() },
            { "contratado", o.contratado() },
        });
    }
    raiz["olheiros"] = olheiros;

    QJsonArray relatorios;
    for (const RelatorioOlheiro& r : jogo.olheiros().relatorios()) {
        relatorios.append(QJsonObject {
            { "idOlheiro", r.idOlheiro() },
            { "idJogador", r.idJogador() },
            { "inicio", dataParaJson(r.inicio()) },
            { "conclusao", dataParaJson(r.conclusao()) },
            { "estado", paraTexto(r.estado()) },
            { "qualidade", r.qualidade() },
            { "potencial", r.potencial() },
            { "valorMercado", r.valorMercado() },
        });
    }
    raiz["relatorios"] = relatorios;
}

Resultado ConversorFinancas::ler(const QJsonObject& raiz, Jogo& jogo)
{
    // O saldo nao e lido: volta a ser calculado a partir dos movimentos.
    Resultado resultado = lerLista(raiz, "movimentos", [&jogo](const QJsonObject& o) {
        const auto tipo = valorDeTexto(o["tipo"].toString(), todosOsTiposMovimento());
        if (!tipo)
            return Resultado::erro(QStringLiteral("tipo desconhecido."));
        return jogo.financas().registarMovimento(*tipo, o["valor"].toInteger(),
                                                 dataDeJson(o["data"]), o["descricao"].toString());
    });
    if (!resultado.ok())
        return resultado;

    resultado = lerLista(raiz, "olheiros", [&jogo](const QJsonObject& o) {
        const auto especialidade
            = valorDeTexto(o["especialidade"].toString(), todasAsEspecialidades());
        if (!especialidade)
            return Resultado::erro(QStringLiteral("especialidade desconhecida."));
        return jogo.olheiros().adicionarOlheiro(
            Olheiro(o["id"].toInt(), o["nome"].toString(), *especialidade,
                    o["custoObservacao"].toInteger(), o["duracaoSemanas"].toInt(),
                    o["capacidade"].toInt(), o["contratado"].toBool()));
    });
    if (!resultado.ok())
        return resultado;

    return lerLista(raiz, "relatorios", [&jogo](const QJsonObject& o) {
        const auto estado = valorDeTexto(o["estado"].toString(), todosOsEstadosObservacao());
        if (!estado)
            return Resultado::erro(QStringLiteral("estado desconhecido."));
        RelatorioOlheiro relatorio(o["idOlheiro"].toInt(), o["idJogador"].toInt(),
                                   dataDeJson(o["inicio"]), dataDeJson(o["conclusao"]));
        if (*estado == EstadoObservacao::Concluida
            && !relatorio.concluir(o["qualidade"].toInt(), o["potencial"].toInt(),
                                   o["valorMercado"].toInteger(-1)))
            return Resultado::erro(QStringLiteral("avaliação inválida."));
        return jogo.olheiros().restaurarRelatorio(relatorio);
    });
}
