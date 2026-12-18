#ifndef AUXILIARJSON_H
#define AUXILIARJSON_H

#include "services/Resultado.h"

#include <QDate>
#include <QJsonArray>
#include <QJsonObject>

// Funcoes comuns aos conversores.

inline QString dataParaJson(QDate data)
{
    return data.toString(Qt::ISODate);
}

// Devolve uma data invalida se o texto nao for uma data.
inline QDate dataDeJson(const QJsonValue& valor)
{
    return QDate::fromString(valor.toString(), Qt::ISODate);
}

// Le a lista "nome" e chama lerItem para cada elemento, parando no primeiro erro.
// lerItem recebe um QJsonObject e devolve um Resultado.
template <typename Funcao>
Resultado lerLista(const QJsonObject& raiz, const QString& nome, Funcao lerItem)
{
    if (!raiz.value(nome).isArray())
        return Resultado::erro(QStringLiteral("Falta a lista \"%1\" no ficheiro.").arg(nome));
    const QJsonArray lista = raiz.value(nome).toArray();
    for (const QJsonValue& valor : lista) {
        const Resultado resultado = lerItem(valor.toObject());
        if (!resultado.ok())
            return Resultado::erro(QStringLiteral("Lista \"%1\": %2").arg(nome, resultado.mensagem()));
    }
    return Resultado::sucesso();
}

#endif // AUXILIARJSON_H
