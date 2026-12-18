#include "models/Jogador.h"

Jogador::Jogador(int id, const QString& nome, int idade, Posicao posicao,
                 qint64 valorMercado, int qualidade, int potencial)
    : m_id(id)
    , m_nome(nome.trimmed())
    , m_idade(idade)
    , m_posicao(posicao)
    , m_valorMercado(valorMercado)
    , m_qualidade(qualidade)
    , m_potencial(potencial)
{
}

bool Jogador::setNome(const QString& nome)
{
    const QString limpo = nome.trimmed();
    if (limpo.isEmpty())
        return false;
    m_nome = limpo;
    return true;
}

bool Jogador::setIdade(int idade)
{
    if (!idadeValida(idade))
        return false;
    m_idade = idade;
    return true;
}

bool Jogador::setValorMercado(qint64 valor)
{
    if (valor < 0)
        return false;
    m_valorMercado = valor;
    return true;
}

bool Jogador::setAvaliacao(int qualidade, int potencial)
{
    if (!avaliacaoValida(qualidade, potencial))
        return false;
    m_qualidade = qualidade;
    m_potencial = potencial;
    return true;
}

bool Jogador::setClubeAtual(int idClube, EstadoJogador estado)
{
    if (idClube < SEM_CLUBE)
        return false;
    const bool semClube = (idClube == SEM_CLUBE);
    if (semClube != (estado == EstadoJogador::SemClube))
        return false;
    m_idClubeAtual = idClube;
    m_estado = estado;
    return true;
}

QString Jogador::erroValidacao() const
{
    if (m_id <= 0)
        return QStringLiteral("O ID do jogador deve ser positivo.");
    if (m_nome.isEmpty())
        return QStringLiteral("O nome do jogador é obrigatório.");
    if (!idadeValida(m_idade))
        return QStringLiteral("A idade deve estar entre %1 e %2 anos.")
            .arg(IDADE_MINIMA).arg(IDADE_MAXIMA);
    if (m_valorMercado < 0)
        return QStringLiteral("O valor de mercado não pode ser negativo.");
    if (!avaliacaoValida(m_qualidade, m_potencial))
        return QStringLiteral("Qualidade e potencial devem estar entre %1 e %2, "
                              "e a qualidade não pode ultrapassar o potencial.")
            .arg(AVALIACAO_MINIMA).arg(AVALIACAO_MAXIMA);
    return {};
}

bool Jogador::idadeValida(int idade)
{
    return idade >= IDADE_MINIMA && idade <= IDADE_MAXIMA;
}

bool Jogador::avaliacaoValida(int qualidade, int potencial)
{
    return qualidade >= AVALIACAO_MINIMA
        && qualidade <= potencial
        && potencial <= AVALIACAO_MAXIMA;
}
