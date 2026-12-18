#ifndef JOGADOR_H
#define JOGADOR_H

#include "models/Tipos.h"

#include <QString>

// Ficha de um jogador. O salario nao esta aqui: pertence ao Contrato.
class Jogador
{
public:
    static constexpr int IDADE_MINIMA = 15;
    static constexpr int IDADE_MAXIMA = 50;
    static constexpr int AVALIACAO_MINIMA = 1;
    static constexpr int AVALIACAO_MAXIMA = 100;

    // Um jogador novo comeca sem clube; usar setClubeAtual() para o associar.
    Jogador(int id, const QString& nome, int idade, Posicao posicao,
            qint64 valorMercado, int qualidade, int potencial);

    int id() const { return m_id; }
    QString nome() const { return m_nome; }
    int idade() const { return m_idade; }
    Posicao posicao() const { return m_posicao; }
    qint64 valorMercado() const { return m_valorMercado; }
    int qualidade() const { return m_qualidade; }
    int potencial() const { return m_potencial; }
    int idClubeAtual() const { return m_idClubeAtual; }
    EstadoJogador estado() const { return m_estado; }

    // Os setters devolvem false e nao alteram nada se o valor for invalido.
    bool setNome(const QString& nome);
    bool setIdade(int idade);
    void setPosicao(Posicao posicao) { m_posicao = posicao; }
    bool setValorMercado(qint64 valor);

    // Alterados em conjunto porque a qualidade nao pode passar o potencial.
    bool setAvaliacao(int qualidade, int potencial);

    // Alterados em conjunto porque so o estado SemClube usa SEM_CLUBE.
    bool setClubeAtual(int idClube, EstadoJogador estado);

    // Primeiro problema encontrado na ficha, ou texto vazio se estiver correta.
    // O construtor nao rejeita dados, por isso deve ser chamado depois dele.
    QString erroValidacao() const;

private:
    static bool idadeValida(int idade);
    static bool avaliacaoValida(int qualidade, int potencial);

    int m_id;
    QString m_nome;
    int m_idade;
    Posicao m_posicao;
    qint64 m_valorMercado; // euros
    int m_qualidade;
    int m_potencial;
    int m_idClubeAtual = SEM_CLUBE;
    EstadoJogador m_estado = EstadoJogador::SemClube;
};

#endif // JOGADOR_H
