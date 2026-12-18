#ifndef PAGINADASHBOARD_H
#define PAGINADASHBOARD_H

#include "ui/Pagina.h"

class QGridLayout;
class QLabel;
class QTableWidget;

// Resumo do clube e historico financeiro.
class PaginaDashboard : public Pagina
{
    Q_OBJECT

public:
    explicit PaginaDashboard(Jogo& jogo, QWidget *parent = nullptr);

    void atualizar() override;

private:
    // Acrescenta um indicador a grelha e devolve a etiqueta do seu valor.
    QLabel *criarIndicador(QGridLayout *grelha, int posicao, const QString& titulo);

    QLabel *m_saldo;
    QLabel *m_receitas;
    QLabel *m_despesas;
    QLabel *m_salarios;
    QLabel *m_observacoes;
    QLabel *m_vencimentos;
    QTableWidget *m_movimentos;
};

#endif // PAGINADASHBOARD_H
