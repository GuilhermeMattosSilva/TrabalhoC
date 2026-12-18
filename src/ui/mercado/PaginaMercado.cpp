#include "ui/mercado/PaginaMercado.h"

#include "services/Jogo.h"
#include "ui/Componentes.h"
#include "ui/mercado/DialogoEmprestimo.h"
#include "ui/plantel/DialogoContrato.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>

PaginaMercado::PaginaMercado(Jogo& jogo, QWidget *parent)
    : Pagina(jogo, parent)
{
    auto *separadores = new QTabWidget(this);
    separadores->addTab(criarSeparadorMercado(), "Comprar ou receber");
    separadores->addTab(criarSeparadorNossos(), "Vender ou emprestar");

    m_emprestimos = new QTableWidget(this);
    prepararTabela(m_emprestimos, { "Jogador", "Origem", "Destino", "Início", "Fim", "Taxa",
                                    "% destino", "Estado" }, 0);
    separadores->addTab(m_emprestimos, "Empréstimos");

    m_transferencias = new QTableWidget(this);
    prepararTabela(m_transferencias, { "Data", "Jogador", "Origem", "Destino", "Valor" }, 1);
    separadores->addTab(m_transferencias, "Transferências");

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("<h2>Mercado</h2>", this));
    layout->addWidget(separadores);
}

QWidget *PaginaMercado::criarSeparadorMercado()
{
    auto *separador = new QWidget(this);
    m_pesquisa = new QLineEdit(separador);
    m_pesquisa->setPlaceholderText("Pesquisar por nome...");
    m_pesquisa->setClearButtonEnabled(true);

    m_filtroPosicao = new QComboBox(separador);
    m_filtroPosicao->addItem("Todas as posições");
    for (Posicao posicao : todasAsPosicoes())
        m_filtroPosicao->addItem(paraTexto(posicao), static_cast<int>(posicao));

    m_filtroClube = new QComboBox(separador);
    m_filtroClube->addItem("Todos os clubes");
    for (const Clube& clube : outrosClubes())
        m_filtroClube->addItem(clube.nome(), clube.id());
    m_filtroClube->addItem("Sem clube", SEM_CLUBE);

    auto *filtros = new QHBoxLayout;
    filtros->addWidget(m_pesquisa, 1);
    filtros->addWidget(m_filtroPosicao);
    filtros->addWidget(m_filtroClube);

    m_mercado = new QTableWidget(separador);
    prepararTabela(m_mercado, { "Nome", "Idade", "Posição", "Clube", "Preço", "Salário",
                                "Qualidade", "Potencial" }, 0);

    m_botaoComprar = new QPushButton("Comprar", separador);
    m_botaoReceber = new QPushButton("Receber por empréstimo", separador);
    auto *acoes = new QHBoxLayout;
    acoes->addWidget(m_botaoComprar);
    acoes->addWidget(m_botaoReceber);
    acoes->addStretch();
    acoes->addWidget(new QLabel("\"?\" precisa de um relatório de olheiro.", separador));

    auto *layout = new QVBoxLayout(separador);
    layout->addLayout(filtros);
    layout->addWidget(m_mercado);
    layout->addLayout(acoes);

    connect(m_pesquisa, &QLineEdit::textChanged, this, &PaginaMercado::atualizarMercado);
    connect(m_filtroPosicao, &QComboBox::currentIndexChanged, this, &PaginaMercado::atualizarMercado);
    connect(m_filtroClube, &QComboBox::currentIndexChanged, this, &PaginaMercado::atualizarMercado);
    connect(m_mercado, &QTableWidget::itemSelectionChanged, this, &PaginaMercado::atualizarBotoes);
    connect(m_botaoComprar, &QPushButton::clicked, this, &PaginaMercado::comprar);
    connect(m_botaoReceber, &QPushButton::clicked, this, &PaginaMercado::receber);
    return separador;
}

QWidget *PaginaMercado::criarSeparadorNossos()
{
    auto *separador = new QWidget(this);
    m_nossos = new QTableWidget(separador);
    prepararTabela(m_nossos, { "Nome", "Idade", "Posição", "Valor", "Salário",
                               "Fim do contrato" }, 0);

    m_botaoVender = new QPushButton("Vender", separador);
    m_botaoEmprestar = new QPushButton("Emprestar", separador);
    auto *acoes = new QHBoxLayout;
    acoes->addWidget(m_botaoVender);
    acoes->addWidget(m_botaoEmprestar);
    acoes->addStretch();

    auto *layout = new QVBoxLayout(separador);
    layout->addWidget(m_nossos);
    layout->addLayout(acoes);

    connect(m_nossos, &QTableWidget::itemSelectionChanged, this, &PaginaMercado::atualizarBotoes);
    connect(m_botaoVender, &QPushButton::clicked, this, &PaginaMercado::vender);
    connect(m_botaoEmprestar, &QPushButton::clicked, this, &PaginaMercado::emprestar);
    return separador;
}

void PaginaMercado::atualizar()
{
    atualizarMercado();
    atualizarNossos();
    atualizarHistoricos();
}

void PaginaMercado::atualizarMercado()
{
    FiltroJogadores filtro;
    filtro.nome = m_pesquisa->text();
    if (m_filtroPosicao->currentData().isValid())
        filtro.posicao = static_cast<Posicao>(m_filtroPosicao->currentData().toInt());
    if (m_filtroClube->currentData().isValid())
        filtro.idClube = m_filtroClube->currentData().toInt();

    QVector<LinhaTabela> linhas;
    for (const Jogador& j : m_jogo.mercado().pesquisarDisponiveis(filtro)) {
        const Contrato* contrato = m_jogo.contratos().contratoAtivo(j.id());
        // Qualidade e potencial so se conhecem atraves de um olheiro.
        const RelatorioOlheiro* relatorio = m_jogo.olheiros().ultimoRelatorio(j.id());
        linhas.append({ j.id(),
                        { j.nome(), QString::number(j.idade()), paraTexto(j.posicao()),
                          nomeClube(j.idClubeAtual()), textoEuros(GestorMercado::preco(j)),
                          contrato ? textoEuros(contrato->salarioMensal()) : "-",
                          relatorio ? QString::number(relatorio->qualidade()) : "?",
                          relatorio ? QString::number(relatorio->potencial()) : "?" } });
    }
    preencherTabela(m_mercado, linhas);
    atualizarBotoes();
}

void PaginaMercado::atualizarNossos()
{
    QVector<LinhaTabela> linhas;
    for (const Jogador& j : m_jogo.plantel().pesquisar({})) {
        const Contrato* contrato = m_jogo.contratos().contratoAtivo(j.id());
        if (m_jogo.situacao(j) != Situacao::NoClube || !contrato)
            continue;
        linhas.append({ j.id(), { j.nome(), QString::number(j.idade()), paraTexto(j.posicao()),
                                  textoEuros(j.valorMercado()),
                                  textoEuros(contrato->salarioMensal()),
                                  textoData(contrato->fim()) } });
    }
    preencherTabela(m_nossos, linhas);
    atualizarBotoes();
}

void PaginaMercado::atualizarHistoricos()
{
    // Os registos mais recentes aparecem primeiro.
    QVector<LinhaTabela> linhas;
    for (const Emprestimo& e : m_jogo.mercado().emprestimos())
        linhas.prepend({ 0, { nomeJogador(e.idJogador()), nomeClube(e.idClubeOrigem()),
                              nomeClube(e.idClubeDestino()), textoData(e.inicio()),
                              textoData(e.fim()), textoEuros(e.taxa()),
                              QString("%1 %").arg(e.percentagemDestino()),
                              paraTexto(e.estado()) } });
    preencherTabela(m_emprestimos, linhas);

    linhas.clear();
    for (const Transferencia& t : m_jogo.mercado().transferencias())
        linhas.prepend({ 0, { textoData(t.data()), nomeJogador(t.idJogador()),
                              nomeClube(t.idClubeOrigem()), nomeClube(t.idClubeDestino()),
                              textoEuros(t.valor()) } });
    preencherTabela(m_transferencias, linhas);
}

void PaginaMercado::atualizarBotoes()
{
    const Jogador* escolhido = m_jogo.plantel().buscarJogador(idSelecionado(m_mercado));
    m_botaoComprar->setEnabled(escolhido);
    // Um jogador sem clube contrata-se; nao ha quem o empreste.
    m_botaoReceber->setEnabled(escolhido && escolhido->estado() != EstadoJogador::SemClube);

    const bool nosso = idSelecionado(m_nossos) != 0;
    m_botaoVender->setEnabled(nosso);
    m_botaoEmprestar->setEnabled(nosso);
}

void PaginaMercado::comprar()
{
    const int id = idSelecionado(m_mercado);
    const Jogador* jogador = m_jogo.plantel().buscarJogador(id);
    if (!jogador)
        return;
    const Contrato* atual = m_jogo.contratos().contratoAtivo(id);
    const QDate hoje = m_jogo.dataAtual();

    DialogoContrato dialogo("Comprar jogador",
                            QString("%1: %2\nSaldo disponível: %3")
                                .arg(jogador->nome(), textoEuros(GestorMercado::preco(*jogador)),
                                     textoEuros(m_jogo.financas().saldo())),
                            hoje.addDays(1), hoje.addYears(3),
                            atual ? atual->salarioMensal() : 10000, this);
    if (dialogo.exec() == QDialog::Accepted)
        concluir(m_jogo.mercado().comprar(id, hoje, dialogo.fim(), dialogo.salario()));
}

void PaginaMercado::receber()
{
    const int id = idSelecionado(m_mercado);
    const Contrato* contrato = m_jogo.contratos().contratoAtivo(id);
    if (!contrato)
        return;
    const QDate hoje = m_jogo.dataAtual();
    DialogoEmprestimo dialogo(QString("Receber %1, de %2").arg(nomeJogador(id),
                                                              nomeClube(contrato->idClube())),
                              { *m_jogo.plantel().buscarClube(ID_NOSSO_CLUBE) }, hoje,
                              contrato->fim(), contrato->salarioMensal(), this);
    if (dialogo.exec() == QDialog::Accepted)
        concluir(m_jogo.mercado().receber(id, hoje, dialogo.fim(), dialogo.taxa(),
                                          dialogo.percentagemDestino()));
}

void PaginaMercado::vender()
{
    const int id = idSelecionado(m_nossos);
    const Jogador* jogador = m_jogo.plantel().buscarJogador(id);
    if (!jogador)
        return;
    const QVector<Clube> clubes = outrosClubes();
    QStringList nomes;
    for (const Clube& clube : clubes)
        nomes << clube.nome();

    QInputDialog dialogo(this);
    dialogo.setWindowTitle("Vender jogador");
    dialogo.setLabelText(QString("Vender %1 por %2 a:")
                             .arg(jogador->nome(), textoEuros(GestorMercado::preco(*jogador))));
    dialogo.setComboBoxItems(nomes);
    dialogo.setOkButtonText("Vender");
    dialogo.setCancelButtonText("Cancelar");
    if (dialogo.exec() != QDialog::Accepted)
        return;
    const int escolhido = nomes.indexOf(dialogo.textValue());
    if (escolhido >= 0)
        concluir(m_jogo.mercado().vender(id, clubes[escolhido].id(), m_jogo.dataAtual()));
}

void PaginaMercado::emprestar()
{
    const int id = idSelecionado(m_nossos);
    const Contrato* contrato = m_jogo.contratos().contratoAtivo(id);
    if (!contrato)
        return;
    const QDate hoje = m_jogo.dataAtual();
    DialogoEmprestimo dialogo("Emprestar " + nomeJogador(id), outrosClubes(), hoje,
                              contrato->fim(), contrato->salarioMensal(), this);
    if (dialogo.exec() == QDialog::Accepted)
        concluir(m_jogo.mercado().emprestar(id, dialogo.idClubeDestino(), hoje, dialogo.fim(),
                                            dialogo.taxa(), dialogo.percentagemDestino()));
}

QVector<Clube> PaginaMercado::outrosClubes() const
{
    QVector<Clube> outros;
    for (const Clube& clube : m_jogo.plantel().clubes()) {
        if (clube.id() != ID_NOSSO_CLUBE)
            outros.append(clube);
    }
    return outros;
}
