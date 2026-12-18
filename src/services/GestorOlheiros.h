#ifndef GESTOROLHEIROS_H
#define GESTOROLHEIROS_H

#include "models/Olheiro.h"
#include "models/RelatorioOlheiro.h"
#include "services/Resultado.h"

#include <QVector>

class GestorFinancas;
class GestorPlantel;

// Olheiros e observacoes. Recebe o plantel como const: observar
// um jogador nunca o pode alterar.
class GestorOlheiros
{
public:
    GestorOlheiros(const GestorPlantel& plantel, GestorFinancas& financas);

    Resultado adicionarOlheiro(const Olheiro& olheiro);
    Resultado contratar(int idOlheiro);

    // Cobra o custo e inicia a observacao de um jogador de outro clube.
    Resultado iniciarObservacao(int idOlheiro, int idJogador, QDate data);
    // Conclui as observacoes cujo prazo chegou e devolve os IDs dos jogadores.
    QVector<int> concluirObservacoes(QDate data);

    bool ocupado(int idOlheiro) const;
    const Olheiro* buscarOlheiro(int id) const;
    const QVector<Olheiro>& olheiros() const { return m_olheiros; }
    const QVector<RelatorioOlheiro>& relatorios() const { return m_relatorios; }
    // Relatorio concluido mais recente, ou nullptr se o jogador nao foi observado.
    const RelatorioOlheiro* ultimoRelatorio(int idJogador) const;

    // Usado ao carregar um jogo gravado.
    Resultado restaurarRelatorio(const RelatorioOlheiro& relatorio);

private:
    const GestorPlantel& m_plantel;
    GestorFinancas& m_financas;
    QVector<Olheiro> m_olheiros;
    QVector<RelatorioOlheiro> m_relatorios;
};

#endif // GESTOROLHEIROS_H
