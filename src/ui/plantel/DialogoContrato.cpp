#include "ui/plantel/DialogoContrato.h"

#include "ui/Componentes.h"

#include <QDateEdit>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QSpinBox>

DialogoContrato::DialogoContrato(const QString& titulo, const QString& resumo, QDate fimMinimo,
                                 QDate fimInicial, qint64 salarioInicial, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(titulo);

    auto *texto = new QLabel(resumo, this);
    texto->setTextFormat(Qt::PlainText);

    // Os limites dos campos impedem datas e salarios invalidos.
    m_fim = new QDateEdit(fimInicial, this);
    m_fim->setMinimumDate(fimMinimo);
    m_fim->setDisplayFormat("dd/MM/yyyy");
    m_fim->setCalendarPopup(true);

    m_salario = new QSpinBox(this);
    m_salario->setRange(1, 10000000);
    m_salario->setSingleStep(1000);
    m_salario->setGroupSeparatorShown(true);
    m_salario->setSuffix(" €");
    m_salario->setValue(static_cast<int>(salarioInicial));

    auto *layout = new QFormLayout(this);
    layout->addRow(texto);
    layout->addRow("Fim do contrato:", m_fim);
    layout->addRow("Salário mensal:", m_salario);
    layout->addRow(botoesFormulario(this, "Confirmar"));
}

QDate DialogoContrato::fim() const
{
    return m_fim->date();
}

qint64 DialogoContrato::salario() const
{
    return m_salario->value();
}
