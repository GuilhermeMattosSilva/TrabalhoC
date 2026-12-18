#ifndef DIALOGOCONTRATO_H
#define DIALOGOCONTRATO_H

#include <QDate>
#include <QDialog>

class QDateEdit;
class QSpinBox;

// Formulario com as condicoes de um contrato. Usado ao adicionar
// um jogador, ao comprar e ao renovar.
class DialogoContrato : public QDialog
{
    Q_OBJECT

public:
    // "resumo" aparece no topo. "fimMinimo" e a data mais proxima que se pode escolher.
    DialogoContrato(const QString& titulo, const QString& resumo, QDate fimMinimo,
                    QDate fimInicial, qint64 salarioInicial, QWidget *parent = nullptr);

    QDate fim() const;
    qint64 salario() const;

private:
    QDateEdit *m_fim;
    QSpinBox *m_salario;
};

#endif // DIALOGOCONTRATO_H
