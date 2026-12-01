# Relatório — Parte B: Expressão Regular, Implementação, Limitações e Decisões

## 4. Expressão regular equivalente

Seja **L** = (A | B | … | Z) a classe das 26 letras maiúsculas e **D** = (0 | 1 | … | 9) a classe dos 10 dígitos. A linguagem aceita pelo autômato é descrita pela expressão regular

**ER = L L L ( - D D D D | D L D D )**

Expandida em duas alternativas, isto é, **ER = L L L - D D D D | L L L D L D D**, com o primeiro termo para o formato antigo (`ABC-1234`) e o segundo para o Mercosul (`ABC1D23`). Na notação prática das bibliotecas de expressões regulares, com âncoras porque a placa inteira precisa casar, fica:

```
^[A-Z]{3}(-[0-9]{4}|[0-9][A-Z][0-9]{2})$
```

O símbolo `|` é a união (que nas aulas aparece também como `+` ou `∪`). Não há estrela de Kleene: todas as repetições têm tamanho fixo. Por isso a linguagem é **finita**. A quantidade de placas aceitas é:

- antigo: 26³ · 10⁴ = 17.576 · 10.000 = 175.760.000;
- Mercosul: 26³ · 10 · 26 · 10² = 17.576 · 26.000 = 456.976.000;
- total: **632.736.000** placas. As duas alternativas não se sobrepõem, porque o 4º símbolo é hífen em uma e dígito na outra.

## 5. Relação entre a expressão regular e o autômato

Expressão regular e AFD descrevem a mesma linguagem (teorema de Kleene). A correspondência aqui é direta, e cada operador da expressão aparece como uma forma no diagrama:

| na expressão regular | no autômato |
|---|---|
| concatenação (`L L L`, `D D D D`, …) | cadeia de estados em sequência: cada símbolo lido avança um estado |
| classe `L` ou `D` | uma seta rotulada `A-Z` ou `0-9` (um símbolo da classe leva ao mesmo destino) |
| união ( - D D D D \| D L D D ) | **bifurcação em q3**: o 4º símbolo escolhe o ramo (hífen para A4, dígito para M4) |
| fim de cada alternativa | estado final do ramo: **A8** (antigo) e **M7** (Mercosul) |
| o que a expressão não permite | **qErro**, o poço: nenhuma continuação pode voltar a formar uma placa |

![Diagrama de transição do AFD. As transições que faltam em cada estado vão para qErro.](diagrama_compacto.png){width=100%}

Uma forma de enxergar o significado de cada estado é perguntar **o que ainda falta ler** para completar uma placa válida. Esse resto é uma expressão regular menor, e dois prefixos com o mesmo resto ficam no mesmo estado:

| estado | o que falta ler | | estado | o que falta ler |
|---|---|---|---|---|
| q0 | L L L ( - D D D D \| D L D D ) | | M4 | L D D |
| q1 | L L ( - D D D D \| D L D D ) | | M5 | D D |
| q2 | L ( - D D D D \| D L D D ) | | M6 | D |
| q3 | - D D D D \| D L D D | | **M7** (final) | ε (nada) |
| A4 | D D D D | | **A8** (final) | ε (nada) |
| A5, A6, A7 | D D D, D D, D | | qErro | ∅ (nenhuma continuação) |

Um estado é final exatamente quando o resto contém a palavra vazia ε (A8 e M7). O poço tem resto ∅, e é por isso que ele só pode voltar para si mesmo.

## 6. Implementação do ramo Mercosul e do poço

O código está em `src/main.cpp`. A função de transição δ é um `std::map` com chave (estado, símbolo), e os nomes dos estados são os mesmos do diagrama.

**Ramo Mercosul.** Depois das três letras, o autômato está em q3. Um dígito leva a M4, uma letra leva a M5, e os dois dígitos finais levam a M6 e depois a M7:

```cpp
for (char d = '0'; d <= '9'; d++) {
    delta[{"q3", d}] = "M4";   // 4º símbolo é dígito: formato Mercosul
    delta[{"M5", d}] = "M6";   // 1º dígito final
    delta[{"M6", d}] = "M7";   // 2º dígito final (estado final)
}
for (char l = 'A'; l <= 'Z'; l++) delta[{"M4", l}] = "M5";  // letra
```

**Poço.** O estado qErro volta para si mesmo com qualquer um dos 256 valores possíveis de `char`. Além disso, a função `proximo()` manda para qErro todo par (estado, símbolo) que não está no mapa, como `q0` com um dígito, `M7` com qualquer símbolo ou uma letra minúscula. Assim δ fica **total**, como na definição formal da Parte A:

```cpp
for (int c = 0; c < 256; c++)
    delta[{"qErro", static_cast<char>(c)}] = "qErro";
```

**Estados finais.** `finais = { "A8", "M7" }`. A palavra é lida inteira, sem parar no primeiro erro, porque o poço absorve o que sobra. No final, o estado em que o autômato parou diz o resultado: `A8` imprime "Placa aceita (formato antigo)", `M7` imprime "Placa aceita (formato Mercosul)" e qualquer outro estado imprime "Placa rejeitada".

## 7. Validação

- Os **32 casos** de `testes/casos.txt` (8 obrigatórios do tema e 24 dos autores) passam: 32/32 com `python3 testes/rodar_testes.py`.
- Para checar a equivalência com a expressão regular da seção 4, o executável foi comparado com `re.fullmatch` do Python em **2.621 palavras**: sorteios aleatórios e variações de placas válidas, com um símbolo trocado, removido ou acrescentado. Houve **0 divergências**.

## 8. Limitações e decisões

**Decisões de projeto**

1. **Placa de moto (opcional).** As motos usam as mesmas duas sequências de caracteres, `ABC-1234` e `ABC1D23`. A diferença é só o desenho físico da placa, em duas linhas. Como o autômato lê apenas a cadeia de caracteres, **não criamos um ramo separado para moto**, e as placas de moto são aceitas pelos mesmos dois ramos. Distinguir moto de carro exigiria uma informação a mais (o tipo do veículo), que não faz parte da palavra de entrada.
2. **Somente letras maiúsculas.** `abc1d23` é rejeitada, como pede o enunciado. Não normalizamos a entrada, e a conversão para maiúsculas, se desejada, fica a cargo de quem chama o validador.
3. **Hífen só no formato antigo.** Ele é obrigatório no antigo e proibido no Mercosul, o que rejeita `ABC-1D23` e `ABC1-234`.
4. **Estados finais separados (A8 e M7).** Isso permite informar o formato reconhecido sem uma segunda verificação.
5. **Poço explícito e leitura completa.** Preferimos δ total e leitura da palavra inteira a um `return` no primeiro erro. O código fica mais simples, o tempo é linear no tamanho da entrada e a saída sai sempre pelo mesmo ponto.
6. **Nomenclatura.** O ramo antigo usa A4 a A8, o Mercosul usa M4 a M7, o trilho comum usa q0 a q3 e o poço se chama qErro. O código, o diagrama e o relatório seguem esses mesmos nomes.

**Limitações**

- A validação é **apenas sintática**. O autômato não sabe se a placa foi emitida, a que estado ela pertence ou se existe de fato. `AAA-0000` e `ZZZ9Z99` são aceitas.
- Não tratamos categorias especiais nem restrições de letras ou faixas que algum órgão de trânsito possa aplicar.
- Cada execução valida **uma placa**, lida como uma linha inteira. Espaços no começo ou no fim **não** são removidos (` ABC-1234` é rejeitada), e só o `\r` do fim de linha do Windows é descartado. O programa não procura placas dentro de um texto maior.
- A entrada é lida byte a byte. Caracteres acentuados ocupam mais de um byte em UTF-8 e caem no poço, o que é correto porque também não pertencem a Σ.
- Como a linguagem é finita, o autômato é fixo e não tem laços. Se o requisito passasse a aceitar placas de tamanho variável, seriam necessários laços (estrela de Kleene) e a expressão regular da seção 4 teria de ser refeita.
