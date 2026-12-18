#include "ui/plantel/PaginaContratos.h"

#include "services/Jogo.h"
#include "ui/Componentes.h"
#include "ui/plantel/DialogoContrato.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

namespace {
// Pela ordem em que aparecem na lista de filtros.
enum Filtro { Ativos, AVencer, Terminados, Todos };
}

PaginaContratos::PaginaContratos(Jogo& jogo, QWidget *parent)
    : Pagina(jogo, parent)
{
    m_filtro = new QComboBox(this);
    m_filtro->addItems({ "Ativos", "A vencer em 6 meses", "Terminados", "Todos" });

    m_tabela = new QTableWidget(this);
    prepararTabela(m_tabela, { "Jogador", "Início", "Fim", "Salário mensal", "Estado" }, 0);

    m_botaoRenovar = new QPushButton("Renovar ou alterar salário", this);
    m_botaoRenovar->setEnabled(false);

    auto *acoes = new QHBoxLayout;
    acoes->addWidget(m_botaoRenovar);
    acoes->addStretch();
    acoes->addWidget(new QLabel("Mostrar:", this));
    acoes->addWidget(m_filtro);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("<h2>Contratos</h2>", this));
    layout->addWidget(m_tabela);
    layout->addLayout(acoes);

    connect(m_filtro, &QComboBox::currentIndexChanged, this, &PaginaContratos::atualizar);
    connect(m_tabela, &QTableWidget::itemSelectionChanged, this,
            [this] { m_botaoRenovar->setEnabled(idSelecionado(m_tabela) != 0); });
    connect(m_botaoRenovar, &QPushButton::clicked, this, &PaginaContratos::renovar);
}

void PaginaContratos::atualizar()
{
    const int filtro = m_filtro->currentIndex();
    QVector<LinhaTabela> linhas;
    for (const Contrato& c : m_jogo.contratos().contratos()) {
        const bool venceEmBreve = GestorContratos::venceEmBreve(c, m_jogo.dataAtual());
        if (c.idClube() != ID_NOSSO_CLUBE
            || (filtro == Ativos && !c.ativo())
            || (filtro == AVencer && !venceEmBreve)
            || (filtro == Terminados && c.ativo()))
            continue;
        // So os contratos ativos se podem renovar; os outros ficam sem ID.
        linhas.append({ c.ativo() ? c.idJogador() : 0,
                        { nomeJogador(c.idJogador()), textoData(c.inicio()), textoData(c.fim()),
                          textoEuros(c.salarioMensal()),
                          venceEmBreve ? "Vence em breve" : paraTexto(c.estado()) } });
    }
    preencherTabela(m_tabela, linhas);
    m_botaoRenovar->setEnabled(false);
}

void PaginaContratos::renovar()
{
    const int id = idSelecionado(m_tabela);
    const Contrato* contrato = m_jogo.contratos().contratoAtivo(id);
    if (!contrato)
        return;
    DialogoContrato dialogo("Renovar contrato",
                            "Contrato de " + nomeJogador(id)
                                + "\nPara alterar só o salário, mantém a data.",
                            contrato->fim(), contrato->fim(), contrato->salarioMensal(), this);
    if (dialogo.exec() == QDialog::Accepted)
        concluir(m_jogo.contratos().renovarContrato(id, dialogo.fim(), dialogo.salario()));
}
