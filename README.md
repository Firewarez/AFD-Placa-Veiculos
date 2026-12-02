# 🚗 AFD — Validador de Placas de Veículos

Autômato Finito Determinístico (AFD) desenvolvido em C++ para validar placas de veículos nos formatos brasileiro antigo e Mercosul.

Projeto desenvolvido na disciplina **Linguagens Formais e Autômatos**.

## Funcionalidades

- Validação de placas dos formatos antigo e Mercosul.
- Processamento dos caracteres por meio de uma função de transição.
- Reconhecimento de estados finais e tratamento de entradas inválidas.
- Identificação do formato da placa.
- Exibição do caminho percorrido pelo autômato.

## Formatos reconhecidos

| Formato | Padrão | Exemplo |
|---|---|---|
| Antigo | 3 letras, hífen e 4 números | `ABC-1234` |
| Mercosul | 3 letras, 1 número, 1 letra e 2 números | `ABC1D23` |

## Estrutura do autômato

O processamento começa no estado `q0` e percorre as transições conforme os caracteres recebidos.

**Formato antigo:**

```text
q0 → q1 → q2 → q3 → q4_ant
   → q5_ant → q6_ant → q7_ant → q8_ant
```

**Formato Mercosul:**

```text
q0 → q1 → q2 → q3 → q4
   → q5_mercosul → q6_mercosul → q7_m
```

**Estados finais:**
- `q8_ant`: placa antiga aceita.
- `q7_m`: placa Mercosul aceita.

**Estado de erro:** `qErro`.

## Tecnologias utilizadas

| Tecnologia | Utilização |
|---|---|
| C++ | Implementação do autômato |
| Python | Testes automatizados |
| CMake | Configuração da compilação |
| GCC / G++ | Compilador C++ |
| C++17 | Padrão da linguagem |

## Estrutura do projeto

```text
AFD-Placa-Veiculos/
│
├── docs/
│   ├── diagrama.dot
│   ├── diagrama.png
│   └── relatorio_parteA.md
│
├── src/
│   └── main.cpp
│
├── testes/
│   ├── casos.txt
│   └── rodar_testes.py
│
├── .gitignore
├── CMakeLists.txt
└── README.md
```

## Como executar

### Pré-requisitos

- GCC/G++ com suporte a C++17.
- Python instalado para executar os testes.

### 1. Clonar o repositório

```bash
git clone https://github.com/Firewarez/AFD-Placa-Veiculos.git
cd AFD-Placa-Veiculos
```

### 2. Compilar

```bash
g++ -std=c++17 -o src/placas.exe src/main.cpp
```

### 3. Executar

No Windows PowerShell:

```powershell
.\src\placas.exe
```

Digite a placa que deseja validar e pressione Enter.

### 4. Executar os testes

```powershell
python .\testes\rodar_testes.py .\src\placas.exe .\testes\casos.txt
```

## Testes

Foram realizados testes automatizados para verificar placas válidas e inválidas nos dois formatos.

| Resultado | Quantidade |
|---|---:|
| Testes executados | 32 |
| Aprovados | 32 |
| Reprovados | 0 |
| Aprovação | 100% |

*Resultado da execução realizada durante o desenvolvimento.*

## 👥 Equipe

| Integrante | RGM |
|---|---|
| Guilherme Di Lorenzo Pereira | 37593277 |
| Arthur Barcelos de Lucena | 38346362 |
| Zeus Fontes Barbosa | 37300873 |
| Gabriel Pereira Ho | 37534491 |
| Brenno Lucas Sabino da Silva | 37663682 |
| André Renato Lauria Martins | 38235765 |