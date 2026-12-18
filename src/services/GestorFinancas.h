#ifndef GESTORFINANCAS_H
#define GESTORFINANCAS_H

#include "models/Contrato.h"
#include "models/Emprestimo.h"
#include "models/Financas.h"
#include "services/Resultado.h"

// Unico ponto de entrada para mexer no dinheiro do nosso clube.
class GestorFinancas
{
public:
    // Os salarios do mes de "inicio" consideram-se pagos: a primeira
    // cobranca acontece quando o jogo entrar no mes seguinte.
    GestorFinancas(qint64 saldoInicial, QDate inicio);

    const Financas& financas() const { return m_financas; }
    qint64 saldo() const { return m_financas.saldo(); }

    bool podeDebitar(qint64 valor) const;
    Resultado registarMovimento(TipoMovimento tipo, qint64 valor, QDate data,
                                const QString& descricao);

    // Salarios que o nosso clube paga por mes, ja com a divisao dos emprestimos.
    // Recebe as listas para nao depender dos outros gestores.
    static qint64 massaSalarial(const QVector<Contrato>& contratos,
                                const QVector<Emprestimo>& emprestimos);

    // Cobra os salarios uma unica vez por mes; repetir no mesmo mes da erro.
    Resultado pagarSalarios(qint64 total, QDate data);
    QDate ultimoMesPago() const { return m_ultimoMesPago; }

private:
    Financas m_financas;
    QDate m_ultimoMesPago; // sempre o dia 1
};

#endif // GESTORFINANCAS_H
