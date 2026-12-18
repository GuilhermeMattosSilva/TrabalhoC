#ifndef CONVERSORMERCADO_H
#define CONVERSORMERCADO_H

#include "services/Resultado.h"

#include <QJsonObject>

class Jogo;

// Converte entre o Jogo e JSON: transferencias e emprestimos (Pessoa 2).
namespace ConversorMercado {
void escrever(const Jogo& jogo, QJsonObject& raiz);
Resultado ler(const QJsonObject& raiz, Jogo& jogo);
}

#endif // CONVERSORMERCADO_H
