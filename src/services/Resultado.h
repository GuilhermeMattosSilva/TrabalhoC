#ifndef RESULTADO_H
#define RESULTADO_H

#include <QString>

// Resposta de uma operacao de um gestor.
// Em caso de erro, a mensagem pode ser mostrada diretamente ao utilizador.
class Resultado
{
public:
    static Resultado sucesso() { return Resultado(true, QString()); }
    static Resultado erro(const QString& mensagem) { return Resultado(false, mensagem); }

    bool ok() const { return m_ok; }
    QString mensagem() const { return m_mensagem; }

private:
    // Construtor privado: so se cria um Resultado com sucesso() ou erro().
    Resultado(bool ok, const QString& mensagem) : m_ok(ok), m_mensagem(mensagem) {}

    bool m_ok;
    QString m_mensagem;
};

#endif // RESULTADO_H
