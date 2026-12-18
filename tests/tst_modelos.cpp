#include "models/Clube.h"
#include "models/Jogador.h"
#include "services/Resultado.h"

#include <QtTest>

class TestModelos : public QObject
{
    Q_OBJECT

private:
    static Jogador joao() { return Jogador(1, "João Silva", 19, Posicao::PL, 5000000, 70, 85); }

private slots:
    void posicaoIdaEVolta()
    {
        for (Posicao posicao : todasAsPosicoes())
            QVERIFY(posicaoDeTexto(paraTexto(posicao)) == posicao);
        QVERIFY(!posicaoDeTexto("XX"));
    }

    void resultadoGuardaMensagem()
    {
        QVERIFY(Resultado::sucesso().ok());
        const Resultado erro = Resultado::erro("Saldo insuficiente");
        QVERIFY(!erro.ok());
        QCOMPARE(erro.mensagem(), QString("Saldo insuficiente"));
    }

    void jogadorNovoValidoESemClube()
    {
        const Jogador j = joao();
        QCOMPARE(j.erroValidacao(), QString());
        QCOMPARE(j.nome(), QString("João Silva"));
        QCOMPARE(j.idClubeAtual(), SEM_CLUBE);
        QVERIFY(j.estado() == EstadoJogador::SemClube);
    }

    void construtorComDadosInvalidosEDetetado()
    {
        QVERIFY(!Jogador(0, "A", 19, Posicao::PL, 0, 70, 85).erroValidacao().isEmpty());
        QVERIFY(!Jogador(1, "  ", 19, Posicao::PL, 0, 70, 85).erroValidacao().isEmpty());
        QVERIFY(!Jogador(1, "A", 14, Posicao::PL, 0, 70, 85).erroValidacao().isEmpty());
        QVERIFY(!Jogador(1, "A", 19, Posicao::PL, -1, 70, 85).erroValidacao().isEmpty());
        QVERIFY(!Jogador(1, "A", 19, Posicao::PL, 0, 90, 85).erroValidacao().isEmpty());
    }

    void settersInvalidosNaoAlteram()
    {
        Jogador j = joao();
        QVERIFY(!j.setNome("   "));
        QVERIFY(!j.setIdade(51));
        QVERIFY(!j.setValorMercado(-1));
        QVERIFY(!j.setAvaliacao(90, 80));
        QVERIFY(!j.setAvaliacao(0, 80));
        QVERIFY(!j.setAvaliacao(80, 101));
        QCOMPARE(j.nome(), QString("João Silva"));
        QCOMPARE(j.idade(), 19);
        QCOMPARE(j.valorMercado(), qint64(5000000));
        QCOMPARE(j.qualidade(), 70);
        QCOMPARE(j.potencial(), 85);
    }

    void clubeEEstadoTemDeSerCoerentes()
    {
        Jogador j = joao();
        QVERIFY(j.setClubeAtual(2, EstadoJogador::NoClube));
        QVERIFY(!j.setClubeAtual(SEM_CLUBE, EstadoJogador::Emprestado));
        QVERIFY(!j.setClubeAtual(3, EstadoJogador::SemClube));
        QVERIFY(!j.setClubeAtual(-1, EstadoJogador::NoClube));
        QCOMPARE(j.idClubeAtual(), 2);
        QVERIFY(j.estado() == EstadoJogador::NoClube);
        QVERIFY(j.setClubeAtual(SEM_CLUBE, EstadoJogador::SemClube));
    }

    void clubeValida()
    {
        Clube clube(1, " Atlético Exemplo ");
        QVERIFY(clube.valido());
        QCOMPARE(clube.nome(), QString("Atlético Exemplo"));
        QVERIFY(!clube.setNome(""));
        QCOMPARE(clube.nome(), QString("Atlético Exemplo"));
        QVERIFY(!Clube(SEM_CLUBE, "X").valido());
    }
};

QTEST_APPLESS_MAIN(TestModelos)
#include "tst_modelos.moc"
