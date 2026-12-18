#ifndef JOGO_H
#define JOGO_H

#include "services/GestorContratos.h"
#include "services/GestorFinancas.h"
#include "services/GestorMercado.h"
#include "services/GestorOlheiros.h"
#include "services/GestorPlantel.h"

#include <QStringList>

// Relacao de um jogador com o nosso clube.
enum class Situacao { DeFora, NoClube, Cedido, Recebido };

// Junta os gestores de todos os modulos (composicao), guarda a data atual
// e trata das operacoes que envolvem mais do que um gestor.
class Jogo
{
public:
    static constexpr qint64 SALDO_INICIAL = 30000000;

    // Sem ultimoMesPago, os salarios do mes inicial consideram-se pagos.
    explicit Jogo(QDate dataAtual = QDate(2026, 7, 1), qint64 saldoInicial = SALDO_INICIAL,
                  QDate ultimoMesPago = QDate());

    // Os gestores guardam referencias entre si, por isso um Jogo nao se copia.
    Jogo(const Jogo&) = delete;
    Jogo& operator=(const Jogo&) = delete;

    QDate dataAtual() const { return m_dataAtual; }

    GestorPlantel& plantel() { return m_plantel; }
    const GestorPlantel& plantel() const { return m_plantel; }
    GestorContratos& contratos() { return m_contratos; }
    const GestorContratos& contratos() const { return m_contratos; }
    GestorFinancas& financas() { return m_financas; }
    const GestorFinancas& financas() const { return m_financas; }
    GestorMercado& mercado() { return m_mercado; }
    const GestorMercado& mercado() const { return m_mercado; }
    GestorOlheiros& olheiros() { return m_olheiros; }
    const GestorOlheiros& olheiros() const { return m_olheiros; }

    // Cria o jogador e o seu contrato em conjunto.
    Resultado inscreverJogador(const Jogador& ficha, int idClube, QDate inicio, QDate fim,
                               qint64 salario);
    // Termina o contrato e deixa o jogador sem clube.
    Resultado dispensarJogador(int idJogador);

    Situacao situacao(const Jogador& jogador) const;
    qint64 massaSalarial() const;

    // Avanca sete dias e devolve a descricao do que aconteceu.
    QStringList avancarSemana();

    // Verifica se jogadores, contratos e emprestimos concordam entre si.
    // Devolve o primeiro problema, ou texto vazio. Usado ao carregar um jogo.
    QString erroConsistencia() const;

private:
    QString nomeJogador(int idJogador) const;

    // A ordem importa: cada gestor usa os que estao declarados acima dele.
    QDate m_dataAtual;
    GestorPlantel m_plantel;
    GestorContratos m_contratos;
    GestorFinancas m_financas;
    GestorMercado m_mercado;
    GestorOlheiros m_olheiros;
};

#endif // JOGO_H
