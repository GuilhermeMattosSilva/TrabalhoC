#include "ui/mainwindow.h"
#include "ui_mainwindow.h"

#include "data/GestorDados.h"
#include "services/Jogo.h"
#include "ui/Componentes.h"
#include "ui/financas/PaginaDashboard.h"
#include "ui/financas/PaginaOlheiros.h"
#include "ui/mercado/PaginaMercado.h"
#include "ui/plantel/PaginaContratos.h"
#include "ui/plantel/PaginaPlantel.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(Jogo& jogo, const GestorDados& dados, QWidget *parent)
    : QMainWindow(parent)
    , m_jogo(jogo)
    , m_dados(dados)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    m_data = new QLabel(ui->centralwidget);
    m_saldo = new QLabel(ui->centralwidget);
    m_menu = new QListWidget(ui->centralwidget);
    auto *botaoAvancar = new QPushButton("Avançar uma semana", ui->centralwidget);

    auto *lateral = new QVBoxLayout;
    lateral->addWidget(m_data);
    lateral->addWidget(m_saldo);
    lateral->addWidget(m_menu);
    lateral->addWidget(botaoAvancar);
    m_menu->setFixedWidth(190);

    m_pilha = new QStackedWidget(ui->centralwidget);
    auto *layout = new QHBoxLayout(ui->centralwidget);
    layout->addLayout(lateral);
    layout->addWidget(m_pilha, 1);

    adicionarPagina("Dashboard", new PaginaDashboard(m_jogo));
    adicionarPagina("Plantel", new PaginaPlantel(m_jogo));
    adicionarPagina("Contratos", new PaginaContratos(m_jogo));
    adicionarPagina("Mercado", new PaginaMercado(m_jogo));
    adicionarPagina("Olheiros", new PaginaOlheiros(m_jogo));

    // A linha escolhida no menu corresponde ao indice da pagina.
    connect(m_menu, &QListWidget::currentRowChanged, m_pilha, &QStackedWidget::setCurrentIndex);
    connect(botaoAvancar, &QPushButton::clicked, this, &MainWindow::avancarSemana);
    m_menu->setCurrentRow(0);
    atualizarTudo();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::adicionarPagina(const QString& titulo, Pagina *pagina)
{
    m_menu->addItem(titulo);
    m_pilha->addWidget(pagina); // o QStackedWidget passa a ser dono da pagina
    m_paginas.append(pagina);
    connect(pagina, &Pagina::dadosAlterados, this, &MainWindow::aoAlterarDados);
}

void MainWindow::avancarSemana()
{
    const QStringList acontecimentos = m_jogo.avancarSemana();
    aoAlterarDados();
    if (!acontecimentos.isEmpty())
        QMessageBox::information(this, "Semana de " + textoData(m_jogo.dataAtual()),
                                 acontecimentos.join('\n'));
}

void MainWindow::aoAlterarDados()
{
    atualizarTudo();
    const Resultado resultado = m_dados.guardar(m_jogo);
    if (!resultado.ok())
        QMessageBox::warning(this, "Jogo não gravado", resultado.mensagem());
}

void MainWindow::atualizarTudo()
{
    m_data->setText("Data: " + textoData(m_jogo.dataAtual()));
    m_saldo->setText("Saldo: " + textoEuros(m_jogo.financas().saldo()));
    for (Pagina *pagina : m_paginas)
        pagina->atualizar();
}
