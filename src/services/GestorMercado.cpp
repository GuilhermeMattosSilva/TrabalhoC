#include "services/GestorMercado.h"

#include "services/GestorContratos.h"
#include "services/GestorFinancas.h"

namespace {
constexpr int ANOS_CONTRATO_VENDA = 3;

Resultado jogadorInexistente()
{
    return Resultado::erro(QStringLiteral("O jogador não existe."));
}

Resultado saldoInsuficiente()
{
    return Resultado::erro(QStringLiteral("Saldo insuficiente para esta operação."));
}
}

GestorMercado::GestorMercado(GestorPlantel& plantel, GestorContratos& contratos,
                             GestorFinancas& financas)
    : m_plantel(plantel)
    , m_contratos(contratos)
    , m_financas(financas)
{
}

QVector<Jogador> GestorMercado::pesquisarDisponiveis(const FiltroJogadores& filtro) const
{
    QVector<Jogador> disponiveis;
    for (const Jogador& jogador : m_plantel.pesquisar(filtro)) {
        if (jogador.idClubeAtual() != ID_NOSSO_CLUBE
            && jogador.estado() != EstadoJogador::Emprestado)
            disponiveis.append(jogador);
    }
    return disponiveis;
}

qint64 GestorMercado::preco(const Jogador& jogador)
{
    return jogador.estado() == EstadoJogador::SemClube ? 0 : jogador.valorMercado();
}

Resultado GestorMercado::comprar(int idJogador, QDate data, QDate fimContrato, qint64 salario)
{
    // 1. Validar tudo.
    const Jogador* jogador = m_plantel.buscarJogador(idJogador);
    if (!jogador)
        return jogadorInexistente();
    if (jogador->estado() == EstadoJogador::Emprestado)
        return Resultado::erro(QStringLiteral("Não é possível comprar um jogador emprestado."));
    if (jogador->idClubeAtual() == ID_NOSSO_CLUBE)
        return Resultado::erro(QStringLiteral("O jogador já pertence ao nosso clube."));
    const QString erro
        = Contrato(idJogador, ID_NOSSO_CLUBE, data, fimContrato, salario).erroValidacao();
    if (!erro.isEmpty())
        return Resultado::erro(erro);
    const qint64 valor = preco(*jogador);
    if (valor > 0 && !m_financas.podeDebitar(valor))
        return saldoInsuficiente();

    // 2. Executar.
    const int idOrigem = jogador->idClubeAtual();
    if (valor > 0)
        m_financas.registarMovimento(TipoMovimento::CompraJogador, valor, data,
                                     descricao(idJogador, idOrigem));
    if (idOrigem != SEM_CLUBE)
        m_contratos.terminarContrato(idJogador);
    m_plantel.mudarClube(idJogador, ID_NOSSO_CLUBE);
    m_contratos.criarContrato(idJogador, ID_NOSSO_CLUBE, data, fimContrato, salario);
    m_transferencias.append(Transferencia(idJogador, idOrigem, ID_NOSSO_CLUBE, data, valor));
    return Resultado::sucesso();
}

Resultado GestorMercado::vender(int idJogador, int idClubeDestino, QDate data)
{
    const Jogador* jogador = m_plantel.buscarJogador(idJogador);
    if (!jogador)
        return jogadorInexistente();
    if (jogador->estado() == EstadoJogador::Emprestado)
        return Resultado::erro(QStringLiteral("Não é possível vender um jogador emprestado."));
    const Contrato* contrato = m_contratos.contratoAtivo(idJogador);
    if (jogador->idClubeAtual() != ID_NOSSO_CLUBE || !contrato)
        return Resultado::erro(QStringLiteral("O jogador não pertence ao nosso clube."));
    if (idClubeDestino == ID_NOSSO_CLUBE || !m_plantel.buscarClube(idClubeDestino))
        return Resultado::erro(QStringLiteral("O clube comprador não é válido."));
    if (!data.isValid())
        return Resultado::erro(QStringLiteral("A data da venda não é válida."));

    // O novo clube mantem o salario que o jogador ja tinha.
    const qint64 salario = contrato->salarioMensal();
    const qint64 valor = preco(*jogador);
    if (valor > 0)
        m_financas.registarMovimento(TipoMovimento::VendaJogador, valor, data,
                                     descricao(idJogador, idClubeDestino));
    m_contratos.terminarContrato(idJogador);
    m_plantel.mudarClube(idJogador, idClubeDestino);
    m_contratos.criarContrato(idJogador, idClubeDestino, data,
                              data.addYears(ANOS_CONTRATO_VENDA), salario);
    m_transferencias.append(Transferencia(idJogador, ID_NOSSO_CLUBE, idClubeDestino, data, valor));
    return Resultado::sucesso();
}

Resultado GestorMercado::emprestar(int idJogador, int idClubeDestino, QDate inicio, QDate fim,
                                   qint64 taxa, int percentagemDestino)
{
    const Emprestimo emprestimo(idJogador, ID_NOSSO_CLUBE, idClubeDestino, inicio, fim,
                                taxa, percentagemDestino);
    const Resultado validacao = validarEmprestimo(emprestimo);
    if (!validacao.ok())
        return validacao;

    if (taxa > 0)
        m_financas.registarMovimento(TipoMovimento::TaxaEmprestimoRecebida, taxa, inicio,
                                     descricao(idJogador, idClubeDestino));
    aplicarEmprestimo(emprestimo);
    return Resultado::sucesso();
}

Resultado GestorMercado::receber(int idJogador, QDate inicio, QDate fim,
                                 qint64 taxa, int percentagemDestino)
{
    const Contrato* contrato = m_contratos.contratoAtivo(idJogador);
    if (!contrato)
        return Resultado::erro(QStringLiteral("Só é possível receber jogadores com contrato."));

    const int idOrigem = contrato->idClube();
    const Emprestimo emprestimo(idJogador, idOrigem, ID_NOSSO_CLUBE, inicio, fim,
                                taxa, percentagemDestino);
    const Resultado validacao = validarEmprestimo(emprestimo);
    if (!validacao.ok())
        return validacao;
    if (taxa > 0 && !m_financas.podeDebitar(taxa))
        return saldoInsuficiente();

    if (taxa > 0)
        m_financas.registarMovimento(TipoMovimento::TaxaEmprestimoPaga, taxa, inicio,
                                     descricao(idJogador, idOrigem));
    aplicarEmprestimo(emprestimo);
    return Resultado::sucesso();
}

QVector<int> GestorMercado::finalizarEmprestimos(QDate data)
{
    QVector<int> devolvidos;
    for (Emprestimo& emprestimo : m_emprestimos) {
        if (emprestimo.ativo() && emprestimo.fim() <= data) {
            emprestimo.terminar();
            m_plantel.mudarClube(emprestimo.idJogador(), emprestimo.idClubeOrigem());
            devolvidos.append(emprestimo.idJogador());
        }
    }
    return devolvidos;
}

const Emprestimo* GestorMercado::emprestimoAtivo(int idJogador) const
{
    for (const Emprestimo& emprestimo : m_emprestimos) {
        if (emprestimo.ativo() && emprestimo.idJogador() == idJogador)
            return &emprestimo;
    }
    return nullptr;
}

Resultado GestorMercado::restaurarEmprestimo(const Emprestimo& emprestimo)
{
    const QString erro = emprestimo.erroValidacao();
    if (!erro.isEmpty())
        return Resultado::erro(erro);
    if (!m_plantel.buscarJogador(emprestimo.idJogador())
        || !m_plantel.buscarClube(emprestimo.idClubeOrigem())
        || !m_plantel.buscarClube(emprestimo.idClubeDestino()))
        return Resultado::erro(QStringLiteral("Um empréstimo refere um jogador ou clube inexistente."));
    if (emprestimo.ativo() && emprestimoAtivo(emprestimo.idJogador()))
        return Resultado::erro(QStringLiteral("Um jogador tem dois empréstimos ativos."));
    m_emprestimos.append(emprestimo);
    return Resultado::sucesso();
}

Resultado GestorMercado::restaurarTransferencia(const Transferencia& transferencia)
{
    const int origem = transferencia.idClubeOrigem();
    if (!m_plantel.buscarJogador(transferencia.idJogador())
        || (origem != SEM_CLUBE && !m_plantel.buscarClube(origem))
        || !m_plantel.buscarClube(transferencia.idClubeDestino())
        || !transferencia.data().isValid() || transferencia.valor() < 0)
        return Resultado::erro(QStringLiteral("Uma transferência tem dados inválidos."));
    m_transferencias.append(transferencia);
    return Resultado::sucesso();
}

Resultado GestorMercado::validarEmprestimo(const Emprestimo& emprestimo) const
{
    const QString erro = emprestimo.erroValidacao();
    if (!erro.isEmpty())
        return Resultado::erro(erro);
    const Jogador* jogador = m_plantel.buscarJogador(emprestimo.idJogador());
    if (!jogador)
        return jogadorInexistente();
    if (jogador->estado() == EstadoJogador::Emprestado)
        return Resultado::erro(QStringLiteral("O jogador já está emprestado."));
    if (!m_plantel.buscarClube(emprestimo.idClubeDestino()))
        return Resultado::erro(QStringLiteral("O clube de destino não existe."));
    const Contrato* contrato = m_contratos.contratoAtivo(emprestimo.idJogador());
    if (!contrato || contrato->idClube() != emprestimo.idClubeOrigem())
        return Resultado::erro(QStringLiteral("O jogador não pertence ao clube de origem."));
    if (emprestimo.fim() > contrato->fim())
        return Resultado::erro(QStringLiteral("O empréstimo não pode passar do fim do contrato (%1).")
                                   .arg(contrato->fim().toString("dd/MM/yyyy")));
    return Resultado::sucesso();
}

void GestorMercado::aplicarEmprestimo(const Emprestimo& emprestimo)
{
    m_plantel.mudarClube(emprestimo.idJogador(), emprestimo.idClubeDestino());
    m_plantel.atualizarEstado(emprestimo.idJogador(), EstadoJogador::Emprestado);
    m_emprestimos.append(emprestimo);
}

// Texto do historico financeiro, por exemplo "Joao Silva (Uniao da Serra)".
QString GestorMercado::descricao(int idJogador, int idOutroClube) const
{
    const Clube* clube = m_plantel.buscarClube(idOutroClube);
    return QStringLiteral("%1 (%2)").arg(m_plantel.buscarJogador(idJogador)->nome(),
                                         clube ? clube->nome() : QString());
}
