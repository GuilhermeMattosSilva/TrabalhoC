#ifndef PAGINAOLHEIROS_H
#define PAGINAOLHEIROS_H

#include "ui/Pagina.h"

class QComboBox;
class QPushButton;
class QTableWidget;

// Contratacao de olheiros, observacoes e relatorios.
class PaginaOlheiros : public Pagina
{
    Q_OBJECT

public:
    explicit PaginaOlheiros(Jogo& jogo, QWidget *parent = nullptr);

    void atualizar() override;

private:
    void contratar();
    void observar();
    void atualizarBotoes();

    QTableWidget *m_olheiros;
    QTableWidget *m_relatorios;
    QComboBox *m_jogador;
    QPushButton *m_botaoContratar;
    QPushButton *m_botaoObservar;
};

#endif // PAGINAOLHEIROS_H
