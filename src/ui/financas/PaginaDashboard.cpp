#include "ui/financas/PaginaDashboard.h"

#include "services/Jogo.h"
#include "ui/Componentes.h"

#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QTableWidget>
#include <QVBoxLayout>

PaginaDashboard::PaginaDashboard(Jogo& jogo, QWidget *parent)
    : Pagina(jogo, parent)
{
    auto *grelha = new QGridLayout;
    m_saldo = criarIndicador(grelha, 0, "Saldo disponível");
    m_receitas = criarIndicador(grelha, 1, "Receitas");
    m_despesas = criarIndicador(grelha, 2, "Despesas");
    m_salarios = criarIndicador(grelha, 3, "Salários por mês");
    m_observacoes = criarIndicador(grelha, 4, "Observações de olheiros");
    m_vencimentos = criarIndicador(grelha, 5, "Contratos a vencer em 6 meses");

    m_movimentos = new QTableWidget(this);
    prepararTabela(m_movimentos, { "Data", "Tipo", "Descrição", "Valor" }, 2);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("<h2>Dashboard</h2>", this));
    layout->addLayout(grelha);
    layout->addWidget(new QLabel("<h3>Histórico financeiro</h3>", this));
    layout->addWidget(m_movimentos, 1);
}

QLabel *PaginaDashboard::criarIndicador(QGridLayout *grelha, int posicao, const QString& titulo)
{
    constexpr int COLUNAS = 3;
    auto *moldura = new QFrame(this);
    moldura->setFrameShape(QFrame::StyledPanel);
    auto *valor = new QLabel(moldura);
    QFont letra = valor->font();
    letra.setPointSize(letra.pointSize() + 6);
    letra.setBold(true);
    valor->setFont(letra);

    auto *layout = new QVBoxLayout(moldura);
    layout->addWidget(new QLabel(titulo, moldura));
    layout->addWidget(valor);
    grelha->addWidget(moldura, posicao / COLUNAS, posicao % COLUNAS);
    return valor;
}

void PaginaDashboard::atualizar()
{
    const Financas& financas = m_jogo.financas().financas();
    m_saldo->setText(textoEuros(financas.saldo()));
    m_receitas->setText(textoEuros(financas.totalReceitas()));
    m_despesas->setText(textoEuros(financas.totalDespesas()));
    m_salarios->setText(textoEuros(m_jogo.massaSalarial()));
    m_observacoes->setText(QString::number(m_jogo.olheiros().relatorios().size()));

    int aVencer = 0;
    for (const Contrato& contrato : m_jogo.contratos().contratos()) {
        if (contrato.idClube() == ID_NOSSO_CLUBE
            && GestorContratos::venceEmBreve(contrato, m_jogo.dataAtual()))
            ++aVencer;
    }
    m_vencimentos->setText(QString::number(aVencer));

    // Os movimentos mais recentes aparecem primeiro.
    QVector<LinhaTabela> linhas;
    for (const MovimentoFinanceiro& m : financas.movimentos()) {
        const qint64 valor = m.receita() ? m.valor() : -m.valor();
        linhas.prepend({ 0, { textoData(m.data()), paraTexto(m.tipo()), m.descricao(),
                              (m.receita() ? "+" : "") + textoEuros(valor) } });
    }
    preencherTabela(m_movimentos, linhas);
}
