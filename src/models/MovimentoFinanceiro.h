#ifndef MOVIMENTOFINANCEIRO_H
#define MOVIMENTOFINANCEIRO_H

#include "models/Tipos.h"

#include <QDate>

// Uma linha do historico financeiro. O valor e sempre positivo:
// o tipo indica se e receita ou despesa.
class MovimentoFinanceiro
{
public:
    MovimentoFinanceiro(TipoMovimento tipo, qint64 valor, QDate data, const QString& descricao)
        : m_tipo(tipo), m_valor(valor), m_data(data), m_descricao(descricao) {}

    TipoMovimento tipo() const { return m_tipo; }
    qint64 valor() const { return m_valor; }
    QDate data() const { return m_data; }
    QString descricao() const { return m_descricao; }

    bool receita() const
    {
        return m_tipo == TipoMovimento::VendaJogador
            || m_tipo == TipoMovimento::TaxaEmprestimoRecebida;
    }

private:
    TipoMovimento m_tipo;
    qint64 m_valor; // euros
    QDate m_data;
    QString m_descricao;
};

#endif // MOVIMENTOFINANCEIRO_H
