#ifndef TRANSFERENCIA_H
#define TRANSFERENCIA_H

#include <QDate>

// Registo de uma mudanca definitiva de clube. Depois de criado nao se altera.
class Transferencia
{
public:
    Transferencia(int idJogador, int idClubeOrigem, int idClubeDestino, QDate data, qint64 valor)
        : m_idJogador(idJogador), m_idClubeOrigem(idClubeOrigem)
        , m_idClubeDestino(idClubeDestino), m_data(data), m_valor(valor) {}

    int idJogador() const { return m_idJogador; }
    int idClubeOrigem() const { return m_idClubeOrigem; } // SEM_CLUBE se estava livre
    int idClubeDestino() const { return m_idClubeDestino; }
    QDate data() const { return m_data; }
    qint64 valor() const { return m_valor; }

private:
    int m_idJogador;
    int m_idClubeOrigem;
    int m_idClubeDestino;
    QDate m_data;
    qint64 m_valor; // euros
};

#endif // TRANSFERENCIA_H
