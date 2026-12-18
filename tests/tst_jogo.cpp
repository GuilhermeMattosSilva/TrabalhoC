#include "services/DadosIniciais.h"

#include <QtTest>

class TestJogo : public QObject
{
    Q_OBJECT

private:
    const QDate hoje { 2026, 7, 1 };

    static void avancar(Jogo& jogo, int semanas)
    {
        for (int i = 0; i < semanas; ++i)
            jogo.avancarSemana();
    }

private slots:
    void salariosAoMudarDeMes()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        avancar(jogo, 4); // 29 de julho
        QCOMPARE(jogo.financas().saldo(), Jogo::SALDO_INICIAL);
        const qint64 massa = jogo.massaSalarial();
        QCOMPARE(massa, qint64(201000));
        QCOMPARE(jogo.avancarSemana().size(), 1); // 5 de agosto
        QCOMPARE(jogo.financas().saldo(), Jogo::SALDO_INICIAL - massa);
        avancar(jogo, 3); // continua em agosto
        QCOMPARE(jogo.financas().saldo(), Jogo::SALDO_INICIAL - massa);
    }

    void umAnoTemDozeSalarios()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        while (jogo.dataAtual() < QDate(2027, 7, 1))
            jogo.avancarSemana();
        QCOMPARE(jogo.financas().financas().movimentos().size(), 12);
    }

    void emprestimoTerminaSozinho()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        QVERIFY(jogo.mercado().emprestar(3, 2, hoje, hoje.addDays(10), 0, 70).ok());
        avancar(jogo, 1);
        QVERIFY(jogo.mercado().emprestimoAtivo(3));
        avancar(jogo, 1);
        QVERIFY(!jogo.mercado().emprestimoAtivo(3));
        QVERIFY(jogo.situacao(*jogo.plantel().buscarJogador(3)) == Situacao::NoClube);
        QCOMPARE(jogo.erroConsistencia(), QString());
    }

    void contratoTerminaDepoisDoUltimoDia()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        const int id = jogo.plantel().proximoIdJogador();
        const Jogador ficha(id, "João Silva", 19, Posicao::PL, 1, 70, 85);
        QVERIFY(jogo.inscreverJogador(ficha, ID_NOSSO_CLUBE, hoje, hoje.addDays(7), 1000).ok());
        avancar(jogo, 1);
        QVERIFY(jogo.contratos().contratoAtivo(id));
        avancar(jogo, 1);
        QVERIFY(!jogo.contratos().contratoAtivo(id));
        QVERIFY(jogo.plantel().buscarJogador(id)->estado() == EstadoJogador::SemClube);
        QCOMPARE(jogo.erroConsistencia(), QString());
    }

    // O emprestimo e o contrato acabam na mesma semana.
    void emprestimoEContratoTerminamJuntos()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        QVERIFY(jogo.mercado().emprestar(3, 2, hoje, QDate(2027, 6, 30), 0, 70).ok());
        while (jogo.dataAtual() <= QDate(2027, 6, 30))
            jogo.avancarSemana();
        QVERIFY(jogo.plantel().buscarJogador(3)->estado() == EstadoJogador::SemClube);
        QCOMPARE(jogo.erroConsistencia(), QString());
    }

    void cincoAnosSemIncoerencias()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        for (int i = 0; i < 260; ++i) {
            jogo.avancarSemana();
            QCOMPARE(jogo.erroConsistencia(), QString());
        }
        QCOMPARE(jogo.plantel().pesquisar({}).size(), 17);
        QCOMPARE(jogo.massaSalarial(), qint64(0)); // todos os contratos terminaram
    }
};

QTEST_APPLESS_MAIN(TestJogo)
#include "tst_jogo.moc"
