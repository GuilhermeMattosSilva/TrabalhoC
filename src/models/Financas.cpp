#include "models/Financas.h"

Financas::Financas(qint64 saldoInicial)
    : m_saldoInicial(saldoInicial)
    , m_saldo(saldoInicial)
{
}

qint64 Financas::totalReceitas() const
{
    qint64 total = 0;
    for (const MovimentoFinanceiro& movimento : m_movimentos) {
        if (movimento.receita())
            total += movimento.valor();
    }
    return total;
}

qint64 Financas::totalDespesas() const
{
    return m_saldoInicial + totalReceitas() - m_saldo;
}

bool Financas::creditar(const MovimentoFinanceiro& movimento)
{
    if (!movimento.receita() || movimento.valor() <= 0)
        return false;
    m_saldo += movimento.valor();
    m_movimentos.append(movimento);
    return true;
}

bool Financas::debitar(const MovimentoFinanceiro& movimento)
{
    if (movimento.receita() || movimento.valor() <= 0)
        return false;
    if (movimento.tipo() != TipoMovimento::Salarios && movimento.valor() > m_saldo)
        return false;
    m_saldo -= movimento.valor();
    m_movimentos.append(movimento);
    return true;
}
