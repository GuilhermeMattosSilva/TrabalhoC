#ifndef RELATORIOOLHEIRO_H
#define RELATORIOOLHEIRO_H

#include "models/Tipos.h"

#include <QDate>

// Observacao de um jogador. Comeca em curso e, quando termina, guarda a
// estimativa do olheiro, que pode ser diferente dos valores reais.
class RelatorioOlheiro
{
public:
    RelatorioOlheiro(int idOlheiro, int idJogador, QDate inicio, QDate conclusao);

    int idOlheiro() const { return m_idOlheiro; }
    int idJogador() const { return m_idJogador; }
    QDate inicio() const { return m_inicio; }
    QDate conclusao() const { return m_conclusao; }
    EstadoObservacao estado() const { return m_estado; }
    bool concluido() const { return m_estado == EstadoObservacao::Concluida; }

    // So tem significado depois de concluido.
    int qualidade() const { return m_qualidade; }
    int potencial() const { return m_potencial; }
    qint64 valorMercado() const { return m_valorMercado; }
    QString recomendacao() const;

    // Devolve false se ja estava concluido ou se a estimativa for invalida.
    bool concluir(int qualidade, int potencial, qint64 valorMercado);

private:
    int m_idOlheiro;
    int m_idJogador;
    QDate m_inicio;
    QDate m_conclusao;
    EstadoObservacao m_estado = EstadoObservacao::EmCurso;
    int m_qualidade = 0;
    int m_potencial = 0;
    qint64 m_valorMercado = 0;
};

#endif // RELATORIOOLHEIRO_H
