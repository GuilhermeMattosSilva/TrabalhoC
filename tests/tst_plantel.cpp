#include "services/DadosIniciais.h"

#include <QtTest>

class TestPlantel : public QObject
{
    Q_OBJECT

private:
    static Jogador joao(int id, int idClube = 1)
    {
        Jogador j(id, "João Silva", 19, Posicao::PL, 5000000, 70, 85);
        j.setClubeAtual(idClube, EstadoJogador::NoClube);
        return j;
    }

    static GestorPlantel gestorComJoao()
    {
        GestorPlantel g;
        g.adicionarClube(Clube(1, "Nosso"));
        g.adicionarClube(Clube(2, "Outro"));
        g.adicionarJogador(joao(1));
        return g;
    }

private slots:
    void adicionarEBuscar()
    {
        const GestorPlantel g = gestorComJoao();
        QVERIFY(g.buscarJogador(1));
        QCOMPARE(g.buscarJogador(1)->nome(), QString("João Silva"));
        QVERIFY(!g.buscarJogador(99));
        QCOMPARE(g.proximoIdJogador(), 2);
        QCOMPARE(GestorPlantel().proximoIdJogador(), 1);
    }

    void adicionarRejeitaDadosErrados()
    {
        GestorPlantel g = gestorComJoao();
        QVERIFY(!g.adicionarJogador(joao(1)).ok());     // ID repetido
        QVERIFY(!g.adicionarJogador(joao(2, 99)).ok()); // clube inexistente
        QVERIFY(!g.adicionarJogador(Jogador(2, "", 19, Posicao::PL, 0, 70, 85)).ok());
        QVERIFY(!g.adicionarClube(Clube(1, "Repetido")).ok());
        QCOMPARE(g.pesquisar({}).size(), 1);
    }

    void editarMantemClubeEEstado()
    {
        GestorPlantel g = gestorComJoao();
        QVERIFY(g.atualizarEstado(1, EstadoJogador::Emprestado).ok());
        QVERIFY(g.editarJogador(Jogador(1, "João Santos", 20, Posicao::EE, 6000000, 72, 86)).ok());
        const Jogador* j = g.buscarJogador(1);
        QCOMPARE(j->nome(), QString("João Santos"));
        QCOMPARE(j->idade(), 20);
        QCOMPARE(j->idClubeAtual(), 1);
        QVERIFY(j->estado() == EstadoJogador::Emprestado);
    }

    void editarInvalidoNaoAltera()
    {
        GestorPlantel g = gestorComJoao();
        QVERIFY(!g.editarJogador(Jogador(1, "Outro", 10, Posicao::PL, 0, 70, 85)).ok());
        QVERIFY(!g.editarJogador(joao(99)).ok());
        QCOMPARE(g.buscarJogador(1)->nome(), QString("João Silva"));
    }

    void removerNaoApagaOJogador()
    {
        GestorPlantel g = gestorComJoao();
        QVERIFY(g.removerDoClube(1).ok());
        QVERIFY(g.buscarJogador(1));
        QVERIFY(g.buscarJogador(1)->estado() == EstadoJogador::SemClube);
        QVERIFY(!g.removerDoClube(1).ok());
        QVERIFY(!g.removerDoClube(99).ok());
        QCOMPARE(g.proximoIdJogador(), 2);
    }

    void removerBloqueiaEmprestado()
    {
        GestorPlantel g = gestorComJoao();
        g.atualizarEstado(1, EstadoJogador::Emprestado);
        QVERIFY(!g.removerDoClube(1).ok());
        QCOMPARE(g.buscarJogador(1)->idClubeAtual(), 1);
    }

    void mudarClube()
    {
        GestorPlantel g = gestorComJoao();
        QVERIFY(!g.mudarClube(1, 99).ok());
        QVERIFY(g.mudarClube(1, 2).ok());
        QCOMPARE(g.buscarJogador(1)->idClubeAtual(), 2);
        QCOMPARE(g.pesquisar({}).size(), 1); // mudou de clube, nao foi copiado
        QVERIFY(!g.atualizarEstado(1, EstadoJogador::SemClube).ok());
    }

    void pesquisarCombinaFiltros()
    {
        GestorPlantel g = gestorComJoao();
        g.adicionarJogador(joao(2, 2));
        FiltroJogadores f;
        f.nome = " SILVA ";
        QCOMPARE(g.pesquisar(f).size(), 2);
        f.idClube = 1;
        QCOMPARE(g.pesquisar(f).size(), 1);
        f.posicao = Posicao::PL;
        f.estado = EstadoJogador::NoClube;
        QCOMPARE(g.pesquisar(f).size(), 1);
        f.estado = EstadoJogador::Emprestado;
        QCOMPARE(g.pesquisar(f).size(), 0);
        f.estado.reset();
        f.posicao = Posicao::GR;
        QCOMPARE(g.pesquisar(f).size(), 0);
    }

    void dadosIniciaisSaoValidos()
    {
        Jogo jogo;
        const Resultado r = preencherDadosIniciais(jogo);
        QVERIFY2(r.ok(), qPrintable(r.mensagem()));
        FiltroJogadores f;
        f.idClube = ID_NOSSO_CLUBE;
        QCOMPARE(jogo.plantel().pesquisar(f).size(), 11);
        QCOMPARE(jogo.plantel().clubes().size(), 3);
    }
};

QTEST_APPLESS_MAIN(TestPlantel)
#include "tst_plantel.moc"
