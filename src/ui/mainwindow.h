#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>

class GestorDados;
class Jogo;
class Pagina;

QT_BEGIN_NAMESPACE
class QLabel;
class QListWidget;
class QStackedWidget;
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // O jogo e os dados sao criados no main e tem de existir enquanto a janela existir.
    MainWindow(Jogo& jogo, const GestorDados& dados, QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    // Acrescenta uma entrada ao menu lateral e a pagina correspondente.
    void adicionarPagina(const QString& titulo, Pagina *pagina);

    void avancarSemana();
    // Grava o jogo e volta a mostrar os dados em todas as paginas.
    void aoAlterarDados();
    void atualizarTudo();

    Jogo& m_jogo;
    const GestorDados& m_dados;
    Ui::MainWindow *ui;
    QLabel *m_data;
    QLabel *m_saldo;
    QListWidget *m_menu;
    QStackedWidget *m_pilha;
    QVector<Pagina*> m_paginas;
};
#endif // MAINWINDOW_H
