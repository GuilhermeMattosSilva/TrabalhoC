#include "models/RelatorioOlheiro.h"

#include "models/Jogador.h"

RelatorioOlheiro::RelatorioOlheiro(int idOlheiro, int idJogador, QDate inicio, QDate conclusao)
    : m_idOlheiro(idOlheiro)
    , m_idJogador(idJogador)
    , m_inicio(inicio)
    , m_conclusao(conclusao)
{
}

QString RelatorioOlheiro::recomendacao() const
{
    if (!concluido())
        return {};
    if (m_potencial >= 80 && m_qualidade >= 72)
        return QStringLiteral("Contratar");
    if (m_potencial >= 80)
        return QStringLiteral("Contratar a pensar no futuro");
    if (m_qualidade >= 74)
        return QStringLiteral("Contratar como reforço imediato");
    return QStringLiteral("Não contratar");
}

bool RelatorioOlheiro::concluir(int qualidade, int potencial, qint64 valorMercado)
{
    if (concluido() || qualidade < Jogador::AVALIACAO_MINIMA || qualidade > potencial
        || potencial > Jogador::AVALIACAO_MAXIMA || valorMercado < 0)
        return false;
    m_qualidade = qualidade;
    m_potencial = potencial;
    m_valorMercado = valorMercado;
    m_estado = EstadoObservacao::Concluida;
    return true;
}
