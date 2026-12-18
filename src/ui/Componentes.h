#ifndef COMPONENTES_H
#define COMPONENTES_H

#include <QDate>
#include <QString>
#include <QStringList>
#include <QVector>

class QDialog;
class QDialogButtonBox;
class QTableWidget;
class QWidget;

// Pequenas funcoes usadas por varias paginas, para terem o mesmo aspeto.

QString textoEuros(qint64 valor);
QString textoData(QDate data);

// Uma linha de tabela. O id identifica o objeto mostrado; 0 se nao for preciso.
struct LinhaTabela
{
    int id;
    QStringList textos;
};

// colunaElastica ocupa o espaco que sobra; as outras ajustam-se ao conteudo.
void prepararTabela(QTableWidget *tabela, const QStringList& colunas, int colunaElastica);
void preencherTabela(QTableWidget *tabela, const QVector<LinhaTabela>& linhas);
int idSelecionado(const QTableWidget *tabela); // 0 se nao houver selecao

// Pede confirmacao. "acao" e o texto do botao que confirma.
bool confirmar(QWidget *pai, const QString& titulo, const QString& pergunta, const QString& acao);

// Botoes de um formulario, ja ligados a accept() e reject().
QDialogButtonBox *botoesFormulario(QDialog *dialogo, const QString& acao);

#endif // COMPONENTES_H
