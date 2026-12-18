#include "ui/financas/PaginaOlheiros.h"

#include "services/Jogo.h"
#include "ui/Componentes.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

PaginaOlheiros::PaginaOlheiros(Jogo& jogo, QWidget *parent)
    : Pagina(jogo, parent)
{
    m_olheiros = new QTableWidget(this);
    prepararTabela(m_olheiros, { "Nome", "Especialidade", "Custo por observação", "Duração",
                                 "Capacidade", "Estado" }, 0);
    m_relatorios = new QTableWidget(this);
    prepararTabela(m_relatorios, { "Jogador", "Olheiro", "Conclusão", "Qualidade", "Potencial",
                                   "Valor", "Recomendação" }, 6);

    m_botaoContratar = new QPushButton("Contratar olheiro", this);
    m_jogador = new QComboBox(this);
    m_botaoObservar = new QPushButton("Iniciar observação", this);

    auto *acoes = new QHBoxLayout;
    acoes->addWidget(m_botaoContratar);
    acoes->addStretch();
    acoes->addWidget(new QLabel("Jogador a observar:", this));
    acoes->addWidget(m_jogador);
    acoes->addWidget(m_botaoObservar);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("<h2>Olheiros</h2>", this));
    layout->addWidget(m_olheiros, 2);
    layout->addLayout(acoes);
    layout->addWidget(new QLabel("<h3>Relatórios</h3>", this));
    layout->addWidget(m_relatorios, 3);

    connect(m_olheiros, &QTableWidget::itemSelectionChanged, this, &PaginaOlheiros::atualizarBotoes);
    connect(m_botaoContratar, &QPushButton::clicked, this, &PaginaOlheiros::contratar);
    connect(m_botaoObservar, &QPushButton::clicked, this, &PaginaOlheiros::observar);
}

void PaginaOlheiros::atualizar()
{
    const GestorOlheiros& gestor = m_jogo.olheiros();

    QVector<LinhaTabela> linhas;
    for (const Olheiro& o : gestor.olheiros()) {
        const QString estado = !o.contratado() ? "Por contratar"
            : gestor.ocupado(o.id())           ? "Em observação"
                                               : "Disponível";
        linhas.append({ o.id(), { o.nome(), paraTexto(o.especialidade()),
                                  textoEuros(o.custoObservacao()),
                                  QString("%1 sem.").arg(o.duracaoSemanas()),
                                  QString::number(o.capacidade()), estado } });
    }
    preencherTabela(m_olheiros, linhas);

    // Os relatorios mais recentes aparecem primeiro.
    linhas.clear();
    for (const RelatorioOlheiro& r : gestor.relatorios()) {
        const bool pronto = r.concluido();
        linhas.prepend({ 0, { nomeJogador(r.idJogador()),
                              gestor.buscarOlheiro(r.idOlheiro())->nome(),
                              textoData(r.conclusao()),
                              pronto ? QString::number(r.qualidade()) : "-",
                              pronto ? QString::number(r.potencial()) : "-",
                              pronto ? textoEuros(r.valorMercado()) : "-",
                              pronto ? r.recomendacao() : paraTexto(r.estado()) } });
    }
    preencherTabela(m_relatorios, linhas);

    // Refaz a lista de jogadores sem perder a escolha atual.
    const QVariant escolhido = m_jogador->currentData();
    m_jogador->clear();
    for (const Jogador& j : m_jogo.plantel().pesquisar({})) {
        if (j.idClubeAtual() != ID_NOSSO_CLUBE)
            m_jogador->addItem(QString("%1 (%2)").arg(j.nome(), paraTexto(j.posicao())), j.id());
    }
    m_jogador->setCurrentIndex(qMax(0, m_jogador->findData(escolhido)));
    atualizarBotoes();
}

void PaginaOlheiros::contratar()
{
    concluir(m_jogo.olheiros().contratar(idSelecionado(m_olheiros)));
}

void PaginaOlheiros::observar()
{
    const Olheiro* olheiro = m_jogo.olheiros().buscarOlheiro(idSelecionado(m_olheiros));
    const int idJogador = m_jogador->currentData().toInt();
    if (!olheiro)
        return;
    const int idOlheiro = olheiro->id();
    if (confirmar(this, "Iniciar observação",
                  QString("%1 vai observar %2 por %3.")
                      .arg(olheiro->nome(), nomeJogador(idJogador),
                           textoEuros(olheiro->custoObservacao())), "Iniciar"))
        concluir(m_jogo.olheiros().iniciarObservacao(idOlheiro, idJogador, m_jogo.dataAtual()));
}

void PaginaOlheiros::atualizarBotoes()
{
    const Olheiro* olheiro = m_jogo.olheiros().buscarOlheiro(idSelecionado(m_olheiros));
    m_botaoContratar->setEnabled(olheiro && !olheiro->contratado());
    m_botaoObservar->setEnabled(olheiro && olheiro->contratado()
                                && !m_jogo.olheiros().ocupado(olheiro->id()));
}
