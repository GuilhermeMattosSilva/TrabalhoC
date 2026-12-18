#include "ui/Pagina.h"

#include "services/Jogo.h"

#include <QMessageBox>

Pagina::Pagina(Jogo& jogo, QWidget *parent)
    : QWidget(parent)
    , m_jogo(jogo)
{
}

void Pagina::concluir(const Resultado& resultado)
{
    if (resultado.ok())
        emit dadosAlterados();
    else
        QMessageBox::warning(this, "Operação não realizada", resultado.mensagem());
}

QString Pagina::nomeJogador(int idJogador) const
{
    const Jogador* jogador = m_jogo.plantel().buscarJogador(idJogador);
    return jogador ? jogador->nome() : QString();
}

QString Pagina::nomeClube(int idClube) const
{
    const Clube* clube = m_jogo.plantel().buscarClube(idClube);
    return clube ? clube->nome() : paraTexto(EstadoJogador::SemClube);
}
