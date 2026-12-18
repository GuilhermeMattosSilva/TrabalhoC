#include "data/GestorDados.h"
#include "services/DadosIniciais.h"

#include <QFile>
#include <QTemporaryDir>
#include <QtTest>

class TestDados : public QObject
{
    Q_OBJECT

private:
    QTemporaryDir m_pasta;

    static QByteArray lerTudo(const QString& caminho)
    {
        QFile ficheiro(caminho);
        return ficheiro.open(QIODevice::ReadOnly) ? ficheiro.readAll() : QByteArray();
    }

    // Um jogo com pelo menos um registo de cada tipo.
    static void jogar(Jogo& jogo)
    {
        const QDate hoje = jogo.dataAtual();
        QVERIFY(preencherDadosIniciais(jogo).ok());
        QVERIFY(jogo.mercado().comprar(16, hoje, QDate(2030, 6, 30), 26000).ok());
        QVERIFY(jogo.mercado().vender(2, 3, hoje).ok());
        QVERIFY(jogo.mercado().emprestar(3, 2, hoje, QDate(2027, 1, 1), 100000, 70).ok());
        QVERIFY(jogo.mercado().receber(12, hoje, hoje.addDays(7), 50000, 50).ok());
        QVERIFY(jogo.olheiros().iniciarObservacao(1, 14, hoje).ok());
        QVERIFY(jogo.dispensarJogador(5).ok());
        for (int i = 0; i < 6; ++i)
            jogo.avancarSemana();
        QVERIFY(jogo.olheiros().iniciarObservacao(1, 13, jogo.dataAtual()).ok());
    }

private slots:
    void gravarELerPreservaTudo()
    {
        Jogo jogo;
        jogar(jogo);
        const GestorDados primeiro(m_pasta.filePath("sub/a.json")); // cria a pasta
        QVERIFY(!primeiro.existe());
        QVERIFY(primeiro.guardar(jogo).ok());

        QString erro;
        const auto lido = primeiro.carregar(erro);
        QVERIFY2(lido, qPrintable(erro));
        QCOMPARE(lido->financas().saldo(), jogo.financas().saldo());
        QCOMPARE(lido->dataAtual(), jogo.dataAtual());
        QCOMPARE(lido->massaSalarial(), jogo.massaSalarial());

        // Voltar a gravar o jogo lido tem de produzir um ficheiro igual.
        const GestorDados segundo(m_pasta.filePath("b.json"));
        QVERIFY(segundo.guardar(*lido).ok());
        QCOMPARE(lerTudo(segundo.caminho()), lerTudo(primeiro.caminho()));

        // Reabrir nao repete os salarios do mes.
        jogo.avancarSemana();
        lido->avancarSemana();
        QCOMPARE(lido->financas().saldo(), jogo.financas().saldo());
    }

    void ficheirosEstragadosDaoErro_data()
    {
        QTest::addColumn<QByteArray>("antes");
        QTest::addColumn<QByteArray>("depois");
        QTest::newRow("json cortado") << QByteArray("\"versao\"") << QByteArray("\"versao");
        QTest::newRow("versao") << QByteArray("\"versao\": 1") << QByteArray("\"versao\": 9");
        QTest::newRow("lista em falta") << QByteArray("\"contratos\"") << QByteArray("\"outros\"");
        QTest::newRow("posicao") << QByteArray("\"posicao\": \"GR\"") << QByteArray("\"posicao\": \"XX\"");
        QTest::newRow("idade") << QByteArray("\"idade\": 29") << QByteArray("\"idade\": 5");
        QTest::newRow("contrato noutro clube")
            << QByteArray("\"idClube\": 1,") << QByteArray("\"idClube\": 2,");
        QTest::newRow("data") << QByteArray("\"fim\": \"2028-06-30\"") << QByteArray("\"fim\": \"abc\"");
    }

    void ficheirosEstragadosDaoErro()
    {
        QFETCH(QByteArray, antes);
        QFETCH(QByteArray, depois);
        Jogo jogo;
        QVERIFY(preencherDadosIniciais(jogo).ok());
        const GestorDados dados(m_pasta.filePath("c.json"));
        QVERIFY(dados.guardar(jogo).ok());

        QByteArray conteudo = lerTudo(dados.caminho());
        const qsizetype posicao = conteudo.indexOf(antes);
        QVERIFY(posicao >= 0);
        conteudo.replace(posicao, antes.size(), depois);
        QFile ficheiro(dados.caminho());
        QVERIFY(ficheiro.open(QIODevice::WriteOnly));
        ficheiro.write(conteudo);
        ficheiro.close();

        QString erro;
        QVERIFY(!dados.carregar(erro));
        QVERIFY(!erro.isEmpty());
    }

    void ficheiroInexistente()
    {
        QString erro;
        QVERIFY(!GestorDados(m_pasta.filePath("nada.json")).carregar(erro));
        QVERIFY(!erro.isEmpty());
    }
};

QTEST_APPLESS_MAIN(TestDados)
#include "tst_dados.moc"
