#ifndef CONVERSORPLANTEL_H
#define CONVERSORPLANTEL_H

#include "services/Resultado.h"

#include <QJsonObject>

class Jogo;

// Converte entre o Jogo e JSON: clubes, jogadores e contratos (Pessoa 1).
namespace ConversorPlantel {
void escrever(const Jogo& jogo, QJsonObject& raiz);
Resultado ler(const QJsonObject& raiz, Jogo& jogo);
}

#endif // CONVERSORPLANTEL_H
