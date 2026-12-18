#ifndef EMPRESTIMO_H
#define EMPRESTIMO_H

#include "models/Tipos.h"

#include <QDate>

// Cedencia temporaria de um jogador entre dois clubes.
class Emprestimo
{
public:
    Emprestimo(int idJogador, int idClubeOrigem, int idClubeDestino, QDate inicio, QDate fim,
               qint64 taxa, int percentagemDestino,
               EstadoEmprestimo estado = EstadoEmprestimo::Ativo);

    int idJogador() const { return m_idJogador; }
    int idClubeOrigem() const { return m_idClubeOrigem; }
    int idClubeDestino() const { return m_idClubeDestino; }
    QDate inicio() const { return m_inicio; }
    QDate fim() const { return m_fim; } // dia em que o jogador regressa
    qint64 taxa() const { return m_taxa; }
    int percentagemDestino() const { return m_percentagemDestino; }
    EstadoEmprestimo estado() const { return m_estado; }
    bool ativo() const { return m_estado == EstadoEmprestimo::Ativo; }

    // Divisao do salario. A origem paga o que sobra, por isso
    // as duas partes somam sempre o salario completo.
    qint64 parteDestino(qint64 salario) const { return salario * m_percentagemDestino / 100; }
    qint64 parteOrigem(qint64 salario) const { return salario - parteDestino(salario); }

    void terminar() { m_estado = EstadoEmprestimo::Terminado; }

    // Primeiro problema encontrado, ou texto vazio se estiver correto.
    QString erroValidacao() const;

private:
    int m_idJogador;
    int m_idClubeOrigem;
    int m_idClubeDestino;
    QDate m_inicio;
    QDate m_fim;
    qint64 m_taxa; // euros, paga uma unica vez
    int m_percentagemDestino;
    EstadoEmprestimo m_estado;
};

#endif // EMPRESTIMO_H
