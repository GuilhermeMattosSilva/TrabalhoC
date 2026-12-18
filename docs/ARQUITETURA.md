# Arquitetura e decisões

Decisões aceites em 18/12/2026. Alterar apenas por acordo do grupo.

## Camadas

| Pasta | Conteúdo | Depende de |
|---|---|---|
| `src/models/` | Dados e validação de cada objeto | Qt Core |
| `src/services/` | Regras: um gestor por área e a classe `Jogo` | `models` |
| `src/data/` | Gravação e leitura em JSON | `services`, `models` |
| `src/ui/` | Janelas, páginas e formulários, sem regras | todas |
| `tests/` | Um programa de testes por módulo | tudo menos `ui` |

## Donos

| Pessoa | Modelos | Gestores | Interface | Gravação |
|---|---|---|---|---|
| 1 | `Jogador`, `Clube`, `Contrato` | `GestorPlantel`, `GestorContratos` | `ui/plantel/` | `ConversorPlantel` |
| 2 | `Transferencia`, `Emprestimo` | `GestorMercado` | `ui/mercado/` | `ConversorMercado` |
| 3 | `Financas`, `MovimentoFinanceiro`, `Olheiro`, `RelatorioOlheiro` | `GestorFinancas`, `GestorOlheiros` | `ui/financas/` | `ConversorFinancas`, `GestorDados` |

**Comum:** `Tipos.h`, `Resultado.h`, `Jogo`, `DadosIniciais`, `Pagina`, `Componentes`, `MainWindow`, `main.cpp`, `CMakeLists.txt`.

## Relações

```text
Jogo
 ├── GestorPlantel ──── Jogador, Clube
 ├── GestorContratos ── Contrato                     usa: GestorPlantel (leitura)
 ├── GestorFinancas ─── Financas ── MovimentoFinanceiro
 ├── GestorMercado ──── Transferencia, Emprestimo    usa: Plantel, Contratos, Finanças
 └── GestorOlheiros ─── Olheiro, RelatorioOlheiro    usa: Plantel (leitura), Finanças
```

- **Composição:** `Jogo` contém os gestores; `Financas` contém os movimentos.
- **Associação por ID:** contratos, empréstimos, transferências e relatórios guardam `idJogador`. Cada jogador existe uma única vez, em `GestorPlantel`.
- **Herança e polimorfismo:** as páginas herdam de `Pagina` e redefinem `atualizar()`. A `MainWindow` atualiza todas sem saber qual é qual.

## O que acontece numa operação

1. A página recolhe os dados e chama um gestor.
2. O gestor valida tudo antes de alterar alguma coisa e devolve um `Resultado`.
3. Se falhou, a página mostra a mensagem.
4. Se correu bem, a página emite `dadosAlterados()`, e a `MainWindow` atualiza as páginas e grava o jogo.

## Decisões

1. **Tempo:** o jogo começa a 01/07/2026 e avança de semana a semana.
2. **Salário:** guardado só no `Contrato`.
3. **JSON:** um único ficheiro, gravado após cada operação. O saldo não é gravado: é recalculado a partir dos movimentos.
4. **Olheiros:** a duração define quando sai o relatório; a capacidade define a margem de erro, que passa a metade dentro da especialidade. No mercado, qualidade e potencial ficam ocultos até haver relatório.
5. **Compra e venda:** terminam o contrato antigo e criam um novo. Preço igual ao valor de mercado, ou zero se o jogador não tiver clube. Só o nosso clube tem finanças.
6. **Salários:** cobrados uma vez por mês, na primeira semana do mês seguinte. Podem deixar o saldo negativo; compras, taxas e observações não.
7. **Remoção ou fim de contrato:** o jogador fica sem clube, mas não é apagado. Um jogador emprestado não pode ser removido, vendido nem comprado. Um empréstimo não passa do fim do contrato.
8. **Dinheiro:** euros inteiros (`qint64`).

Detalhes fixados durante a implementação, que o grupo pode mudar:

- Contratar um olheiro é gratuito; paga-se cada observação.
- Um empréstimo começa sempre na data atual do jogo.
- Um jogador vendido mantém o salário e assina por 3 anos com o novo clube.
- Os contratos dos outros clubes também terminam, e esses jogadores ficam livres.
- O salário é cobrado por mês completo, mesmo que o jogador tenha chegado a meio.

## Ordem de cada semana

`Jogo::avancarSemana()` segue esta ordem:

1. Avança a data sete dias.
2. Paga os salários, se o mês mudou.
3. Termina empréstimos e devolve os jogadores.
4. Termina contratos vencidos.
5. Conclui observações de olheiros.

## Regras de trabalho

- O saldo só muda através de `GestorFinancas`.
- Os textos de `paraTexto()` são gravados no JSON: mudá-los impede a leitura de jogos antigos.
- Uma branch por funcionalidade; a `main` compila sempre.
