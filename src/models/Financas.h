#ifndef FINANCAS_H
#define FINANCAS_H

#include "models/MovimentoFinanceiro.h"

#include <QVector>

// Saldo do clube e os movimentos que o explicam. O saldo so muda com um
// movimento, por isso: saldo = saldo inicial + receitas - despesas.
class Financas
{
public:
    explicit Financas(qint64 saldoInicial);

    qint64 saldoInicial() const { return m_saldoInicial; }
    qint64 saldo() const { return m_saldo; }
    const QVector<MovimentoFinanceiro>& movimentos() const { return m_movimentos; }

    qint64 totalReceitas() const;
    qint64 totalDespesas() const;

    // Devolvem false, sem alterar nada, se o movimento for do sentido errado
    // ou invalido. Debitar tambem falha sem saldo, exceto para os salarios,
    // que sao obrigatorios e podem deixar o saldo negativo.
    bool creditar(const MovimentoFinanceiro& movimento);
    bool debitar(const MovimentoFinanceiro& movimento);

private:
    qint64 m_saldoInicial;
    qint64 m_saldo;
    QVector<MovimentoFinanceiro> m_movimentos;
};

#endif // FINANCAS_H
