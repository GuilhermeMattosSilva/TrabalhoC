#include "services/Jogo.h"

#include <QLocale>

Jogo::Jogo(QDate dataAtual, qint64 saldoInicial, QDate ultimoMesPago)
    : m_dataAtual(dataAtual)
    , m_contratos(m_plantel)
    , m_financas(saldoInicial, ultimoMesPago.isValid() ? ultimoMesPago : dataAtual)
    , m_mercado(m_plantel, m_contratos, m_financas)
    , m_olheiros(m_plantel, m_financas)
{
}

Resultado Jogo::inscreverJogador(const Jogador& ficha, int idClube, QDate inicio, QDate fim,
                                 qint64 salario)
{
    // O contrato e validado antes de criar o jogador, para nada ficar a meio.
    const QString erro = Contrato(ficha.id(), idClube, inicio, fim, salario).erroValidacao();
    if (!erro.isEmpty())
        return Resultado::erro(erro);

    Jogador jogador = ficha;
    jogador.setClubeAtual(idClube, EstadoJogador::NoClube);
    const Resultado resultado = m_plantel.adicionarJogador(jogador);
    if (!resultado.ok())
        return resultado;
    return m_contratos.criarContrato(jogador.id(), idClube, inicio, fim, salario);
}

Resultado Jogo::dispensarJogador(int idJogador)
{
    const Jogador* jogador = m_plantel.buscarJogador(idJogador);
    if (jogador && situacao(*jogador) == Situacao::DeFora)
        return Resultado::erro(QStringLiteral("O jogador não pertence ao nosso clube."));
    const Resultado resultado = m_plantel.removerDoClube(idJogador);
    if (!resultado.ok())
        return resultado;
    return m_contratos.terminarContrato(idJogador);
}

Situacao Jogo::situacao(const Jogador& jogador) const
{
    const bool emprestado = jogador.estado() == EstadoJogador::Emprestado;
    if (jogador.idClubeAtual() == ID_NOSSO_CLUBE)
        return emprestado ? Situacao::Recebido : Situacao::NoClube;

    const Contrato* contrato = m_contratos.contratoAtivo(jogador.id());
    if (emprestado && contrato && contrato->idClube() == ID_NOSSO_CLUBE)
        return Situacao::Cedido;
    return Situacao::DeFora;
}

qint64 Jogo::massaSalarial() const
{
    return GestorFinancas::massaSalarial(m_contratos.contratos(), m_mercado.emprestimos());
}

QStringList Jogo::avancarSemana()
{
    QStringList acontecimentos;
    m_dataAtual = m_dataAtual.addDays(7);

    // Os salarios vem primeiro: o mes que acabou e pago com os contratos
    // e emprestimos que ainda estavam em vigor.
    const qint64 salarios = massaSalarial();
    if (m_financas.pagarSalarios(salarios, m_dataAtual).ok() && salarios > 0)
        acontecimentos << QStringLiteral("Salários pagos: %1 €.").arg(QLocale().toString(salarios));

    // Os emprestimos terminam antes dos contratos, para o jogador
    // ja ter regressado se o contrato tambem acabar.
    for (int id : m_mercado.finalizarEmprestimos(m_dataAtual))
        acontecimentos << QStringLiteral("%1 terminou o empréstimo e regressou ao seu clube.")
                              .arg(nomeJogador(id));

    for (int id : m_contratos.terminarVencidos(m_dataAtual)) {
        const bool nosso = m_plantel.buscarJogador(id)->idClubeAtual() == ID_NOSSO_CLUBE;
        m_plantel.mudarClube(id, SEM_CLUBE);
        if (nosso)
            acontecimentos << QStringLiteral("O contrato de %1 terminou e o jogador saiu do clube.")
                                  .arg(nomeJogador(id));
    }

    for (int id : m_olheiros.concluirObservacoes(m_dataAtual))
        acontecimentos << QStringLiteral("O relatório sobre %1 está pronto.").arg(nomeJogador(id));

    return acontecimentos;
}

QString Jogo::erroConsistencia() const
{
    if (!m_plantel.buscarClube(ID_NOSSO_CLUBE))
        return QStringLiteral("Falta o clube do utilizador.");

    for (const Jogador& jogador : m_plantel.pesquisar({})) {
        const Contrato* contrato = m_contratos.contratoAtivo(jogador.id());
        const Emprestimo* emprestimo = m_mercado.emprestimoAtivo(jogador.id());
        bool coerente = false;
        switch (jogador.estado()) {
        case EstadoJogador::SemClube:
            coerente = !contrato && !emprestimo;
            break;
        case EstadoJogador::NoClube:
            coerente = contrato && !emprestimo && contrato->idClube() == jogador.idClubeAtual();
            break;
        case EstadoJogador::Emprestado:
            coerente = contrato && emprestimo
                && contrato->idClube() == emprestimo->idClubeOrigem()
                && jogador.idClubeAtual() == emprestimo->idClubeDestino();
            break;
        }
        if (!coerente)
            return QStringLiteral("O clube, o contrato e o empréstimo de %1 não coincidem.")
                .arg(jogador.nome());
    }
    return {};
}

QString Jogo::nomeJogador(int idJogador) const
{
    const Jogador* jogador = m_plantel.buscarJogador(idJogador);
    return jogador ? jogador->nome() : QString();
}
