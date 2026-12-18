#include "services/GestorFinancas.h"

#include <QtTest>

class TestFinancas : public QObject
{
    Q_OBJECT

private:
    const QDate hoje { 2026, 7, 1 };

private slots:
    void exemploDoPlano()
    {
        GestorFinancas g(30000000, hoje);
        QVERIFY(g.registarMovimento(TipoMovimento::CompraJogador, 5000000, hoje, "Compra").ok());
        QCOMPARE(g.saldo(), qint64(25000000));
        QVERIFY(g.registarMovimento(TipoMovimento::Observacao, 10000, hoje, "Observação").ok());
        QCOMPARE(g.saldo(), qint64(24990000));
        QVERIFY(g.registarMovimento(TipoMovimento::VendaJogador, 1000000, hoje, "Venda").ok());
        QCOMPARE(g.financas().totalReceitas(), qint64(1000000));
        QCOMPARE(g.financas().totalDespesas(), qint64(5010000));
        QCOMPARE(g.financas().movimentos().size(), 3);
    }

    void movimentosRecusadosNaoFicamNoHistorico()
    {
        GestorFinancas g(100, hoje);
        QVERIFY(g.podeDebitar(100));
        QVERIFY(!g.podeDebitar(101));
        QVERIFY(!g.podeDebitar(-1));
        QVERIFY(!g.registarMovimento(TipoMovimento::CompraJogador, 101, hoje, "").ok());
        QVERIFY(!g.registarMovimento(TipoMovimento::VendaJogador, 0, hoje, "").ok());
        QVERIFY(!g.registarMovimento(TipoMovimento::VendaJogador, -5, hoje, "").ok());
        QVERIFY(!g.registarMovimento(TipoMovimento::VendaJogador, 5, QDate(), "").ok());
        QCOMPARE(g.saldo(), qint64(100));
        QVERIFY(g.financas().movimentos().isEmpty());
    }

    void salariosUmaVezPorMes()
    {
        GestorFinancas g(1000, hoje);
        QVERIFY(!g.pagarSalarios(600, QDate(2026, 7, 29)).ok());
        QVERIFY(g.pagarSalarios(600, QDate(2026, 8, 5)).ok());
        QVERIFY(!g.pagarSalarios(600, QDate(2026, 8, 12)).ok());
        QCOMPARE(g.saldo(), qint64(400));
        // Sao obrigatorios: podem deixar o saldo negativo.
        QVERIFY(g.pagarSalarios(600, QDate(2026, 9, 2)).ok());
        QCOMPARE(g.saldo(), qint64(-200));
        QVERIFY(!g.registarMovimento(TipoMovimento::Observacao, 1, hoje, "").ok());
        QVERIFY(g.pagarSalarios(0, QDate(2026, 10, 1)).ok());
        QCOMPARE(g.financas().movimentos().size(), 2);
    }
};

QTEST_APPLESS_MAIN(TestFinancas)
#include "tst_financas.moc"
