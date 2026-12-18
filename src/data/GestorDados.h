#ifndef GESTORDADOS_H
#define GESTORDADOS_H

#include "services/Resultado.h"

#include <QString>
#include <memory>

class Jogo;

// Grava e le o jogo completo num unico ficheiro JSON.
class GestorDados
{
public:
    explicit GestorDados(const QString& caminho);

    QString caminho() const { return m_caminho; }
    bool existe() const;

    Resultado guardar(const Jogo& jogo) const;

    // Devolve nullptr e preenche "erro" se o ficheiro nao puder ser lido
    // ou se os dados nao forem coerentes.
    std::unique_ptr<Jogo> carregar(QString& erro) const;

private:
    QString m_caminho;
};

#endif // GESTORDADOS_H
