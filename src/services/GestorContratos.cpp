#include "services/GestorContratos.h"

#include "services/GestorPlantel.h"

namespace {
constexpr int DIAS_AVISO_VENCIMENTO = 180;

Resultado semContrato()
{
    return Resultado::erro(QStringLiteral("O jogador não tem um contrato ativo."));
}
}

GestorContratos::GestorContratos(const GestorPlantel& plantel)
    : m_plantel(plantel)
{
}

Resultado GestorContratos::criarContrato(int idJogador, int idClube, QDate inicio,
                                         QDate fim, qint64 salario)
{
    return adicionarContrato(Contrato(idJogador, idClube, inicio, fim, salario));
}

Resultado GestorContratos::adicionarContrato(const Contrato& contrato)
{
    const QString erro = contrato.erroValidacao();
    if (!erro.isEmpty())
        return Resultado::erro(erro);
    if (!m_plantel.buscarJogador(contrato.idJogador()))
        return Resultado::erro(QStringLiteral("O jogador do contrato não existe."));
    if (!m_plantel.buscarClube(contrato.idClube()))
        return Resultado::erro(QStringLiteral("O clube do contrato não existe."));
    if (contrato.ativo() && contratoAtivo(contrato.idJogador()))
        return Resultado::erro(QStringLiteral("O jogador já tem um contrato ativo."));
    m_contratos.append(contrato);
    return Resultado::sucesso();
}

Resultado GestorContratos::renovarContrato(int idJogador, QDate novoFim, qint64 novoSalario)
{
    Contrato* contrato = encontrarAtivo(idJogador);
    if (!contrato)
        return semContrato();
    if (!contrato->renovar(novoFim, novoSalario))
        return Resultado::erro(QStringLiteral("A nova data não pode ser anterior à atual "
                                              "e o salário deve ser positivo."));
    return Resultado::sucesso();
}

Resultado GestorContratos::terminarContrato(int idJogador)
{
    Contrato* contrato = encontrarAtivo(idJogador);
    if (!contrato)
        return semContrato();
    contrato->terminar();
    return Resultado::sucesso();
}

QVector<int> GestorContratos::terminarVencidos(QDate data)
{
    QVector<int> jogadores;
    for (Contrato& contrato : m_contratos) {
        if (contrato.ativo() && contrato.fim() < data) {
            contrato.terminar();
            jogadores.append(contrato.idJogador());
        }
    }
    return jogadores;
}

const Contrato* GestorContratos::contratoAtivo(int idJogador) const
{
    for (const Contrato& contrato : m_contratos) {
        if (contrato.ativo() && contrato.idJogador() == idJogador)
            return &contrato;
    }
    return nullptr;
}

bool GestorContratos::venceEmBreve(const Contrato& contrato, QDate data)
{
    return contrato.ativo() && data.daysTo(contrato.fim()) <= DIAS_AVISO_VENCIMENTO;
}

Contrato* GestorContratos::encontrarAtivo(int idJogador)
{
    for (Contrato& contrato : m_contratos) {
        if (contrato.ativo() && contrato.idJogador() == idJogador)
            return &contrato;
    }
    return nullptr;
}
