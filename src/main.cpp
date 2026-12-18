#include "data/GestorDados.h"
#include "services/DadosIniciais.h"
#include "ui/mainwindow.h"

#include <QApplication>
#include <QDateTime>
#include <QFile>
#include <QLocale>
#include <QMessageBox>
#include <QPushButton>
#include <QStandardPaths>

namespace {
// Le o jogo gravado ou cria um novo. Devolve nullptr se nao for possivel continuar.
std::unique_ptr<Jogo> abrirJogo(const GestorDados& dados)
{
    if (dados.existe()) {
        QString erro;
        auto jogo = dados.carregar(erro);
        if (jogo)
            return jogo;

        // O ficheiro estragado nunca e apagado: fica guardado com outro nome.
        QMessageBox pergunta(QMessageBox::Warning, "Jogo gravado com problemas",
                             erro + "\n\nComeçar um jogo novo? O ficheiro atual é guardado à parte.");
        QPushButton *novo = pergunta.addButton("Começar jogo novo", QMessageBox::AcceptRole);
        pergunta.addButton("Sair", QMessageBox::RejectRole);
        pergunta.exec();
        if (pergunta.clickedButton() != novo)
            return nullptr;
        const QString copia = dados.caminho() + "."
            + QDateTime::currentDateTime().toString("yyyyMMdd-HHmmss") + ".bak";
        if (!QFile::rename(dados.caminho(), copia)) {
            QMessageBox::critical(nullptr, "Erro", "Não foi possível guardar a cópia do ficheiro.");
            return nullptr;
        }
    }

    auto jogo = std::make_unique<Jogo>();
    const Resultado resultado = preencherDadosIniciais(*jogo);
    if (!resultado.ok()) {
        QMessageBox::critical(nullptr, "Erro nos dados iniciais", resultado.mensagem());
        return nullptr;
    }
    return jogo;
}
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QApplication::setApplicationName("GestorClubeFutebol");
    QLocale::setDefault(QLocale(QLocale::Portuguese, QLocale::Portugal));

    const QString pasta = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    const GestorDados dados(pasta + "/jogo.json");
    const std::unique_ptr<Jogo> jogo = abrirJogo(dados);
    if (!jogo)
        return 1;

    MainWindow w(*jogo, dados);
    w.show();
    return QApplication::exec();
}
