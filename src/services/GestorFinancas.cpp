#include "services/GestorFinancas.h"

namespace {
QDate primeiroDiaDoMes(QDate data)
{
    return QDate(data.year(), data.month(), 1);
}

const Emprestimo* emprestimoAtivo(const QVector<Emprestimo>& emprestimos, int idJogador)
{
    for (const Emprestimo& emprestimo : emprestimos) {
        if (emprestimo.ativo() && emprestimo.idJogador() == idJogador)
            return &emprestimo;
    }
    return nullptr;
}
}

GestorFinancas::GestorFinancas(qint64 saldoInicial, QDate inicio)
    : m_financas(saldoInicial)
    , m_ultimoMesPago(primeiroDiaDoMes(inicio))
{
}

bool GestorFinancas::podeDebitar(qint64 valor) const
{
    return valor >= 0 && valor <= m_financas.saldo();
}

Resultado GestorFinancas::registarMovimento(TipoMovimento tipo, qint64 valor, QDate data,
                                            const QString& descricao)
{
    if (valor <= 0)
        return Resultado::erro(QStringLiteral("O valor do movimento deve ser positivo."));
    if (!data.isValid())
        return Resultado::erro(QStringLiteral("A data do movimento não é válida."));

    const MovimentoFinanceiro movimento(tipo, valor, data, descricao);
    const bool registado = movimento.receita() ? m_financas.creditar(movimento)
                                               : m_financas.debitar(movimento);
    return registado ? Resultado::sucesso()
                     : Resultado::erro(QStringLiteral("Saldo insuficiente."));
}

qint64 GestorFinancas::massaSalarial(const QVector<Contrato>& contratos,
                                     const QVector<Emprestimo>& emprestimos)
{
    qint64 total = 0;
    for (const Contrato& contrato : contratos) {
        if (!contrato.ativo())
            continue;
        const qint64 salario = contrato.salarioMensal();
        const Emprestimo* emprestimo = emprestimoAtivo(emprestimos, contrato.idJogador());

        if (contrato.idClube() == ID_NOSSO_CLUBE)
            total += emprestimo ? emprestimo->parteOrigem(salario) : salario;
        else if (emprestimo && emprestimo->idClubeDestino() == ID_NOSSO_CLUBE)
            total += emprestimo->parteDestino(salario);
    }
    return total;
}

Resultado GestorFinancas::pagarSalarios(qint64 total, QDate data)
{
    const QDate mes = primeiroDiaDoMes(data);
    if (mes <= m_ultimoMesPago)
        return Resultado::erro(QStringLiteral("Os salários deste mês já foram pagos."));

    if (total > 0) {
        const Resultado resultado = registarMovimento(TipoMovimento::Salarios, total, data,
                                                      QStringLiteral("Salários do plantel"));
        if (!resultado.ok())
            return resultado;
    }
    m_ultimoMesPago = mes;
    return Resultado::sucesso();
}
