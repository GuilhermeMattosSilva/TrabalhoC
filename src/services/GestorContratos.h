#ifndef GESTORCONTRATOS_H
#define GESTORCONTRATOS_H

#include "models/Contrato.h"
#include "services/Resultado.h"

#include <QVector>

class GestorPlantel;

// Dono de todos os contratos. Cada jogador tem no maximo um contrato ativo.
class GestorContratos
{
public:
    explicit GestorContratos(const GestorPlantel& plantel);

    Resultado criarContrato(int idJogador, int idClube, QDate inicio, QDate fim, qint64 salario);
    Resultado adicionarContrato(const Contrato& contrato);

    // Prolonga o contrato e altera o salario. Com a mesma data de fim,
    // altera apenas o salario.
    Resultado renovarContrato(int idJogador, QDate novoFim, qint64 novoSalario);
    Resultado terminarContrato(int idJogador);

    // Termina os contratos cujo ultimo dia ja passou e devolve os IDs dos jogadores.
    QVector<int> terminarVencidos(QDate data);

    // O ponteiro deixa de ser valido quando se adicionam contratos: nao guardar.
    const Contrato* contratoAtivo(int idJogador) const;
    const QVector<Contrato>& contratos() const { return m_contratos; }

    static bool venceEmBreve(const Contrato& contrato, QDate data);

private:
    Contrato* encontrarAtivo(int idJogador);

    const GestorPlantel& m_plantel;
    QVector<Contrato> m_contratos;
};

#endif // GESTORCONTRATOS_H
