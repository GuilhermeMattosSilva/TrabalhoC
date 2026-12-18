#include "ui/Componentes.h"

#include <QDialog>
#include <QDialogButtonBox>
#include <QHeaderView>
#include <QLocale>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>

QString textoEuros(qint64 valor)
{
    return QLocale().toString(valor) + " €";
}

QString textoData(QDate data)
{
    return data.toString("dd/MM/yyyy");
}

void prepararTabela(QTableWidget *tabela, const QStringList& colunas, int colunaElastica)
{
    tabela->setColumnCount(colunas.size());
    tabela->setHorizontalHeaderLabels(colunas);
    tabela->horizontalHeader()->setSectionResizeMode(colunaElastica, QHeaderView::Stretch);
    tabela->verticalHeader()->hide();
    tabela->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabela->setSelectionMode(QAbstractItemView::SingleSelection);
    tabela->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabela->setWordWrap(false);
}

void preencherTabela(QTableWidget *tabela, const QVector<LinhaTabela>& linhas)
{
    tabela->clearSelection();
    tabela->setRowCount(linhas.size());
    for (int linha = 0; linha < linhas.size(); ++linha) {
        const QStringList& textos = linhas[linha].textos;
        for (int coluna = 0; coluna < textos.size(); ++coluna)
            tabela->setItem(linha, coluna, new QTableWidgetItem(textos[coluna]));
        // O ID fica guardado na linha para sabermos o que foi escolhido.
        tabela->item(linha, 0)->setData(Qt::UserRole, linhas[linha].id);
    }

    // A folga compensa as margens do estilo do Windows 11, que o Qt nao conta.
    constexpr int FOLGA = 20;
    tabela->resizeColumnsToContents();
    for (int coluna = 0; coluna < tabela->columnCount(); ++coluna) {
        if (tabela->horizontalHeader()->sectionResizeMode(coluna) != QHeaderView::Stretch)
            tabela->setColumnWidth(coluna, tabela->columnWidth(coluna) + FOLGA);
    }
}

int idSelecionado(const QTableWidget *tabela)
{
    const QModelIndexList linhas = tabela->selectionModel()->selectedRows(0);
    return linhas.isEmpty() ? 0 : linhas.first().data(Qt::UserRole).toInt();
}

bool confirmar(QWidget *pai, const QString& titulo, const QString& pergunta, const QString& acao)
{
    QMessageBox caixa(QMessageBox::Question, titulo, pergunta, QMessageBox::NoButton, pai);
    caixa.setTextFormat(Qt::PlainText);
    QPushButton *sim = caixa.addButton(acao, QMessageBox::AcceptRole);
    caixa.setDefaultButton(caixa.addButton("Cancelar", QMessageBox::RejectRole));
    caixa.exec();
    return caixa.clickedButton() == sim;
}

QDialogButtonBox *botoesFormulario(QDialog *dialogo, const QString& acao)
{
    auto *botoes = new QDialogButtonBox(dialogo);
    botoes->addButton(acao, QDialogButtonBox::AcceptRole);
    botoes->addButton("Cancelar", QDialogButtonBox::RejectRole);
    QObject::connect(botoes, &QDialogButtonBox::accepted, dialogo, &QDialog::accept);
    QObject::connect(botoes, &QDialogButtonBox::rejected, dialogo, &QDialog::reject);
    return botoes;
}
