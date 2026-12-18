#include "services/DadosIniciais.h"

Resultado preencherDadosIniciais(Jogo& jogo)
{
    const QVector<Clube> clubes = {
        Clube(ID_NOSSO_CLUBE, "Atlético do Vale"),
        Clube(2, "União da Serra"),
        Clube(3, "Desportivo da Ria"),
    };
    for (const Clube& clube : clubes) {
        const Resultado resultado = jogo.plantel().adicionarClube(clube);
        if (!resultado.ok())
            return resultado;
    }

    struct Linha {
        int idClube;
        Jogador jogador; // ID, nome, idade, posicao, valor de mercado, qualidade, potencial
        qint64 salario;
        int anoFim; // o contrato termina a 30 de junho deste ano
    };
    const QVector<Linha> linhas = {
        { 1, Jogador(1, "Rui Tavares", 29, Posicao::GR, 2500000, 74, 76), 18000, 2028 },
        { 1, Jogador(2, "Diogo Pinhal", 24, Posicao::DD, 1800000, 70, 77), 12000, 2029 },
        { 1, Jogador(3, "Marco Leitão", 31, Posicao::DC, 1500000, 75, 75), 20000, 2027 },
        { 1, Jogador(4, "André Sobral", 22, Posicao::DC, 3200000, 71, 83), 14000, 2030 },
        { 1, Jogador(5, "Nuno Farias", 27, Posicao::DE, 2000000, 72, 74), 15000, 2028 },
        { 1, Jogador(6, "Tiago Morgado", 26, Posicao::MDC, 3500000, 75, 79), 21000, 2029 },
        { 1, Jogador(7, "Hugo Valadas", 20, Posicao::MC, 2800000, 67, 85), 8000, 2030 },
        { 1, Jogador(8, "Pedro Quintela", 28, Posicao::MCO, 4200000, 78, 79), 28000, 2028 },
        { 1, Jogador(9, "Ivo Bragança", 23, Posicao::ED, 3000000, 73, 80), 17000, 2029 },
        { 1, Jogador(10, "Luís Carmona", 25, Posicao::EE, 2900000, 74, 78), 18000, 2028 },
        { 1, Jogador(11, "Fábio Serrano", 30, Posicao::PL, 3800000, 79, 79), 30000, 2027 },
        { 2, Jogador(12, "Gil Amoreira", 21, Posicao::PL, 5000000, 72, 88), 20000, 2029 },
        { 2, Jogador(13, "Vasco Teles", 27, Posicao::GR, 2200000, 73, 76), 15000, 2028 },
        { 2, Jogador(14, "Simão Roque", 19, Posicao::ED, 1700000, 64, 84), 6000, 2030 },
        { 3, Jogador(15, "Artur Medeiros", 33, Posicao::DC, 600000, 72, 72), 13000, 2027 },
        { 3, Jogador(16, "Dinis Cordeiro", 24, Posicao::MC, 4600000, 76, 82), 25000, 2029 },
        { 3, Jogador(17, "Bruno Salgado", 22, Posicao::DE, 1400000, 68, 78), 9000, 2028 },
    };
    for (const Linha& linha : linhas) {
        const Resultado resultado = jogo.inscreverJogador(
            linha.jogador, linha.idClube, jogo.dataAtual(), QDate(linha.anoFim, 6, 30),
            linha.salario);
        if (!resultado.ok())
            return resultado;
    }

    // ID, nome, especialidade, custo por observacao, semanas, capacidade, contratado
    const QVector<Olheiro> olheiros = {
        Olheiro(1, "Amílcar Reis", Especialidade::Avancados, 10000, 2, 75, true),
        Olheiro(2, "Teresa Fonte", Especialidade::Medios, 18000, 1, 85),
        Olheiro(3, "Óscar Bento", Especialidade::Defesas, 6000, 3, 60),
        Olheiro(4, "Lídia Neves", Especialidade::GuardaRedes, 25000, 2, 95),
    };
    for (const Olheiro& olheiro : olheiros) {
        const Resultado resultado = jogo.olheiros().adicionarOlheiro(olheiro);
        if (!resultado.ok())
            return resultado;
    }
    return Resultado::sucesso();
}
