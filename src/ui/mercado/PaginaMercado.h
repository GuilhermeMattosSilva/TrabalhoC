#ifndef PAGINAMERCADO_H
#define PAGINAMERCADO_H

#include "ui/Pagina.h"

class Clube;
class QComboBox;
class QLineEdit;
class QPushButton;
class QTableWidget;

// Compras, vendas e emprestimos, com os respetivos historicos.
class PaginaMercado : public Pagina
{
    Q_OBJECT

public:
    explicit PaginaMercado(Jogo& jogo, QWidget *parent = nullptr);

    void atualizar() override;

private:
    // Cada uma cria um separador da pagina.
    QWidget *criarSeparadorMercado();
    QWidget *criarSeparadorNossos();

    void atualizarMercado();
    void atualizarNossos();
    void atualizarHistoricos();
    void atualizarBotoes();

    void comprar();
    void receber();
    void vender();
    void emprestar();
    QVector<Clube> outrosClubes() const;

    QLineEdit *m_pesquisa;
    QComboBox *m_filtroPosicao;
    QComboBox *m_filtroClube;
    QTableWidget *m_mercado;
    QTableWidget *m_nossos;
    QTableWidget *m_emprestimos;
    QTableWidget *m_transferencias;
    QPushButton *m_botaoComprar;
    QPushButton *m_botaoReceber;
    QPushButton *m_botaoVender;
    QPushButton *m_botaoEmprestar;
};

#endif // PAGINAMERCADO_H
