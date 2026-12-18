#ifndef GESTORPLANTEL_H
#define GESTORPLANTEL_H

#include "models/Clube.h"
#include "models/Jogador.h"
#include "services/Resultado.h"

#include <QString>
#include <QVector>
#include <optional>

// Criterios de pesquisa. Um campo vazio significa "qualquer valor".
struct FiltroJogadores
{
    std::optional<int> idClube;
    QString nome;
    std::optional<Posicao> posicao;
    std::optional<EstadoJogador> estado;
};

// Dono unico de todos os jogadores e clubes do jogo (nao so do nosso clube).
// Os outros gestores pedem-lhe jogadores pelo ID e nunca guardam copias.
class GestorPlantel
{
public:
    // ID livre para um jogador novo. Os jogadores nunca sao apagados,
    // por isso um ID nao volta a ser usado.
    int proximoIdJogador() const;

    Resultado adicionarClube(const Clube& clube);
    Resultado adicionarJogador(const Jogador& jogador);

    // Atualiza a ficha. O clube e o estado mantem-se: so mudam
    // por mudarClube() e atualizarEstado().
    Resultado editarJogador(const Jogador& ficha);

    // Tira o jogador do seu clube sem o apagar, para preservar os historicos.
    Resultado removerDoClube(int idJogador);

    // Os ponteiros devolvidos deixam de ser validos quando se adicionam
    // jogadores ou clubes: usar logo e nao guardar.
    const Jogador* buscarJogador(int id) const;
    const Clube* buscarClube(int id) const;

    Resultado atualizarEstado(int id, EstadoJogador estado);
    Resultado mudarClube(int idJogador, int idClube);

    QVector<Jogador> pesquisar(const FiltroJogadores& filtro) const;
    const QVector<Clube>& clubes() const { return m_clubes; }

private:
    Jogador* encontrar(int id);

    QVector<Jogador> m_jogadores;
    QVector<Clube> m_clubes;
};

#endif // GESTORPLANTEL_H
