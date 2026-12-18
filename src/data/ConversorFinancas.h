#ifndef CONVERSORFINANCAS_H
#define CONVERSORFINANCAS_H

#include "services/Resultado.h"

#include <QJsonObject>

class Jogo;

// Converte entre o Jogo e JSON: movimentos, olheiros e relatorios (Pessoa 3).
namespace ConversorFinancas {
void escrever(const Jogo& jogo, QJsonObject& raiz);
Resultado ler(const QJsonObject& raiz, Jogo& jogo);
}

#endif // CONVERSORFINANCAS_H
