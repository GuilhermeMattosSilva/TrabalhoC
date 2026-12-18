#include "ui/mercado/DialogoEmprestimo.h"

#include "models/Emprestimo.h"
#include "ui/Componentes.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QSpinBox>

DialogoEmprestimo::DialogoEmprestimo(const QString& resumo, const QVector<Clube>& destinos,
                                     QDate inicio, QDate fimContrato, qint64 salario,
                                     QWidget *parent)
    : QDialog(parent)
    , m_salarioMensal(salario)
{
    setWindowTitle("Empréstimo");

    auto *texto = new QLabel(resumo, this);
    texto->setTextFormat(Qt::PlainText);

    m_destino = new QComboBox(this);
    for (const Clube& clube : destinos)
        m_destino->addItem(clube.nome(), clube.id());

    m_fim = new QDateEdit(qMin(inicio.addMonths(6), fimContrato), this);
    m_fim->setDateRange(inicio.addDays(1), fimContrato);
    m_fim->setDisplayFormat("dd/MM/yyyy");
    m_fim->setCalendarPopup(true);

    m_taxa = new QSpinBox(this);
    m_taxa->setRange(0, 1000000000);
    m_taxa->setSingleStep(10000);
    m_taxa->setGroupSeparatorShown(true);
    m_taxa->setSuffix(" €");

    m_percentagem = new QSpinBox(this);
    m_percentagem->setRange(0, 100);
    m_percentagem->setSuffix(" %");
    m_percentagem->setValue(50);
    m_divisao = new QLabel(this);

    auto *layout = new QFormLayout(this);
    layout->addRow(texto);
    layout->addRow("Clube de destino:", m_destino);
    layout->addRow("Início:", new QLabel(textoData(inicio), this));
    layout->addRow("Fim:", m_fim);
    layout->addRow("Taxa (paga uma vez):", m_taxa);
    layout->addRow("Salário pago pelo destino:", m_percentagem);
    layout->addRow(m_divisao);
    layout->addRow(botoesFormulario(this, "Confirmar"));

    connect(m_percentagem, &QSpinBox::valueChanged, this, &DialogoEmprestimo::atualizarDivisao);
    atualizarDivisao();
}

int DialogoEmprestimo::idClubeDestino() const { return m_destino->currentData().toInt(); }
QDate DialogoEmprestimo::fim() const { return m_fim->date(); }
qint64 DialogoEmprestimo::taxa() const { return m_taxa->value(); }
int DialogoEmprestimo::percentagemDestino() const { return m_percentagem->value(); }

void DialogoEmprestimo::atualizarDivisao()
{
    // Usa o calculo do proprio modelo, para mostrar os valores que vao ser cobrados.
    const Emprestimo emprestimo(0, 0, 0, QDate(), QDate(), 0, percentagemDestino());
    m_divisao->setText(QString("Destino: %1/mês. Origem: %2/mês.")
                           .arg(textoEuros(emprestimo.parteDestino(m_salarioMensal)),
                                textoEuros(emprestimo.parteOrigem(m_salarioMensal))));
}
