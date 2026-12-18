#include "services/GestorPlantel.h"

#include <algorithm>

namespace {
Resultado jogadorInexistente()
{
    return Resultado::erro(QStringLiteral("O jogador não existe."));
}
}

int GestorPlantel::proximoIdJogador() const
{
    int maior = 0;
    for (const Jogador& jogador : m_jogadores)
        maior = std::max(maior, jogador.id());
    return maior + 1;
}

Resultado GestorPlantel::adicionarClube(const Clube& clube)
{
    if (!clube.valido())
        return Resultado::erro(QStringLiteral("O clube precisa de um ID positivo e de um nome."));
    if (buscarClube(clube.id()))
        return Resultado::erro(QStringLiteral("Já existe um clube com o ID %1.").arg(clube.id()));
    m_clubes.append(clube);
    return Resultado::sucesso();
}

Resultado GestorPlantel::adicionarJogador(const Jogador& jogador)
{
    const QString erro = jogador.erroValidacao();
    if (!erro.isEmpty())
        return Resultado::erro(erro);
    if (buscarJogador(jogador.id()))
        return Resultado::erro(QStringLiteral("Já existe um jogador com o ID %1.").arg(jogador.id()));
    if (jogador.idClubeAtual() != SEM_CLUBE && !buscarClube(jogador.idClubeAtual()))
        return Resultado::erro(QStringLiteral("O clube do jogador não existe."));
    m_jogadores.append(jogador);
    return Resultado::sucesso();
}

Resultado GestorPlantel::editarJogador(const Jogador& ficha)
{
    Jogador* atual = encontrar(ficha.id());
    if (!atual)
        return jogadorInexistente();
    const QString erro = ficha.erroValidacao();
    if (!erro.isEmpty())
        return Resultado::erro(erro);

    Jogador nova = ficha;
    nova.setClubeAtual(atual->idClubeAtual(), atual->estado());
    *atual = nova;
    return Resultado::sucesso();
}

Resultado GestorPlantel::removerDoClube(int idJogador)
{
    const Jogador* jogador = buscarJogador(idJogador);
    if (!jogador)
        return jogadorInexistente();
    if (jogador->estado() == EstadoJogador::Emprestado)
        return Resultado::erro(QStringLiteral("Não é possível remover um jogador emprestado."));
    if (jogador->estado() == EstadoJogador::SemClube)
        return Resultado::erro(QStringLiteral("O jogador já não tem clube."));
    return mudarClube(idJogador, SEM_CLUBE);
}

const Jogador* GestorPlantel::buscarJogador(int id) const
{
    for (const Jogador& jogador : m_jogadores) {
        if (jogador.id() == id)
            return &jogador;
    }
    return nullptr;
}

const Clube* GestorPlantel::buscarClube(int id) const
{
    for (const Clube& clube : m_clubes) {
        if (clube.id() == id)
            return &clube;
    }
    return nullptr;
}

Resultado GestorPlantel::atualizarEstado(int id, EstadoJogador estado)
{
    Jogador* jogador = encontrar(id);
    if (!jogador)
        return jogadorInexistente();
    if (!jogador->setClubeAtual(jogador->idClubeAtual(), estado))
        return Resultado::erro(QStringLiteral("O estado não é compatível com o clube do jogador."));
    return Resultado::sucesso();
}

Resultado GestorPlantel::mudarClube(int idJogador, int idClube)
{
    Jogador* jogador = encontrar(idJogador);
    if (!jogador)
        return jogadorInexistente();
    if (idClube != SEM_CLUBE && !buscarClube(idClube))
        return Resultado::erro(QStringLiteral("O clube não existe."));

    jogador->setClubeAtual(idClube, idClube == SEM_CLUBE ? EstadoJogador::SemClube
                                                         : EstadoJogador::NoClube);
    return Resultado::sucesso();
}

QVector<Jogador> GestorPlantel::pesquisar(const FiltroJogadores& filtro) const
{
    const QString nome = filtro.nome.trimmed();
    QVector<Jogador> encontrados;
    for (const Jogador& jogador : m_jogadores) {
        if (filtro.idClube && jogador.idClubeAtual() != *filtro.idClube)
            continue;
        if (!jogador.nome().contains(nome, Qt::CaseInsensitive))
            continue;
        if (filtro.posicao && jogador.posicao() != *filtro.posicao)
            continue;
        if (filtro.estado && jogador.estado() != *filtro.estado)
            continue;
        encontrados.append(jogador);
    }
    return encontrados;
}

Jogador* GestorPlantel::encontrar(int id)
{
    for (Jogador& jogador : m_jogadores) {
        if (jogador.id() == id)
            return &jogador;
    }
    return nullptr;
}
