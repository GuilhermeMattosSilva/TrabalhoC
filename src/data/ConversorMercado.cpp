#include "data/ConversorMercado.h"

#include "data/AuxiliarJson.h"
#include "services/Jogo.h"

void ConversorMercado::escrever(const Jogo& jogo, QJsonObject& raiz)
{
    QJsonArray transferencias;
    for (const Transferencia& t : jogo.mercado().transferencias()) {
        transferencias.append(QJsonObject {
            { "idJogador", t.idJogador() },
            { "idClubeOrigem", t.idClubeOrigem() },
            { "idClubeDestino", t.idClubeDestino() },
            { "data", dataParaJson(t.data()) },
            { "valor", t.valor() },
        });
    }
    raiz["transferencias"] = transferencias;

    QJsonArray emprestimos;
    for (const Emprestimo& e : jogo.mercado().emprestimos()) {
        emprestimos.append(QJsonObject {
            { "idJogador", e.idJogador() },
            { "idClubeOrigem", e.idClubeOrigem() },
            { "idClubeDestino", e.idClubeDestino() },
            { "inicio", dataParaJson(e.inicio()) },
            { "fim", dataParaJson(e.fim()) },
            { "taxa", e.taxa() },
            { "percentagemDestino", e.percentagemDestino() },
            { "estado", paraTexto(e.estado()) },
        });
    }
    raiz["emprestimos"] = emprestimos;
}

Resultado ConversorMercado::ler(const QJsonObject& raiz, Jogo& jogo)
{
    const Resultado resultado = lerLista(raiz, "transferencias", [&jogo](const QJsonObject& o) {
        return jogo.mercado().restaurarTransferencia(
            Transferencia(o["idJogador"].toInt(), o["idClubeOrigem"].toInt(-1),
                          o["idClubeDestino"].toInt(), dataDeJson(o["data"]),
                          o["valor"].toInteger(-1)));
    });
    if (!resultado.ok())
        return resultado;

    return lerLista(raiz, "emprestimos", [&jogo](const QJsonObject& o) {
        const auto estado = valorDeTexto(o["estado"].toString(), todosOsEstadosEmprestimo());
        if (!estado)
            return Resultado::erro(QStringLiteral("estado desconhecido."));
        return jogo.mercado().restaurarEmprestimo(
            Emprestimo(o["idJogador"].toInt(), o["idClubeOrigem"].toInt(),
                       o["idClubeDestino"].toInt(), dataDeJson(o["inicio"]), dataDeJson(o["fim"]),
                       o["taxa"].toInteger(-1), o["percentagemDestino"].toInt(-1), *estado));
    });
}
