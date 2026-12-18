#ifndef GESTORMERCADO_H
#define GESTORMERCADO_H

#include "models/Emprestimo.h"
#include "models/Transferencia.h"
#include "services/GestorPlantel.h"

class GestorContratos;
class GestorFinancas;

// Compras, vendas e emprestimos do nosso clube. Cada operacao valida tudo
// antes de alterar dados, para nunca ficar a meio.
class GestorMercado
{
public:
    GestorMercado(GestorPlantel& plantel, GestorContratos& contratos, GestorFinancas& financas);

    // Jogadores de outros clubes ou sem clube que nao estao emprestados.
    QVector<Jogador> pesquisarDisponiveis(const FiltroJogadores& filtro) const;

    // Valor de mercado, ou zero se o jogador nao tiver clube.
    static qint64 preco(const Jogador& jogador);

    Resultado comprar(int idJogador, QDate data, QDate fimContrato, qint64 salario);
    Resultado vender(int idJogador, int idClubeDestino, QDate data);

    // Cede um jogador nosso e recebe a taxa.
    Resultado emprestar(int idJogador, int idClubeDestino, QDate inicio, QDate fim,
                        qint64 taxa, int percentagemDestino);
    // Recebe um jogador de outro clube e paga a taxa.
    Resultado receber(int idJogador, QDate inicio, QDate fim,
                      qint64 taxa, int percentagemDestino);

    // Devolve os jogadores cujo emprestimo acabou e indica os seus IDs.
    QVector<int> finalizarEmprestimos(QDate data);

    const Emprestimo* emprestimoAtivo(int idJogador) const;
    const QVector<Emprestimo>& emprestimos() const { return m_emprestimos; }
    const QVector<Transferencia>& transferencias() const { return m_transferencias; }

    // Usados ao carregar um jogo gravado: so guardam o registo.
    Resultado restaurarEmprestimo(const Emprestimo& emprestimo);
    Resultado restaurarTransferencia(const Transferencia& transferencia);

private:
    Resultado validarEmprestimo(const Emprestimo& emprestimo) const;
    void aplicarEmprestimo(const Emprestimo& emprestimo);
    QString descricao(int idJogador, int idOutroClube) const;

    GestorPlantel& m_plantel;
    GestorContratos& m_contratos;
    GestorFinancas& m_financas;
    QVector<Emprestimo> m_emprestimos;
    QVector<Transferencia> m_transferencias;
};

#endif // GESTORMERCADO_H
