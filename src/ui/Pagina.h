#ifndef PAGINA_H
#define PAGINA_H

#include <QWidget>

class Jogo;
class Resultado;

// Classe base das paginas do menu. A janela principal trata todas da mesma
// maneira e chama atualizar() sem saber de que pagina se trata (polimorfismo).
// As paginas nao contem regras: pedem as operacoes aos gestores.
class Pagina : public QWidget
{
    Q_OBJECT

public:
    // O jogo tem de existir enquanto a pagina existir.
    explicit Pagina(Jogo& jogo, QWidget *parent = nullptr);

    // Volta a mostrar os dados atuais do jogo.
    virtual void atualizar() = 0;

signals:
    // A janela principal responde gravando o jogo e atualizando as paginas.
    void dadosAlterados();

protected:
    // Mostra o erro ou, se correu bem, avisa que os dados mudaram.
    void concluir(const Resultado& resultado);

    QString nomeJogador(int idJogador) const;
    QString nomeClube(int idClube) const;

    Jogo& m_jogo;
};

#endif // PAGINA_H
