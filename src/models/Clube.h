#ifndef CLUBE_H
#define CLUBE_H

#include <QString>

// Identifica um clube. Nao guarda a lista de jogadores: cada Jogador
// indica o seu clube atual, o que evita ter a mesma informacao duas vezes.
class Clube
{
public:
    Clube(int id, const QString& nome);

    int id() const { return m_id; }
    QString nome() const { return m_nome; }

    // Devolve false e mantem o nome anterior se o novo for vazio.
    bool setNome(const QString& nome);

    bool valido() const;

private:
    int m_id;
    QString m_nome;
};

#endif // CLUBE_H
