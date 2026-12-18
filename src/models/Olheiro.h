#ifndef OLHEIRO_H
#define OLHEIRO_H

#include "models/Tipos.h"

// Funcionario que observa jogadores de outros clubes.
class Olheiro
{
public:
    Olheiro(int id, const QString& nome, Especialidade especialidade, qint64 custoObservacao,
            int duracaoSemanas, int capacidade, bool contratado = false);

    int id() const { return m_id; }
    QString nome() const { return m_nome; }
    Especialidade especialidade() const { return m_especialidade; }
    qint64 custoObservacao() const { return m_custoObservacao; }
    int duracaoSemanas() const { return m_duracaoSemanas; }
    int capacidade() const { return m_capacidade; } // 1 a 100
    bool contratado() const { return m_contratado; }

    void contratar() { m_contratado = true; }

    // Erro maximo, em pontos, ao avaliar um jogador desta posicao. Diminui com
    // a capacidade e passa a metade dentro da especialidade do olheiro.
    int margemErro(Posicao posicao) const;

    // Primeiro problema encontrado, ou texto vazio se estiver correto.
    QString erroValidacao() const;

private:
    int m_id;
    QString m_nome;
    Especialidade m_especialidade;
    qint64 m_custoObservacao; // euros
    int m_duracaoSemanas;
    int m_capacidade;
    bool m_contratado;
};

#endif // OLHEIRO_H
