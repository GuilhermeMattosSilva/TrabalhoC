#include "services/DadosIniciais.h"

#include <QtTest>

class TestOlheiros : public QObject
{
    Q_OBJECT

private:
    const QDate hoje { 2026, 7, 1 };

private slots:
    void observarCobraEGeraRelatorio()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        GestorOlheiros& g = jogo.olheiros();
        QVERIFY(g.iniciarObservacao(1, 12, hoje).ok());
        QCOMPARE(jogo.financas().saldo(), qint64(29990000));
        QVERIFY(g.ocupado(1));
        QVERIFY(!g.ultimoRelatorio(12));
        QVERIFY(g.concluirObservacoes(hoje.addDays(13)).isEmpty());
        QCOMPARE(g.concluirObservacoes(hoje.addDays(14)), QVector<int>({ 12 }));
        QVERIFY(!g.ocupado(1));

        const RelatorioOlheiro* r = g.ultimoRelatorio(12);
        QVERIFY(r);
        QCOMPARE(r->valorMercado(), qint64(5000000));
        QVERIFY(!r->recomendacao().isEmpty());
        // O jogador verdadeiro nao muda.
        QCOMPARE(jogo.plantel().buscarJogador(12)->qualidade(), 72);
        QCOMPARE(jogo.plantel().buscarJogador(12)->potencial(), 88);
        QVERIFY(g.concluirObservacoes(hoje.addDays(21)).isEmpty());
    }

    void observacoesRecusadasNaoCobram()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        GestorOlheiros& g = jogo.olheiros();
        QVERIFY(!g.iniciarObservacao(2, 12, hoje).ok());  // por contratar
        QVERIFY(!g.iniciarObservacao(1, 1, hoje).ok());   // do nosso clube
        QVERIFY(!g.iniciarObservacao(1, 99, hoje).ok());
        QCOMPARE(jogo.financas().saldo(), Jogo::SALDO_INICIAL);

        QVERIFY(g.contratar(2).ok());
        QVERIFY(!g.contratar(2).ok());
        QVERIFY(g.iniciarObservacao(1, 12, hoje).ok());
        QVERIFY(!g.iniciarObservacao(1, 13, hoje).ok());  // olheiro ocupado
        QVERIFY(!g.iniciarObservacao(2, 12, hoje).ok());  // ja a ser observado
        QCOMPARE(g.relatorios().size(), 1);

        Jogo semDinheiro(hoje, 9999);
        QVERIFY(preencherDadosIniciais(semDinheiro).ok());
        QVERIFY(!semDinheiro.olheiros().iniciarObservacao(1, 12, hoje).ok());
        QVERIFY(semDinheiro.olheiros().relatorios().isEmpty());
    }

    void margemDeErro()
    {
        const Olheiro o(1, "Ana", Especialidade::Avancados, 100, 1, 60);
        QCOMPARE(o.margemErro(Posicao::GR), 8);
        QCOMPARE(o.margemErro(Posicao::PL), 4);
        QCOMPARE(Olheiro(1, "Ana", Especialidade::Medios, 100, 1, 100).margemErro(Posicao::GR), 0);
    }

    void estimativaRespeitaMargem()
    {
        for (int i = 0; i < 300; ++i) {
            Jogo jogo;
            QVERIFY(preencherDadosIniciais(jogo).ok());
            QVERIFY(jogo.olheiros().contratar(3).ok()); // margem 8 fora da especialidade
            QVERIFY(jogo.olheiros().iniciarObservacao(3, 13, hoje).ok()); // GR, 73 e 76
            jogo.olheiros().concluirObservacoes(hoje.addDays(21));
            const RelatorioOlheiro* r = jogo.olheiros().ultimoRelatorio(13);
            QVERIFY(qAbs(r->qualidade() - 73) <= 8);
            QVERIFY(r->potencial() >= r->qualidade() && r->potencial() <= 84);
        }
    }

    void recomendacoes()
    {
        const auto texto = [this](int qualidade, int potencial) {
            RelatorioOlheiro r(1, 1, hoje, hoje);
            r.concluir(qualidade, potencial, 0);
            return r.recomendacao();
        };
        QCOMPARE(texto(72, 80), QString("Contratar"));
        QCOMPARE(texto(71, 80), QString("Contratar a pensar no futuro"));
        QCOMPARE(texto(74, 79), QString("Contratar como reforço imediato"));
        QCOMPARE(texto(73, 79), QString("Não contratar"));
    }
};

QTEST_APPLESS_MAIN(TestOlheiros)
#include "tst_olheiros.moc"
