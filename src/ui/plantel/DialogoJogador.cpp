#include "ui/plantel/DialogoJogador.h"

#include "ui/Componentes.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QSpinBox>

DialogoJogador::DialogoJogador(const QString& titulo, const Jogador& inicial, QWidget *parent)
    : QDialog(parent)
    , m_inicial(inicial)
{
    setWindowTitle(titulo);

    m_nome = new QLineEdit(inicial.nome(), this);

    m_idade = new QSpinBox(this);
    m_idade->setRange(Jogador::IDADE_MINIMA, Jogador::IDADE_MAXIMA);
    m_idade->setValue(inicial.idade());

    m_posicao = new QComboBox(this);
    for (Posicao posicao : todasAsPosicoes())
        m_posicao->addItem(paraTexto(posicao), static_cast<int>(posicao));
    m_posicao->setCurrentIndex(m_posicao->findData(static_cast<int>(inicial.posicao())));

    m_valor = new QSpinBox(this);
    m_valor->setRange(0, 1000000000);
    m_valor->setSingleStep(100000);
    m_valor->setGroupSeparatorShown(true);
    m_valor->setSuffix(" €");
    m_valor->setValue(static_cast<int>(inicial.valorMercado()));

    m_qualidade = new QSpinBox(this);
    m_qualidade->setRange(Jogador::AVALIACAO_MINIMA, Jogador::AVALIACAO_MAXIMA);
    m_qualidade->setValue(inicial.qualidade());

    m_potencial = new QSpinBox(this);
    m_potencial->setRange(Jogador::AVALIACAO_MINIMA, Jogador::AVALIACAO_MAXIMA);
    m_potencial->setValue(inicial.potencial());

    auto *layout = new QFormLayout(this);
    layout->addRow("Nome:", m_nome);
    layout->addRow("Idade:", m_idade);
    layout->addRow("Posição:", m_posicao);
    layout->addRow("Valor de mercado:", m_valor);
    layout->addRow("Qualidade atual:", m_qualidade);
    layout->addRow("Potencial:", m_potencial);
    layout->addRow(botoesFormulario(this, "Guardar"));
}

Jogador DialogoJogador::jogador() const
{
    Jogador ficha(m_inicial.id(), m_nome->text(), m_idade->value(),
                  static_cast<Posicao>(m_posicao->currentData().toInt()),
                  m_valor->value(), m_qualidade->value(), m_potencial->value());
    ficha.setClubeAtual(m_inicial.idClubeAtual(), m_inicial.estado());
    return ficha;
}

void DialogoJogador::accept()
{
    const QString erro = jogador().erroValidacao();
    if (!erro.isEmpty()) {
        QMessageBox::warning(this, "Dados inválidos", erro);
        return;
    }
    QDialog::accept();
}
