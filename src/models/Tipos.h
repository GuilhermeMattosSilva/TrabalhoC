#ifndef TIPOS_H
#define TIPOS_H

#include <QString>
#include <QVector>
#include <optional>

// Tipos partilhados pelos tres modulos.
// Alterar este ficheiro so por acordo do grupo.
//
// Os textos devolvidos por paraTexto() sao mostrados ao utilizador e tambem
// gravados no JSON: mudar um texto impede a leitura de jogos ja gravados.

// Valor de idClubeAtual de um jogador sem clube. Os IDs reais comecam em 1.
constexpr int SEM_CLUBE = 0;
// Clube administrado pelo utilizador.
constexpr int ID_NOSSO_CLUBE = 1;

enum class Posicao { GR, DD, DC, DE, MDC, MC, MCO, ED, EE, PL };

// "Emprestado" serve para os dois sentidos: comparando o clube atual do jogador
// com o nosso clube sabemos se foi cedido ou recebido.
enum class EstadoJogador { SemClube, NoClube, Emprestado };

enum class EstadoContrato { Ativo, Terminado };
enum class EstadoEmprestimo { Ativo, Terminado };
enum class EstadoObservacao { EmCurso, Concluida };
enum class Especialidade { GuardaRedes, Defesas, Medios, Avancados };

enum class TipoMovimento {
    CompraJogador,
    VendaJogador,
    TaxaEmprestimoPaga,
    TaxaEmprestimoRecebida,
    Salarios,
    Observacao
};

// Listas usadas para preencher formularios e para ler o JSON.
inline QVector<Posicao> todasAsPosicoes()
{
    return { Posicao::GR, Posicao::DD, Posicao::DC, Posicao::DE, Posicao::MDC,
             Posicao::MC, Posicao::MCO, Posicao::ED, Posicao::EE, Posicao::PL };
}
inline QVector<EstadoJogador> todosOsEstadosJogador()
{
    return { EstadoJogador::SemClube, EstadoJogador::NoClube, EstadoJogador::Emprestado };
}
inline QVector<EstadoContrato> todosOsEstadosContrato()
{
    return { EstadoContrato::Ativo, EstadoContrato::Terminado };
}
inline QVector<EstadoEmprestimo> todosOsEstadosEmprestimo()
{
    return { EstadoEmprestimo::Ativo, EstadoEmprestimo::Terminado };
}
inline QVector<EstadoObservacao> todosOsEstadosObservacao()
{
    return { EstadoObservacao::EmCurso, EstadoObservacao::Concluida };
}
inline QVector<Especialidade> todasAsEspecialidades()
{
    return { Especialidade::GuardaRedes, Especialidade::Defesas,
             Especialidade::Medios, Especialidade::Avancados };
}
inline QVector<TipoMovimento> todosOsTiposMovimento()
{
    return { TipoMovimento::CompraJogador, TipoMovimento::VendaJogador,
             TipoMovimento::TaxaEmprestimoPaga, TipoMovimento::TaxaEmprestimoRecebida,
             TipoMovimento::Salarios, TipoMovimento::Observacao };
}

inline QString paraTexto(Posicao posicao)
{
    switch (posicao) {
    case Posicao::GR:  return "GR";
    case Posicao::DD:  return "DD";
    case Posicao::DC:  return "DC";
    case Posicao::DE:  return "DE";
    case Posicao::MDC: return "MDC";
    case Posicao::MC:  return "MC";
    case Posicao::MCO: return "MCO";
    case Posicao::ED:  return "ED";
    case Posicao::EE:  return "EE";
    case Posicao::PL:  return "PL";
    }
    return {};
}

inline QString paraTexto(EstadoJogador estado)
{
    switch (estado) {
    case EstadoJogador::SemClube:   return "Sem clube";
    case EstadoJogador::NoClube:    return "No clube";
    case EstadoJogador::Emprestado: return "Emprestado";
    }
    return {};
}

inline QString paraTexto(EstadoContrato estado)
{
    return estado == EstadoContrato::Ativo ? "Ativo" : "Terminado";
}

inline QString paraTexto(EstadoEmprestimo estado)
{
    return estado == EstadoEmprestimo::Ativo ? "Ativo" : "Terminado";
}

inline QString paraTexto(EstadoObservacao estado)
{
    return estado == EstadoObservacao::EmCurso ? "Em curso" : "Concluída";
}

inline QString paraTexto(Especialidade especialidade)
{
    switch (especialidade) {
    case Especialidade::GuardaRedes: return "Guarda-redes";
    case Especialidade::Defesas:     return "Defesas";
    case Especialidade::Medios:      return "Médios";
    case Especialidade::Avancados:   return "Avançados";
    }
    return {};
}

inline QString paraTexto(TipoMovimento tipo)
{
    switch (tipo) {
    case TipoMovimento::CompraJogador:          return "Compra de jogador";
    case TipoMovimento::VendaJogador:           return "Venda de jogador";
    case TipoMovimento::TaxaEmprestimoPaga:     return "Taxa de empréstimo paga";
    case TipoMovimento::TaxaEmprestimoRecebida: return "Taxa de empréstimo recebida";
    case TipoMovimento::Salarios:               return "Salários";
    case TipoMovimento::Observacao:             return "Observação";
    }
    return {};
}

// Procura em "valores" o que tem este texto. Devolve std::nullopt se nenhum
// corresponder (por exemplo, num ficheiro JSON estragado).
template <typename Tipo>
std::optional<Tipo> valorDeTexto(const QString& texto, const QVector<Tipo>& valores)
{
    for (Tipo valor : valores) {
        if (paraTexto(valor) == texto)
            return valor;
    }
    return std::nullopt;
}

inline std::optional<Posicao> posicaoDeTexto(const QString& texto)
{
    return valorDeTexto(texto, todasAsPosicoes());
}

inline Especialidade especialidadeDaPosicao(Posicao posicao)
{
    switch (posicao) {
    case Posicao::GR:
        return Especialidade::GuardaRedes;
    case Posicao::DD:
    case Posicao::DC:
    case Posicao::DE:
        return Especialidade::Defesas;
    case Posicao::MDC:
    case Posicao::MC:
    case Posicao::MCO:
        return Especialidade::Medios;
    case Posicao::ED:
    case Posicao::EE:
    case Posicao::PL:
        break;
    }
    return Especialidade::Avancados;
}

#endif // TIPOS_H
