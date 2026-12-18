#include "models/Emprestimo.h"

Emprestimo::Emprestimo(int idJogador, int idClubeOrigem, int idClubeDestino, QDate inicio,
                       QDate fim, qint64 taxa, int percentagemDestino, EstadoEmprestimo estado)
    : m_idJogador(idJogador)
    , m_idClubeOrigem(idClubeOrigem)
    , m_idClubeDestino(idClubeDestino)
    , m_inicio(inicio)
    , m_fim(fim)
    , m_taxa(taxa)
    , m_percentagemDestino(percentagemDestino)
    , m_estado(estado)
{
}

QString Emprestimo::erroValidacao() const
{
    if (m_idJogador <= 0 || m_idClubeOrigem <= SEM_CLUBE || m_idClubeDestino <= SEM_CLUBE)
        return QStringLiteral("O empréstimo precisa de um jogador e de dois clubes.");
    if (m_idClubeOrigem == m_idClubeDestino)
        return QStringLiteral("Os clubes de origem e de destino devem ser diferentes.");
    if (!m_inicio.isValid() || !m_fim.isValid() || m_fim <= m_inicio)
        return QStringLiteral("A data de fim do empréstimo deve ser posterior à de início.");
    if (m_taxa < 0)
        return QStringLiteral("A taxa de empréstimo não pode ser negativa.");
    if (m_percentagemDestino < 0 || m_percentagemDestino > 100)
        return QStringLiteral("A percentagem do salário deve estar entre 0 e 100.");
    return {};
}
