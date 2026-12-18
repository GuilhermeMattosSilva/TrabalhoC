#include "models/Olheiro.h"

Olheiro::Olheiro(int id, const QString& nome, Especialidade especialidade,
                 qint64 custoObservacao, int duracaoSemanas, int capacidade, bool contratado)
    : m_id(id)
    , m_nome(nome.trimmed())
    , m_especialidade(especialidade)
    , m_custoObservacao(custoObservacao)
    , m_duracaoSemanas(duracaoSemanas)
    , m_capacidade(capacidade)
    , m_contratado(contratado)
{
}

int Olheiro::margemErro(Posicao posicao) const
{
    const int margem = (100 - m_capacidade) / 5;
    return especialidadeDaPosicao(posicao) == m_especialidade ? margem / 2 : margem;
}

QString Olheiro::erroValidacao() const
{
    if (m_id <= 0 || m_nome.isEmpty())
        return QStringLiteral("O olheiro precisa de um ID positivo e de um nome.");
    if (m_custoObservacao <= 0 || m_duracaoSemanas <= 0)
        return QStringLiteral("O custo e a duração da observação devem ser positivos.");
    if (m_capacidade < 1 || m_capacidade > 100)
        return QStringLiteral("A capacidade do olheiro deve estar entre 1 e 100.");
    return {};
}
