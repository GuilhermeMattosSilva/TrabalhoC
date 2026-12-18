#ifndef DIALOGOEMPRESTIMO_H
#define DIALOGOEMPRESTIMO_H

#include "models/Clube.h"

#include <QDate>
#include <QDialog>
#include <QVector>

class QComboBox;
class QDateEdit;
class QLabel;
class QSpinBox;

// Condicoes de um emprestimo, que comeca sempre na data atual do jogo.
class DialogoEmprestimo : public QDialog
{
    Q_OBJECT

public:
    // "destinos" sao os clubes que se podem escolher como destino.
    DialogoEmprestimo(const QString& resumo, const QVector<Clube>& destinos, QDate inicio,
                      QDate fimContrato, qint64 salario, QWidget *parent = nullptr);

    int idClubeDestino() const;
    QDate fim() const;
    qint64 taxa() const;
    int percentagemDestino() const;

private:
    void atualizarDivisao();

    qint64 m_salarioMensal;
    QComboBox *m_destino;
    QDateEdit *m_fim;
    QSpinBox *m_taxa;
    QSpinBox *m_percentagem;
    QLabel *m_divisao;
};

#endif // DIALOGOEMPRESTIMO_H
