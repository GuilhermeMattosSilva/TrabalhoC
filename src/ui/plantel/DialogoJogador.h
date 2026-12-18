#ifndef DIALOGOJOGADOR_H
#define DIALOGOJOGADOR_H

#include "models/Jogador.h"

#include <QDialog>

class QComboBox;
class QLineEdit;
class QSpinBox;

// Formulario usado para adicionar e para editar a ficha de um jogador.
class DialogoJogador : public QDialog
{
    Q_OBJECT

public:
    DialogoJogador(const QString& titulo, const Jogador& inicial, QWidget *parent = nullptr);

    // Ficha com os valores do formulario e o mesmo ID, clube e estado da inicial.
    Jogador jogador() const;

    // So fecha se a ficha for valida; caso contrario mostra o erro.
    void accept() override;

private:
    Jogador m_inicial;
    QLineEdit *m_nome;
    QSpinBox *m_idade;
    QComboBox *m_posicao;
    QSpinBox *m_valor;
    QSpinBox *m_qualidade;
    QSpinBox *m_potencial;
};

#endif // DIALOGOJOGADOR_H
