#ifndef PAGINACONTRATOS_H
#define PAGINACONTRATOS_H

#include "ui/Pagina.h"

class QComboBox;
class QPushButton;
class QTableWidget;

// Contratos do nosso clube: consulta, vencimentos e renovacao.
class PaginaContratos : public Pagina
{
    Q_OBJECT

public:
    explicit PaginaContratos(Jogo& jogo, QWidget *parent = nullptr);

    void atualizar() override;

private:
    void renovar();

    QComboBox *m_filtro;
    QTableWidget *m_tabela;
    QPushButton *m_botaoRenovar;
};

#endif // PAGINACONTRATOS_H
