#include "services/DadosIniciais.h"

#include <QtTest>

class TestContratos : public QObject
{
    Q_OBJECT

private:
    const QDate hoje { 2026, 7, 1 };
    static Jogador joao(int id) { return Jogador(id, "João Silva", 19, Posicao::PL, 5000000, 70, 85); }

private slots:
    // Exemplo do plano: João Silva, 20.000 euros por mes ate 30/06/2028, renova ate 2029.
    void inscreverERenovar()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        const int id = jogo.plantel().proximoIdJogador();
        QVERIFY(jogo.inscreverJogador(joao(id), ID_NOSSO_CLUBE, hoje, QDate(2028, 6, 30), 20000).ok());
        QCOMPARE(jogo.contratos().contratoAtivo(id)->fim(), QDate(2028, 6, 30));
        QVERIFY(jogo.situacao(*jogo.plantel().buscarJogador(id)) == Situacao::NoClube);

        QVERIFY(jogo.contratos().renovarContrato(id, QDate(2029, 6, 30), 20000).ok());
        QCOMPARE(jogo.contratos().contratoAtivo(id)->fim(), QDate(2029, 6, 30));
        // Mesma data: altera so o salario.
        QVERIFY(jogo.contratos().renovarContrato(id, QDate(2029, 6, 30), 25000).ok());
        QCOMPARE(jogo.contratos().contratoAtivo(id)->salarioMensal(), qint64(25000));
        QCOMPARE(jogo.erroConsistencia(), QString());
    }

    void contratoInvalidoNaoCriaJogador()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        const int id = jogo.plantel().proximoIdJogador();
        QVERIFY(!jogo.inscreverJogador(joao(id), ID_NOSSO_CLUBE, hoje, hoje, 20000).ok());
        QVERIFY(!jogo.inscreverJogador(joao(id), ID_NOSSO_CLUBE, hoje, QDate(2028, 6, 30), 0).ok());
        QVERIFY(!jogo.plantel().buscarJogador(id));
    }

    void renovacaoInvalidaNaoAltera()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        const Contrato antes = *jogo.contratos().contratoAtivo(1);
        QVERIFY(!jogo.contratos().renovarContrato(1, antes.fim().addDays(-1), 50000).ok());
        QVERIFY(!jogo.contratos().renovarContrato(1, antes.fim().addYears(1), 0).ok());
        QVERIFY(!jogo.contratos().renovarContrato(99, antes.fim(), 1000).ok());
        QCOMPARE(jogo.contratos().contratoAtivo(1)->fim(), antes.fim());
        QCOMPARE(jogo.contratos().contratoAtivo(1)->salarioMensal(), antes.salarioMensal());
    }

    void soUmContratoAtivoPorJogador()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        QVERIFY(!jogo.contratos().criarContrato(1, ID_NOSSO_CLUBE, hoje, QDate(2030, 1, 1), 1000).ok());
        QVERIFY(!jogo.contratos().criarContrato(99, ID_NOSSO_CLUBE, hoje, QDate(2030, 1, 1), 1000).ok());
    }

    void dispensarTerminaContrato()
    {
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        QVERIFY(jogo.dispensarJogador(1).ok());
        QVERIFY(!jogo.contratos().contratoAtivo(1));
        QVERIFY(jogo.plantel().buscarJogador(1)->estado() == EstadoJogador::SemClube);
        QVERIFY(!jogo.dispensarJogador(1).ok());
        QVERIFY(!jogo.dispensarJogador(12).ok()); // de outro clube
        QVERIFY(jogo.contratos().contratoAtivo(12));
        QCOMPARE(jogo.erroConsistencia(), QString());
    }

    void avisoDeVencimento()
    {
        const Contrato c(1, 1, hoje, hoje.addDays(181), 1000);
        QVERIFY(!GestorContratos::venceEmBreve(c, hoje));
        QVERIFY(GestorContratos::venceEmBreve(c, hoje.addDays(1)));
    }
};

QTEST_APPLESS_MAIN(TestContratos)
#include "tst_contratos.moc"
