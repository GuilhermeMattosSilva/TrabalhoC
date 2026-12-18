#ifndef CONTRATO_H
#define CONTRATO_H

#include "models/Tipos.h"

#include <QDate>

// Ligacao entre um jogador e o clube a que pertence. Durante um emprestimo
// o contrato continua a ser com o clube de origem.
class Contrato
{
public:
    Contrato(int idJogador, int idClube, QDate inicio, QDate fim, qint64 salarioMensal,
             EstadoContrato estado = EstadoContrato::Ativo);

    int idJogador() const { return m_idJogador; }
    int idClube() const { return m_idClube; }
    QDate inicio() const { return m_inicio; }
    QDate fim() const { return m_fim; } // ultimo dia do contrato
    qint64 salarioMensal() const { return m_salarioMensal; }
    EstadoContrato estado() const { return m_estado; }
    bool ativo() const { return m_estado == EstadoContrato::Ativo; }

    // Altera a data final e o salario. Nao permite encurtar o contrato.
    // Devolve false, sem alterar nada, se algum valor for invalido.
    bool renovar(QDate novoFim, qint64 novoSalario);

    void terminar() { m_estado = EstadoContrato::Terminado; }

    // Primeiro problema encontrado, ou texto vazio se estiver correto.
    QString erroValidacao() const;

private:
    int m_idJogador;
    int m_idClube;
    QDate m_inicio;
    QDate m_fim;
    qint64 m_salarioMensal; // euros
    EstadoContrato m_estado;
};

#endif // CONTRATO_H
