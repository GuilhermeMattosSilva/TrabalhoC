#include "ui/plantel/PaginaPlantel.h"

#include "services/Jogo.h"
#include "ui/Componentes.h"
#include "ui/plantel/DialogoContrato.h"
#include "ui/plantel/DialogoJogador.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

namespace {
QString textoSituacao(Situacao situacao)
{
    switch (situacao) {
    case Situacao::NoClube:  return "No clube";
    case Situacao::Cedido:   return "Cedido";
    case Situacao::Recebido: return "Recebido";
    case Situacao::DeFora:   break;
    }
    return "De fora";
}
}

PaginaPlantel::PaginaPlantel(Jogo& jogo, QWidget *parent)
    : Pagina(jogo, parent)
{
    m_pesquisa = new QLineEdit(this);
    m_pesquisa->setPlaceholderText("Pesquisar por nome...");
    m_pesquisa->setClearButtonEnabled(true);

    // As opcoes "Todas" e "Todos" nao tem dados associados.
    m_filtroPosicao = new QComboBox(this);
    m_filtroPosicao->addItem("Todas as posições");
    for (Posicao posicao : todasAsPosicoes())
        m_filtroPosicao->addItem(paraTexto(posicao), static_cast<int>(posicao));

    m_filtroSituacao = new QComboBox(this);
    m_filtroSituacao->addItem("Todos os estados");
    for (Situacao situacao : { Situacao::NoClube, Situacao::Cedido, Situacao::Recebido })
        m_filtroSituacao->addItem(textoSituacao(situacao), static_cast<int>(situacao));

    auto *filtros = new QHBoxLayout;
    filtros->addWidget(m_pesquisa, 1);
    filtros->addWidget(m_filtroPosicao);
    filtros->addWidget(m_filtroSituacao);

    m_tabela = new QTableWidget(this);
    prepararTabela(m_tabela, { "Nome", "Idade", "Posição", "Valor", "Salário",
                               "Qualidade", "Potencial", "Estado" }, 0);

    auto *botaoAdicionar = new QPushButton("Adicionar", this);
    m_botaoEditar = new QPushButton("Editar", this);
    m_botaoRemover = new QPushButton("Remover", this);
    m_botaoDetalhes = new QPushButton("Ver detalhes", this);
    m_total = new QLabel(this);

    auto *acoes = new QHBoxLayout;
    acoes->addWidget(botaoAdicionar);
    acoes->addWidget(m_botaoEditar);
    acoes->addWidget(m_botaoRemover);
    acoes->addWidget(m_botaoDetalhes);
    acoes->addStretch();
    acoes->addWidget(m_total);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("<h2>Plantel</h2>", this));
    layout->addLayout(filtros);
    layout->addWidget(m_tabela);
    layout->addLayout(acoes);

    connect(m_pesquisa, &QLineEdit::textChanged, this, &PaginaPlantel::atualizar);
    connect(m_filtroPosicao, &QComboBox::currentIndexChanged, this, &PaginaPlantel::atualizar);
    connect(m_filtroSituacao, &QComboBox::currentIndexChanged, this, &PaginaPlantel::atualizar);
    connect(m_tabela, &QTableWidget::itemSelectionChanged, this, &PaginaPlantel::atualizarBotoes);
    connect(m_tabela, &QTableWidget::cellDoubleClicked, this, &PaginaPlantel::verDetalhes);
    connect(botaoAdicionar, &QPushButton::clicked, this, &PaginaPlantel::adicionar);
    connect(m_botaoEditar, &QPushButton::clicked, this, &PaginaPlantel::editar);
    connect(m_botaoRemover, &QPushButton::clicked, this, &PaginaPlantel::remover);
    connect(m_botaoDetalhes, &QPushButton::clicked, this, &PaginaPlantel::verDetalhes);
}

void PaginaPlantel::atualizar()
{
    FiltroJogadores filtro;
    filtro.nome = m_pesquisa->text();
    if (m_filtroPosicao->currentData().isValid())
        filtro.posicao = static_cast<Posicao>(m_filtroPosicao->currentData().toInt());
    const QVariant situacaoEscolhida = m_filtroSituacao->currentData();

    QVector<LinhaTabela> linhas;
    for (const Jogador& j : m_jogo.plantel().pesquisar(filtro)) {
        const Situacao situacao = m_jogo.situacao(j);
        if (situacao == Situacao::DeFora)
            continue;
        if (situacaoEscolhida.isValid() && situacaoEscolhida.toInt() != static_cast<int>(situacao))
            continue;
        const Contrato* contrato = m_jogo.contratos().contratoAtivo(j.id());
        linhas.append({ j.id(),
                        { j.nome(), QString::number(j.idade()), paraTexto(j.posicao()),
                          textoEuros(j.valorMercado()),
                          contrato ? textoEuros(contrato->salarioMensal()) : "-",
                          QString::number(j.qualidade()), QString::number(j.potencial()),
                          textoSituacao(situacao) } });
    }
    preencherTabela(m_tabela, linhas);
    m_total->setText(QString("Jogadores apresentados: %1").arg(linhas.size()));
    atualizarBotoes();
}

void PaginaPlantel::adicionar()
{
    const Jogador novo(m_jogo.plantel().proximoIdJogador(), "", 18, Posicao::GR, 0, 50, 50);
    DialogoJogador ficha("Adicionar jogador", novo, this);
    if (ficha.exec() != QDialog::Accepted)
        return;

    const QDate hoje = m_jogo.dataAtual();
    DialogoContrato contrato("Contrato", "Contrato de " + ficha.jogador().nome(),
                             hoje.addDays(1), hoje.addYears(2), 10000, this);
    if (contrato.exec() == QDialog::Accepted)
        concluir(m_jogo.inscreverJogador(ficha.jogador(), ID_NOSSO_CLUBE, hoje,
                                         contrato.fim(), contrato.salario()));
}

void PaginaPlantel::editar()
{
    const Jogador* jogador = m_jogo.plantel().buscarJogador(idSelecionado(m_tabela));
    if (!jogador)
        return;
    DialogoJogador dialogo("Editar jogador", *jogador, this);
    if (dialogo.exec() == QDialog::Accepted)
        concluir(m_jogo.plantel().editarJogador(dialogo.jogador()));
}

void PaginaPlantel::remover()
{
    const int id = idSelecionado(m_tabela);
    if (id != 0 && confirmar(this, "Remover jogador",
                             QString("Remover %1 do plantel? O contrato termina e o jogador "
                                     "fica sem clube.").arg(nomeJogador(id)), "Remover"))
        concluir(m_jogo.dispensarJogador(id));
}

void PaginaPlantel::verDetalhes()
{
    const Jogador* j = m_jogo.plantel().buscarJogador(idSelecionado(m_tabela));
    if (!j)
        return;

    QStringList linhas = {
        QString("ID: %1").arg(j->id()),
        "Nome: " + j->nome(),
        QString("Idade: %1").arg(j->idade()),
        "Posição: " + paraTexto(j->posicao()),
        "Clube atual: " + nomeClube(j->idClubeAtual()),
        "Estado: " + textoSituacao(m_jogo.situacao(*j)),
        "Valor de mercado: " + textoEuros(j->valorMercado()),
        QString("Qualidade atual: %1").arg(j->qualidade()),
        QString("Potencial: %1").arg(j->potencial()),
    };
    if (const Contrato* contrato = m_jogo.contratos().contratoAtivo(j->id()))
        linhas << QString("Contrato: %1, até %2").arg(nomeClube(contrato->idClube()),
                                                      textoData(contrato->fim()))
               << "Salário mensal: " + textoEuros(contrato->salarioMensal());
    if (const Emprestimo* emprestimo = m_jogo.mercado().emprestimoAtivo(j->id()))
        linhas << "Empréstimo até: " + textoData(emprestimo->fim());

    QMessageBox detalhes(QMessageBox::NoIcon, "Detalhes do jogador", linhas.join('\n'),
                         QMessageBox::NoButton, this);
    detalhes.setTextFormat(Qt::PlainText);
    detalhes.addButton("Fechar", QMessageBox::AcceptRole);
    detalhes.exec();
}

void PaginaPlantel::atualizarBotoes()
{
    const bool haSelecao = idSelecionado(m_tabela) != 0;
    m_botaoEditar->setEnabled(haSelecao);
    m_botaoRemover->setEnabled(haSelecao);
    m_botaoDetalhes->setEnabled(haSelecao);
}
