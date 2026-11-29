# Relatório — Parte A: Problema, Modelagem e Definição Formal

**Tema 1 · Placas de veículos · AFD**

## 1. O problema

Um sistema de estacionamento precisa validar as placas digitadas pelo operador. São aceitos dois padrões brasileiros:

- **Formato antigo**: três letras, um hífen e quatro dígitos. Exemplo: `ABC-1234`.
- **Formato Mercosul**: três letras, um dígito, uma letra e dois dígitos, sem hífen. Exemplo: `ABC1D23`.

Qualquer outra sequência é rejeitada, incluindo placas com letras minúsculas (`abc1d23`), placas com hífen no padrão Mercosul (`ABC-1D23`), placas com símbolos a mais ou a menos (`ABC1D234`, `AB-1234`) e a mistura dos dois formatos (`ABC1234`).

### 1.1 Alfabeto

Σ = { A, B, C, …, Z } ∪ { 0, 1, 2, …, 9 } ∪ { - }

São 26 letras maiúsculas, 10 dígitos e o hífen, ou seja |Σ| = 37 símbolos. Para simplificar a escrita, usamos três classes de símbolos:

| classe | símbolos | quantidade |
|---|---|---|
| **L** (letra) | A–Z | 26 |
| **D** (dígito) | 0–9 | 10 |
| **-** (hífen) | - | 1 |

Letras minúsculas, espaços e qualquer outro caractere **não pertencem a Σ**. Se aparecerem na entrada, o autômato vai para o estado de erro (poço).

### 1.2 A regra da linguagem

A linguagem reconhecida é

**L = L_antigo ∪ L_Mercosul**, onde

- **L_antigo** = { w ∈ Σ* | w = l₁ l₂ l₃ - d₁ d₂ d₃ d₄, com cada lᵢ ∈ L e cada dᵢ ∈ D }, ou seja, palavras de exatamente 8 símbolos;
- **L_Mercosul** = { w ∈ Σ* | w = l₁ l₂ l₃ d₁ l₄ d₂ d₃, com cada lᵢ ∈ L e cada dᵢ ∈ D }, ou seja, palavras de exatamente 7 símbolos.

Em palavras: toda placa começa com **três letras maiúsculas**. Depois delas, o quarto símbolo decide o formato. Se for um **hífen**, a placa só é válida se vierem **exatamente quatro dígitos** em seguida (formato antigo). Se for um **dígito**, a placa só é válida se vierem **uma letra e dois dígitos**, nessa ordem e nada mais (formato Mercosul).

Como as duas linguagens são finitas, L também é finita e, portanto, regular. Por isso ela pode ser reconhecida por um AFD.

## 2. Modelagem: o que cada estado significa

A ideia central é que **cada estado guarda quantos símbolos da placa já foram lidos e em qual formato estamos**. Como os dois formatos têm o mesmo começo (3 letras), os estados iniciais são compartilhados. O autômato só se divide em dois ramos no quarto símbolo.

Os estados do ramo antigo têm o prefixo **A** e o número no nome indica quantos símbolos já foram lidos (por exemplo, A6 significa "formato antigo, já li 6 símbolos"). Os estados do ramo Mercosul seguem os nomes usados no código: q4, q5_mercosul, q6_mercosul e q7_m.

| estado | significado | tipo |
|---|---|---|
| **q0** | Ainda não li nada. Espero a 1ª letra. | inicial |
| **q1** | Já li 1 letra. Espero a 2ª letra. | |
| **q2** | Já li 2 letras. Espero a 3ª letra. | |
| **q3** | Já li as 3 letras. Aqui o autômato **decide o formato**: hífen vai para o antigo, dígito vai para o Mercosul. | |
| **A4** | Formato antigo: li as 3 letras e o hífen. Espero o 1º dígito. | |
| **A5** | Formato antigo: li o hífen e 1 dígito. | |
| **A6** | Formato antigo: li o hífen e 2 dígitos. | |
| **A7** | Formato antigo: li o hífen e 3 dígitos. | |
| **A8** | Formato antigo: li o hífen e os 4 dígitos. **A placa antiga está completa.** Qualquer símbolo a mais a invalida. | **final** |
| **q4** | Formato Mercosul: li as 3 letras e 1 dígito. Espero a letra. | |
| **q5_mercosul** | Formato Mercosul: li 3 letras, 1 dígito e 1 letra. Espero o 1º dos 2 dígitos finais. | |
| **q6_mercosul** | Formato Mercosul: li o 1º dos 2 dígitos finais. | |
| **q7_m** | Formato Mercosul: li os 2 dígitos finais. **A placa Mercosul está completa.** Qualquer símbolo a mais a invalida. | **final** |
| **ERRO** | Poço. A palavra **já não tem como ser uma placa válida**, porque apareceu um símbolo fora de Σ, um símbolo no lugar errado ou um símbolo depois do fim da placa. Nunca sai daqui. | poço |

**Por que A8 e q7_m são estados separados?** Cada estado final informa o formato reconhecido. Terminar em A8 significa "placa válida no formato antigo" e terminar em q7_m significa "placa válida no formato Mercosul". É assim que o programa consegue dizer *em qual formato* a placa está, como pede o enunciado, sem precisar fazer outra verificação.

**Por que não existe transição de A8 nem de q7_m?** A placa tem tamanho fixo. Depois de completa, qualquer símbolo extra (como em `ABC1D234`) é um erro e leva ao poço.

## 3. Definição formal

O AFD é a 5-tupla **M = (Q, Σ, δ, q₀, F)**, onde:

- **Q** = { q0, q1, q2, q3, A4, A5, A6, A7, A8, q4, q5_mercosul, q6_mercosul, q7_m, ERRO }, com |Q| = 14
- **Σ** = { A, …, Z } ∪ { 0, …, 9 } ∪ { - }, com |Σ| = 37
- **q₀** = q0
- **F** = { A8, q7_m }
- **δ : Q × Σ → Q**, dada pela tabela abaixo.

### 3.1 Tabela de transição completa

Na tabela, **L** representa qualquer letra de A a Z e **D** representa qualquer dígito de 0 a 9. Todos os símbolos da mesma classe têm a mesma transição. Por isso, as 3 colunas abaixo equivalem às 37 colunas da tabela escrita símbolo por símbolo.

| δ | **L** (A–Z) | **D** (0–9) | **-** |
|---|---|---|---|
| → **q0** | q1 | ERRO | ERRO |
| **q1** | q2 | ERRO | ERRO |
| **q2** | q3 | ERRO | ERRO |
| **q3** | ERRO | q4 | A4 |
| **A4** | ERRO | A5 | ERRO |
| **A5** | ERRO | A6 | ERRO |
| **A6** | ERRO | A7 | ERRO |
| **A7** | ERRO | A8 | ERRO |
| \* **A8** | ERRO | ERRO | ERRO |
| **q4** | q5_mercosul | ERRO | ERRO |
| **q5_mercosul** | ERRO | q6_mercosul | ERRO |
| **q6_mercosul** | ERRO | q7_m | ERRO |
| \* **q7_m** | ERRO | ERRO | ERRO |
| **ERRO** | ERRO | ERRO | ERRO |

Legenda: **→** marca o estado inicial e **\*** marca os estados finais.

Observações:

- δ é **total**: todo par (estado, símbolo) tem exatamente um destino. Os pares que não fazem parte de uma placa válida vão para ERRO. Isso torna o autômato **determinístico** e completo.
- Símbolos **fora de Σ** (minúsculas, espaço, `.`, etc.) não aparecem na tabela porque não pertencem ao alfabeto. Na implementação, qualquer símbolo desse tipo também leva ao ERRO.
- A **palavra vazia** ε termina em q0, que não é final. Portanto ela é rejeitada.

### 3.2 Exemplos de caminho

| palavra | caminho | resultado |
|---|---|---|
| `ABC-1234` | q0 → q1 → q2 → q3 → A4 → A5 → A6 → A7 → A8 | aceita (antigo) |
| `XYZ-0000` | q0 → q1 → q2 → q3 → A4 → A5 → A6 → A7 → A8 | aceita (antigo) |
| `ABC1D23` | q0 → q1 → q2 → q3 → q4 → q5_mercosul → q6_mercosul → q7_m | aceita (Mercosul) |
| `AB-1234` | q0 → q1 → q2 → ERRO → ERRO → … | rejeita |
| `ABC-1D23` | q0 → q1 → q2 → q3 → A4 → A5 → ERRO → … | rejeita |
| `ABC1234` | q0 → q1 → q2 → q3 → q4 → ERRO → … | rejeita |
| `ABC1D234` | q0 → … → q7_m → ERRO | rejeita |
| `abc1d23` | q0 → ERRO → … | rejeita (fora de Σ) |
