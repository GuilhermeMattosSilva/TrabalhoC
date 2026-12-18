#include "services/DadosIniciais.h"

#include <QtTest>

class TestMercado : public QObject
{
    Q_OBJECT

private:
    const QDate hoje { 2026, 7, 1 };
    const QDate seisMeses { 2027, 1, 1 };

private slots:
    // Exemplo do plano: com 30 milhoes, comprar por 5 milhoes deixa 25 milhoes.
    void comprar()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        const int total = jogo.plantel().pesquisar({}).size();
        QVERIFY(jogo.mercado().comprar(12, hoje, QDate(2029, 6, 30), 22000).ok());
        QCOMPARE(jogo.financas().saldo(), qint64(25000000));
        QCOMPARE(jogo.plantel().buscarJogador(12)->idClubeAtual(), ID_NOSSO_CLUBE);
        QCOMPARE(jogo.contratos().contratoAtivo(12)->idClube(), ID_NOSSO_CLUBE);
        QCOMPARE(jogo.contratos().contratoAtivo(12)->salarioMensal(), qint64(22000));
        QCOMPARE(jogo.mercado().transferencias().size(), 1);
        QCOMPARE(jogo.mercado().transferencias().first().idClubeOrigem(), 2);
        QCOMPARE(jogo.financas().financas().movimentos().size(), 1);
        QCOMPARE(jogo.plantel().pesquisar({}).size(), total); // sem copias
        QCOMPARE(jogo.erroConsistencia(), QString());
        QVERIFY(!jogo.mercado().comprar(12, hoje, QDate(2029, 6, 30), 22000).ok());
    }

    void comprarFalhadoNaoAlteraNada()
    {
        Jogo jogo(hoje, 4999999);
        QVERIFY(preencherDadosIniciais(jogo).ok());
        QVERIFY(!jogo.mercado().comprar(12, hoje, QDate(2029, 6, 30), 22000).ok()); // saldo
        QVERIFY(!jogo.mercado().comprar(13, hoje, hoje, 22000).ok());              // datas
        QVERIFY(!jogo.mercado().comprar(13, hoje, QDate(2029, 6, 30), 0).ok());    // salario
        QVERIFY(!jogo.mercado().comprar(99, hoje, QDate(2029, 6, 30), 1000).ok());
        QCOMPARE(jogo.financas().saldo(), qint64(4999999));
        QCOMPARE(jogo.plantel().buscarJogador(12)->idClubeAtual(), 2);
        QCOMPARE(jogo.contratos().contratoAtivo(12)->idClube(), 2);
        QVERIFY(jogo.mercado().transferencias().isEmpty());
        QVERIFY(jogo.financas().financas().movimentos().isEmpty());
    }

    void jogadorSemClubeNaoTemPreco()
    {
        Jogo jogo(hoje, 0);
        QVERIFY(preencherDadosIniciais(jogo).ok());
        QVERIFY(jogo.dispensarJogador(1).ok());
        QVERIFY(jogo.mercado().comprar(1, hoje, QDate(2028, 6, 30), 10000).ok());
        QCOMPARE(jogo.financas().saldo(), qint64(0));
        QCOMPARE(jogo.mercado().transferencias().first().idClubeOrigem(), SEM_CLUBE);
        QCOMPARE(jogo.erroConsistencia(), QString());
    }

    void vender()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        QVERIFY(!jogo.mercado().vender(1, ID_NOSSO_CLUBE, hoje).ok());
        QVERIFY(!jogo.mercado().vender(1, 99, hoje).ok());
        QVERIFY(!jogo.mercado().vender(12, 3, hoje).ok());
        QVERIFY(jogo.mercado().vender(1, 3, hoje).ok());
        QCOMPARE(jogo.financas().saldo(), qint64(32500000));
        QCOMPARE(jogo.plantel().buscarJogador(1)->idClubeAtual(), 3);
        QCOMPARE(jogo.contratos().contratoAtivo(1)->idClube(), 3);
        QCOMPARE(jogo.erroConsistencia(), QString());
    }

    // Exemplo do plano: 20.000 por mes, taxa de 100.000 e 70% pagos pelo destino.
    void emprestarDivideSalario()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        const qint64 antes = jogo.massaSalarial();
        QCOMPARE(jogo.contratos().contratoAtivo(3)->salarioMensal(), qint64(20000));
        QVERIFY(jogo.mercado().emprestar(3, 2, hoje, seisMeses, 100000, 70).ok());

        QCOMPARE(jogo.financas().saldo(), qint64(30100000));
        QCOMPARE(jogo.massaSalarial(), antes - 14000);
        const Emprestimo* e = jogo.mercado().emprestimoAtivo(3);
        QCOMPARE(e->parteDestino(20000), qint64(14000));
        QCOMPARE(e->parteOrigem(20000), qint64(6000));
        QVERIFY(jogo.situacao(*jogo.plantel().buscarJogador(3)) == Situacao::Cedido);
        QCOMPARE(jogo.contratos().contratoAtivo(3)->idClube(), ID_NOSSO_CLUBE);
        QCOMPARE(jogo.erroConsistencia(), QString());
    }

    void receberPagaTaxaESalario()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        const qint64 antes = jogo.massaSalarial();
        QVERIFY(jogo.mercado().receber(12, hoje, seisMeses, 200000, 50).ok());
        QCOMPARE(jogo.financas().saldo(), qint64(29800000));
        QCOMPARE(jogo.massaSalarial(), antes + 10000);
        QVERIFY(jogo.situacao(*jogo.plantel().buscarJogador(12)) == Situacao::Recebido);
        QCOMPARE(jogo.erroConsistencia(), QString());
    }

    void emprestadoFicaBloqueado()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        QVERIFY(jogo.mercado().emprestar(3, 2, hoje, seisMeses, 0, 70).ok());
        QVERIFY(jogo.mercado().receber(12, hoje, seisMeses, 0, 50).ok());
        const qint64 saldo = jogo.financas().saldo();

        QVERIFY(!jogo.mercado().emprestar(3, 3, hoje, seisMeses, 1000, 70).ok());
        QVERIFY(!jogo.mercado().receber(3, hoje, seisMeses, 1000, 70).ok());
        QVERIFY(!jogo.mercado().vender(3, 2, hoje).ok());
        QVERIFY(!jogo.mercado().comprar(3, hoje, QDate(2029, 1, 1), 1000).ok());
        QVERIFY(!jogo.dispensarJogador(3).ok());
        QVERIFY(!jogo.mercado().vender(12, 3, hoje).ok());
        QVERIFY(!jogo.dispensarJogador(12).ok());
        QCOMPARE(jogo.financas().saldo(), saldo);
        QCOMPARE(jogo.mercado().emprestimos().size(), 2);
        for (const Jogador& j : jogo.mercado().pesquisarDisponiveis({}))
            QVERIFY(j.id() != 3 && j.id() != 12);
        QCOMPARE(jogo.erroConsistencia(), QString());
    }

    void emprestimosInvalidos()
    {
        Jogo jogo(hoje, 1000);
        QVERIFY(preencherDadosIniciais(jogo).ok());
        GestorMercado& m = jogo.mercado();
        QVERIFY(!m.emprestar(3, 2, hoje, hoje, 0, 70).ok());                 // datas
        QVERIFY(!m.emprestar(3, 2, hoje, seisMeses, 0, 101).ok());           // percentagem
        QVERIFY(!m.emprestar(3, 2, hoje, seisMeses, 0, -1).ok());
        QVERIFY(!m.emprestar(3, 2, hoje, seisMeses, -1, 50).ok());           // taxa
        QVERIFY(!m.emprestar(3, 1, hoje, seisMeses, 0, 50).ok());            // mesmo clube
        QVERIFY(!m.emprestar(3, 99, hoje, seisMeses, 0, 50).ok());
        QVERIFY(!m.emprestar(12, 3, hoje, seisMeses, 0, 50).ok());           // nao e nosso
        QVERIFY(!m.emprestar(3, 2, hoje, QDate(2027, 7, 1), 0, 50).ok());    // passa do contrato
        QVERIFY(!m.receber(12, hoje, seisMeses, 1001, 50).ok());             // saldo
        QVERIFY(!m.receber(1, hoje, seisMeses, 0, 50).ok());                 // ja e nosso
        QVERIFY(m.emprestimos().isEmpty());
        QCOMPARE(jogo.financas().saldo(), qint64(1000));
        QVERIFY(m.emprestar(3, 2, hoje, QDate(2027, 6, 30), 0, 0).ok());     // limites aceites
        QVERIFY(m.emprestar(1, 2, hoje, seisMeses, 0, 100).ok());
    }

    void devolucaoNoFim()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        const qint64 antes = jogo.massaSalarial();
        QVERIFY(jogo.mercado().emprestar(3, 2, hoje, seisMeses, 0, 70).ok());
        QVERIFY(jogo.mercado().receber(12, hoje, seisMeses, 0, 50).ok());
        QVERIFY(jogo.mercado().finalizarEmprestimos(seisMeses.addDays(-1)).isEmpty());
        QCOMPARE(jogo.mercado().finalizarEmprestimos(seisMeses), QVector<int>({ 3, 12 }));
        QCOMPARE(jogo.plantel().buscarJogador(3)->idClubeAtual(), ID_NOSSO_CLUBE);
        QCOMPARE(jogo.plantel().buscarJogador(12)->idClubeAtual(), 2);
        QCOMPARE(jogo.massaSalarial(), antes);
        QVERIFY(jogo.mercado().finalizarEmprestimos(seisMeses).isEmpty());
        QCOMPARE(jogo.erroConsistencia(), QString());
        QVERIFY(jogo.mercado().emprestar(3, 3, seisMeses, seisMeses.addDays(30), 0, 70).ok());
    }
};

QTEST_APPLESS_MAIN(TestMercado)
#include "tst_mercado.moc"
