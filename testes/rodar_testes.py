#!/usr/bin/env python3
"""Roda o automato em cada palavra de casos.txt e compara com o esperado.

Antes de rodar, compile o codigo (a partir da raiz do projeto):
    g++ -o src/placas src/main.cpp

Uso:  python3 testes/rodar_testes.py [executavel] [arquivo_de_casos]
Padrao: executavel = src/placas (gerado a partir de src/main.cpp)
        casos      = testes/casos.txt (na mesma pasta do script)
"""
import os
import subprocess
import sys

AQUI = os.path.dirname(os.path.abspath(__file__))
EXEC = sys.argv[1] if len(sys.argv) > 1 else os.path.join(AQUI, "..", "src", "placas")
CASOS = sys.argv[2] if len(sys.argv) > 2 else os.path.join(AQUI, "casos.txt")

if not os.path.exists(EXEC) and os.path.exists(EXEC + ".exe"):
    EXEC += ".exe"
if not os.path.exists(EXEC):
    sys.exit(f"Executavel nao encontrado: {EXEC}\nCompile antes (veja o README).")


def ler_casos(caminho):
    casos = []
    with open(caminho, encoding="utf-8") as f:
        for linha in f:
            linha = linha.rstrip("\r\n")
            if not linha.strip() or linha.lstrip().startswith("#"):
                continue
            palavra, esperado = linha.rsplit(";", 1)
            if palavra == "<vazia>":
                palavra = ""
            casos.append((palavra, esperado.strip().lower()))
    return casos


def interpretar(saida):
    s = saida.lower()
    if "rejeit" in s:       # testa rejeita primeiro
        return "rejeita"
    if "aceit" in s:
        return "aceita"
    return "indefinido"


def main():
    casos = ler_casos(CASOS)
    falhas = 0
    print(f"{'palavra':<14}{'esperado':<10}{'obtido':<11}resultado")
    print("-" * 50)
    for palavra, esperado in casos:
        try:
            r = subprocess.run([EXEC], input=palavra + "\n", capture_output=True,
                               text=True, timeout=5)
            saida = r.stdout
        except subprocess.TimeoutExpired:
            saida = "TIMEOUT"
        obtido = interpretar(saida)
        ok = obtido == esperado
        falhas += not ok
        nome = repr(palavra) if palavra == "" else palavra
        print(f"{nome:<14}{esperado:<10}{obtido:<11}{'OK' if ok else 'FALHOU'}")
        if not ok:
            print(f"    saida do programa: {saida.strip()!r}")
    total = len(casos)
    print("-" * 50)
    print(f"{total - falhas}/{total} testes passaram")
    sys.exit(1 if falhas else 0)


if __name__ == "__main__":
    main()