#include "services/GestorOlheiros.h"

#include "services/GestorFinancas.h"
#include "services/GestorPlantel.h"

#include <QRandomGenerator>
#include <algorithm>

namespace {
// Valor real com um desvio aleatorio ate "margem" pontos, dentro dos limites.
int estimar(int valorReal, int margem)
{
    const int desvio = QRandomGenerator::global()->bounded(-margem, margem + 1);
    return std::clamp(valorReal + desvio, Jogador::AVALIACAO_MINIMA, Jogador::AVALIACAO_MAXIMA);
}
}

GestorOlheiros::GestorOlheiros(const GestorPlantel& plantel, GestorFinancas& financas)
    : m_plantel(plantel)
    , m_financas(financas)
{
}

Resultado GestorOlheiros::adicionarOlheiro(const Olheiro& olheiro)
{
    const QString erro = olheiro.erroValidacao();
    if (!erro.isEmpty())
        return Resultado::erro(erro);
    if (buscarOlheiro(olheiro.id()))
        return Resultado::erro(QStringLiteral("Já existe um olheiro com o ID %1.").arg(olheiro.id()));
    m_olheiros.append(olheiro);
    return Resultado::sucesso();
}

Resultado GestorOlheiros::contratar(int idOlheiro)
{
    for (Olheiro& olheiro : m_olheiros) {
        if (olheiro.id() != idOlheiro)
            continue;
        if (olheiro.contratado())
            return Resultado::erro(QStringLiteral("O olheiro já está contratado."));
        olheiro.contratar();
        return Resultado::sucesso();
    }
    return Resultado::erro(QStringLiteral("O olheiro não existe."));
}

Resultado GestorOlheiros::iniciarObservacao(int idOlheiro, int idJogador, QDate data)
{
    const Olheiro* olheiro = buscarOlheiro(idOlheiro);
    if (!olheiro || !olheiro->contratado())
        return Resultado::erro(QStringLiteral("É preciso contratar o olheiro primeiro."));
    if (ocupado(idOlheiro))
        return Resultado::erro(QStringLiteral("O olheiro já tem uma observação em curso."));
    const Jogador* jogador = m_plantel.buscarJogador(idJogador);
    if (!jogador)
        return Resultado::erro(QStringLiteral("O jogador não existe."));
    if (jogador->idClubeAtual() == ID_NOSSO_CLUBE)
        return Resultado::erro(QStringLiteral("Só se observam jogadores de fora do nosso clube."));
    for (const RelatorioOlheiro& relatorio : m_relatorios) {
        if (!relatorio.concluido() && relatorio.idJogador() == idJogador)
            return Resultado::erro(QStringLiteral("O jogador já está a ser observado."));
    }

    const Resultado pagamento = m_financas.registarMovimento(
        TipoMovimento::Observacao, olheiro->custoObservacao(), data,
        QStringLiteral("%1 observa %2").arg(olheiro->nome(), jogador->nome()));
    if (!pagamento.ok())
        return pagamento;

    m_relatorios.append(RelatorioOlheiro(idOlheiro, idJogador, data,
                                         data.addDays(7 * olheiro->duracaoSemanas())));
    return Resultado::sucesso();
}

QVector<int> GestorOlheiros::concluirObservacoes(QDate data)
{
    QVector<int> observados;
    for (RelatorioOlheiro& relatorio : m_relatorios) {
        if (relatorio.concluido() || relatorio.conclusao() > data)
            continue;
        const Olheiro* olheiro = buscarOlheiro(relatorio.idOlheiro());
        const Jogador* jogador = m_plantel.buscarJogador(relatorio.idJogador());
        const int margem = olheiro->margemErro(jogador->posicao());
        const int qualidade = estimar(jogador->qualidade(), margem);
        // O potencial estimado nunca pode ficar abaixo da qualidade estimada.
        const int potencial = std::max(qualidade, estimar(jogador->potencial(), margem));
        relatorio.concluir(qualidade, potencial, jogador->valorMercado());
        observados.append(jogador->id());
    }
    return observados;
}

bool GestorOlheiros::ocupado(int idOlheiro) const
{
    for (const RelatorioOlheiro& relatorio : m_relatorios) {
        if (!relatorio.concluido() && relatorio.idOlheiro() == idOlheiro)
            return true;
    }
    return false;
}

const Olheiro* GestorOlheiros::buscarOlheiro(int id) const
{
    for (const Olheiro& olheiro : m_olheiros) {
        if (olheiro.id() == id)
            return &olheiro;
    }
    return nullptr;
}

const RelatorioOlheiro* GestorOlheiros::ultimoRelatorio(int idJogador) const
{
    const RelatorioOlheiro* ultimo = nullptr;
    for (const RelatorioOlheiro& relatorio : m_relatorios) {
        if (relatorio.concluido() && relatorio.idJogador() == idJogador
            && (!ultimo || relatorio.conclusao() >= ultimo->conclusao()))
            ultimo = &relatorio;
    }
    return ultimo;
}

Resultado GestorOlheiros::restaurarRelatorio(const RelatorioOlheiro& relatorio)
{
    if (!buscarOlheiro(relatorio.idOlheiro()) || !m_plantel.buscarJogador(relatorio.idJogador()))
        return Resultado::erro(QStringLiteral("Um relatório refere um olheiro ou jogador inexistente."));
    if (!relatorio.inicio().isValid() || !relatorio.conclusao().isValid())
        return Resultado::erro(QStringLiteral("Um relatório tem datas inválidas."));
    if (!relatorio.concluido() && ocupado(relatorio.idOlheiro()))
        return Resultado::erro(QStringLiteral("Um olheiro tem duas observações em curso."));
    m_relatorios.append(relatorio);
    return Resultado::sucesso();
}
