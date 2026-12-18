#include "models/Clube.h"
#include "models/Tipos.h"

Clube::Clube(int id, const QString& nome)
    : m_id(id)
    , m_nome(nome.trimmed())
{
}

bool Clube::setNome(const QString& nome)
{
    const QString limpo = nome.trimmed();
    if (limpo.isEmpty())
        return false;
    m_nome = limpo;
    return true;
}

bool Clube::valido() const
{
    return m_id > SEM_CLUBE && !m_nome.isEmpty();
}
