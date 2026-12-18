#include "data/ConversorPlantel.h"

#include "data/AuxiliarJson.h"
#include "services/Jogo.h"

void ConversorPlantel::escrever(const Jogo& jogo, QJsonObject& raiz)
{
    QJsonArray clubes;
    for (const Clube& clube : jogo.plantel().clubes())
        clubes.append(QJsonObject { { "id", clube.id() }, { "nome", clube.nome() } });
    raiz["clubes"] = clubes;

    QJsonArray jogadores;
    for (const Jogador& j : jogo.plantel().pesquisar({})) {
        jogadores.append(QJsonObject {
            { "id", j.id() },
            { "nome", j.nome() },
            { "idade", j.idade() },
            { "posicao", paraTexto(j.posicao()) },
            { "valorMercado", j.valorMercado() },
            { "qualidade", j.qualidade() },
            { "potencial", j.potencial() },
            { "idClubeAtual", j.idClubeAtual() },
            { "estado", paraTexto(j.estado()) },
        });
    }
    raiz["jogadores"] = jogadores;

    QJsonArray contratos;
    for (const Contrato& c : jogo.contratos().contratos()) {
        contratos.append(QJsonObject {
            { "idJogador", c.idJogador() },
            { "idClube", c.idClube() },
            { "inicio", dataParaJson(c.inicio()) },
            { "fim", dataParaJson(c.fim()) },
            { "salarioMensal", c.salarioMensal() },
            { "estado", paraTexto(c.estado()) },
        });
    }
    raiz["contratos"] = contratos;
}

Resultado ConversorPlantel::ler(const QJsonObject& raiz, Jogo& jogo)
{
    Resultado resultado = lerLista(raiz, "clubes", [&jogo](const QJsonObject& o) {
        return jogo.plantel().adicionarClube(Clube(o["id"].toInt(), o["nome"].toString()));
    });
    if (!resultado.ok())
        return resultado;

    resultado = lerLista(raiz, "jogadores", [&jogo](const QJsonObject& o) {
        const auto posicao = posicaoDeTexto(o["posicao"].toString());
        const auto estado = valorDeTexto(o["estado"].toString(), todosOsEstadosJogador());
        if (!posicao || !estado)
            return Resultado::erro(QStringLiteral("posição ou estado desconhecido."));

        Jogador jogador(o["id"].toInt(), o["nome"].toString(), o["idade"].toInt(), *posicao,
                        o["valorMercado"].toInteger(-1), o["qualidade"].toInt(),
                        o["potencial"].toInt());
        if (!jogador.setClubeAtual(o["idClubeAtual"].toInt(-1), *estado))
            return Resultado::erro(QStringLiteral("clube e estado incompatíveis."));
        return jogo.plantel().adicionarJogador(jogador);
    });
    if (!resultado.ok())
        return resultado;

    return lerLista(raiz, "contratos", [&jogo](const QJsonObject& o) {
        const auto estado = valorDeTexto(o["estado"].toString(), todosOsEstadosContrato());
        if (!estado)
            return Resultado::erro(QStringLiteral("estado desconhecido."));
        return jogo.contratos().adicionarContrato(
            Contrato(o["idJogador"].toInt(), o["idClube"].toInt(), dataDeJson(o["inicio"]),
                     dataDeJson(o["fim"]), o["salarioMensal"].toInteger(), *estado));
    });
}
