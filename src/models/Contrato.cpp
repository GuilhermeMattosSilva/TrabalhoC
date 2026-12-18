#include "models/Contrato.h"

Contrato::Contrato(int idJogador, int idClube, QDate inicio, QDate fim,
                   qint64 salarioMensal, EstadoContrato estado)
    : m_idJogador(idJogador)
    , m_idClube(idClube)
    , m_inicio(inicio)
    , m_fim(fim)
    , m_salarioMensal(salarioMensal)
    , m_estado(estado)
{
}

bool Contrato::renovar(QDate novoFim, qint64 novoSalario)
{
    if (!ativo() || !novoFim.isValid() || novoFim < m_fim || novoSalario <= 0)
        return false;
    m_fim = novoFim;
    m_salarioMensal = novoSalario;
    return true;
}

QString Contrato::erroValidacao() const
{
    if (m_idJogador <= 0 || m_idClube <= SEM_CLUBE)
        return QStringLiteral("O contrato precisa de um jogador e de um clube.");
    if (!m_inicio.isValid() || !m_fim.isValid() || m_fim <= m_inicio)
        return QStringLiteral("A data de fim do contrato deve ser posterior à de início.");
    if (m_salarioMensal <= 0)
        return QStringLiteral("O salário mensal deve ser positivo.");
    return {};
}
