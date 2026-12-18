#ifndef PAGINAPLANTEL_H
#define PAGINAPLANTEL_H

#include "ui/Pagina.h"

class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QTableWidget;

// Jogadores do nosso clube: os que estao no clube, os que cedemos
// e os que recebemos por emprestimo.
class PaginaPlantel : public Pagina
{
    Q_OBJECT

public:
    explicit PaginaPlantel(Jogo& jogo, QWidget *parent = nullptr);

    void atualizar() override;

private:
    void adicionar();
    void editar();
    void remover();
    void verDetalhes();
    void atualizarBotoes();

    QLineEdit *m_pesquisa;
    QComboBox *m_filtroPosicao;
    QComboBox *m_filtroSituacao;
    QTableWidget *m_tabela;
    QLabel *m_total;
    QPushButton *m_botaoEditar;
    QPushButton *m_botaoRemover;
    QPushButton *m_botaoDetalhes;
};

#endif // PAGINAPLANTEL_H
