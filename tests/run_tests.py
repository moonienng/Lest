#!/usr/bin/env python3
"""
Testes automatizados do Sistema de Gerenciamento de Falhas (Lest).

Compila o main.c (ou usa um binário existente), executa o programa alimentando
a entrada padrão com sequências de operações e verifica a saída.

Uso:
    python3 run_tests.py                  # compila e roda todos os testes
    python3 run_tests.py --bin ./lest     # usa binário já compilado
    python3 run_tests.py --valgrind       # também checa vazamentos (Linux/WSL)
    python3 run_tests.py -k CT-33         # roda um teste específico
"""

import argparse
import os
import random
import re
import shutil
import subprocess
import sys
from dataclasses import dataclass, field
from typing import Dict, List, Optional, Tuple

# Codificação da saída do programa. Se os acentos não baterem (ex.: CodeBlocks
# no Windows salvando em cp1252), troque para "latin-1".
ENCODING = "utf-8"
TIMEOUT_S = 5  # acima disso, considera-se loop infinito


# ---------------------------------------------------------------------------
# Estrutura de um teste
# ---------------------------------------------------------------------------
@dataclass
class Teste:
    id: str
    descricao: str
    entrada: List[str]
    deve_conter: List[str] = field(default_factory=list)
    nao_deve_conter: List[str] = field(default_factory=list)
    contagens: Dict[str, int] = field(default_factory=dict)
    listagem: Optional[List[int]] = None  # NUIs esperados no último "Listar"
    valgrind: bool = False


# ---------------------------------------------------------------------------
# Construtores de operações. Cada operação termina com uma linha vazia,
# consumida pelo pausar() do programa.
# ---------------------------------------------------------------------------
def op(*campos) -> List[str]:
    return [str(c) for c in campos] + [""]


def cadastra(cod, nome):     return op("1", cod, nome)
def registra(nui, cod, grv): return op("2", nui, cod, grv)
def consulta(cod):           return op("3", cod)
def lista():                 return op("4")
def exclui_inc(nui, c="s"):  return op("5", nui, c)
def exclui_eq(cod, c="s"):   return op("6", cod, c)
def sai(c="s"):              return op("7", c)


def base_arvore() -> List[str]:
    """Equipamento 1000 com incidentes 50, 30, 70, 20, 40, 60, 80."""
    linhas = cadastra(1000, "EQ-A")
    for nui in (50, 30, 70, 20, 40, 60, 80):
        linhas += registra(nui, 1000, 1)
    return linhas


def stress_abb() -> Tuple[List[str], List[int]]:
    """90 incidentes (NUI 10..99, todos válidos), remoção de 45 aleatórios."""
    rng = random.Random(42)
    nuis = list(range(10, 100))
    rng.shuffle(nuis)
    removidos = rng.sample(range(10, 100), 45)

    linhas = cadastra(1000, "EQ-A")
    for n in nuis:
        linhas += registra(n, 1000, rng.randint(1, 3))
    for n in removidos:
        linhas += exclui_inc(n)
    linhas += lista() + sai()
    esperado = sorted(set(range(10, 100)) - set(removidos))
    return linhas, esperado


def stress_hash() -> List[str]:
    """200 equipamentos (códigos 1000..1199), muitas colisões em M = 43."""
    linhas = []
    for cod in range(1000, 1200):
        linhas += cadastra(cod, f"EQ-{cod}")
    linhas += consulta(1000) + consulta(1199) + sai()
    return linhas


_stress_abb_entrada, _stress_abb_esperado = stress_abb()


# ---------------------------------------------------------------------------
# Casos de teste (IDs seguem o documento de casos de teste)
# ---------------------------------------------------------------------------
TESTES: List[Teste] = [
    # ----- Cadastro de equipamento (opção 1) -----
    Teste("CT-01", "Cadastro válido com consulta posterior",
          cadastra(1000, "Placa-01") + consulta(1000) + sai(),
          deve_conter=["Placa-01"], contagens={"Cadastro Realizado": 1}),
    Teste("CT-02/03", "Limites do código: 1000 e 9999 aceitos",
          cadastra(1000, "Min") + cadastra(9999, "Max") + consulta(9999) + sai(),
          deve_conter=["Max"], contagens={"Cadastro Realizado": 2}),
    Teste("CT-04/05", "Códigos 999 e 10000 não são cadastrados",
          cadastra(999, "Baixo") + cadastra(10000, "Alto")
          + consulta(999) + sai(),
          nao_deve_conter=["Cadastro Realizado"]),
    Teste("CT-06", "Código duplicado é rejeitado",
          cadastra(1000, "EQ-A") + cadastra(1000, "EQ-B")
          + consulta(1000) + sai(),
          contagens={"Cadastro Realizado": 1}, nao_deve_conter=["EQ-B"]),
    Teste("CT-07", "Colisão na hash (1000 e 1043) não sobrescreve dados",
          cadastra(1000, "EQ-A") + cadastra(1043, "EQ-B")
          + consulta(1000) + consulta(1043) + sai(),
          deve_conter=["EQ-A", "EQ-B"], contagens={"Cadastro Realizado": 2}),
    Teste("CT-09/10", "Nome com 10 caracteres inteiro; nome longo é truncado",
          cadastra(1000, "ABCDEFGHIJ") + consulta(1000)
          + cadastra(1001, "PC-Laboratorio01") + consulta(1001) + sai(),
          deve_conter=["ABCDEFGHIJ", "PC-Laborat"],
          nao_deve_conter=["Laboratorio"]),
    Teste("CT-12", "Nome vazio é rejeitado",
          cadastra(1000, "") + consulta(1000) + sai(),
          nao_deve_conter=["Cadastro Realizado"]),
    Teste("CT-13", "Código não numérico não trava o programa",
          op("1", "abc") + sai(),
          nao_deve_conter=["Cadastro Realizado"], deve_conter=["inválid"]),

    # ----- Registro de incidente (opção 2) -----
    Teste("CT-14", "Incidente válido aparece na listagem e na consulta",
          cadastra(1000, "EQ-A") + registra(10, 1000, 2)
          + consulta(1000) + lista() + sai(),
          deve_conter=["Incidentes relacionados:1"],
          contagens={"Cadastro Realizado": 2}, listagem=[10]),
    Teste("CT-16", "NUI 9 e 100 são rejeitados",
          cadastra(1000, "EQ-A") + registra(9, 1000, 1)
          + registra(100, 1000, 1) + lista() + sai(),
          listagem=[]),
    Teste("CT-17", "NUI duplicado não altera o incidente original",
          cadastra(1000, "EQ-A") + registra(10, 1000, 1)
          + registra(10, 1000, 3) + lista() + sai(),
          listagem=[10], nao_deve_conter=["Gravidade do incidente: 3"]),
    Teste("CT-18", "Incidente em equipamento inexistente é rejeitado",
          registra(10, 4321, 1) + lista() + sai(),
          deve_conter=["Equipamento não encontrado"], listagem=[]),
    Teste("CT-20/21", "Gravidades 1, 2, 3 aceitas; 0 e 4 rejeitadas",
          cadastra(1000, "EQ-A")
          + registra(10, 1000, 1) + registra(11, 1000, 2)
          + registra(12, 1000, 3) + registra(13, 1000, 0)
          + registra(14, 1000, 4) + lista() + sai(),
          listagem=[10, 11, 12]),
    Teste("CT-22", "Três incidentes no mesmo equipamento",
          cadastra(1000, "EQ-A") + registra(10, 1000, 1)
          + registra(11, 1000, 1) + registra(12, 1000, 1)
          + consulta(1000) + sai(),
          deve_conter=["Incidentes relacionados:3"]),
    Teste("CT-23", "Incidentes de equipamentos diferentes ficam separados",
          cadastra(1000, "EQ-A") + cadastra(2000, "EQ-B")
          + registra(10, 1000, 1) + registra(20, 2000, 1)
          + consulta(1000) + consulta(2000) + sai(),
          contagens={"Incidentes relacionados:1": 2}),

    # ----- Consulta (opção 3) -----
    Teste("CT-24", "Equipamento sem incidentes",
          cadastra(1000, "EQ-A") + consulta(1000) + sai(),
          deve_conter=["Incidentes relacionados:0"]),
    Teste("CT-25", "Equipamento com sete incidentes",
          base_arvore() + consulta(1000) + sai(),
          deve_conter=["Incidentes relacionados:7", "NUI: 20", "NUI: 80"]),
    Teste("CT-26", "Equipamento inexistente",
          consulta(5555) + sai(),
          deve_conter=["encontrar o equipamento"]),

    # ----- Listagem (opção 4) -----
    Teste("CT-29", "Listagem com árvore vazia",
          lista() + sai(),
          deve_conter=["Não há incidentes"], listagem=[]),
    Teste("CT-30", "Ordem crescente com inserções em ordem mista",
          base_arvore() + lista() + sai(),
          listagem=[20, 30, 40, 50, 60, 70, 80]),
    Teste("CT-31", "Ordem crescente com outra sequência de inserção",
          cadastra(1000, "EQ-A")
          + registra(99, 1000, 1) + registra(10, 1000, 1)
          + registra(55, 1000, 1) + registra(23, 1000, 1)
          + registra(87, 1000, 1) + lista() + sai(),
          listagem=[10, 23, 55, 87, 99]),

    # ----- Exclusão de incidente (opção 5) -----
    Teste("CT-33", "Remoção de nó folha (20)",
          base_arvore() + exclui_inc(20) + lista() + sai(),
          listagem=[30, 40, 50, 60, 70, 80]),
    Teste("CT-34", "Remoção de nó com um filho (40, depois 30)",
          base_arvore() + exclui_inc(40) + exclui_inc(30) + lista() + sai(),
          listagem=[20, 50, 60, 70, 80]),
    Teste("CT-35", "Remoção de nó com dois filhos (raiz 50)",
          base_arvore() + exclui_inc(50) + lista() + sai(),
          listagem=[20, 30, 40, 60, 70, 80]),
    Teste("CT-36", "Remoção de nó com dois filhos interno (70)",
          base_arvore() + exclui_inc(70) + lista() + sai(),
          listagem=[20, 30, 40, 50, 60, 80]),
    Teste("CT-37", "Remoção do único incidente",
          cadastra(1000, "EQ-A") + registra(10, 1000, 1)
          + exclui_inc(10) + lista() + sai(),
          listagem=[]),
    Teste("CT-38", "Remoção de incidente inexistente",
          base_arvore() + exclui_inc(15) + lista() + sai(),
          deve_conter=["Não foi possível encontrar o incidente"],
          listagem=[20, 30, 40, 50, 60, 70, 80]),
    Teste("CT-39", "Cancelamento da exclusão preserva a árvore",
          base_arvore() + exclui_inc(60, "n") + lista() + sai(),
          listagem=[20, 30, 40, 50, 60, 70, 80]),
    Teste("CT-40", "Exclusão de incidente remove também da lista do equipamento",
          base_arvore() + exclui_inc(30) + consulta(1000) + sai(),
          deve_conter=["Incidentes relacionados:6", "NUI: 20"],
          nao_deve_conter=["NUI: 30"]),
    Teste("CT-41", "Sequência de remoções",
          base_arvore() + exclui_inc(20) + exclui_inc(80)
          + exclui_inc(50) + lista() + sai(),
          listagem=[30, 40, 60, 70]),

    # ----- Exclusão de equipamento (opção 6) -----
    Teste("CT-42", "Equipamento sem incidentes é removido",
          cadastra(1000, "EQ-A") + exclui_eq(1000) + consulta(1000) + sai(),
          deve_conter=["encontrar o equipamento"]),
    Teste("CT-43", "Exclusão de equipamento remove seus incidentes da árvore",
          base_arvore() + exclui_eq(1000) + lista() + sai(),
          listagem=[]),
    Teste("CT-44", "Exclusão em colisão não afeta o outro equipamento",
          cadastra(1000, "EQ-A") + cadastra(1043, "EQ-B")
          + registra(10, 1043, 1) + exclui_eq(1000)
          + consulta(1043) + sai(),
          deve_conter=["EQ-B", "Incidentes relacionados:1"]),
    Teste("CT-45", "Exclusão não afeta incidentes de outro equipamento",
          cadastra(1000, "EQ-A") + cadastra(2000, "EQ-B")
          + registra(10, 1000, 1) + registra(20, 2000, 1)
          + exclui_eq(1000) + lista() + sai(),
          listagem=[20]),
    Teste("CT-46", "Equipamento inexistente",
          exclui_eq(7777) + sai(),
          deve_conter=["Equipamento não encontrado"]),
    Teste("CT-47", "Cancelamento preserva equipamento e incidentes",
          base_arvore() + exclui_eq(1000, "n") + consulta(1000) + sai(),
          deve_conter=["Incidentes relacionados:7"]),

    # ----- Encerramento (opção 7) -----
    Teste("CT-49", "Encerrar com dados e sem vazamentos",
          base_arvore() + sai(), deve_conter=["Até mais"], valgrind=True),
    Teste("CT-50", "Encerrar só com equipamentos, sem vazamentos",
          cadastra(1000, "EQ-A") + sai(),
          deve_conter=["Até mais"], valgrind=True),
    Teste("CT-51", "Cancelar encerramento volta ao menu",
          base_arvore() + sai("n") + lista() + sai(),
          listagem=[20, 30, 40, 50, 60, 70, 80],
          nao_deve_conter=["Até mais"]),
    Teste("CT-52", "Encerrar sem nada cadastrado",
          sai(), deve_conter=["Até mais"], valgrind=True),

    # ----- Entradas inválidas no menu -----
    Teste("CT-53", "Opção fora do menu",
          op("9") + sai(), deve_conter=["Opção inválida"]),
    Teste("CT-54", "Opção não numérica",
          op("x") + sai(), deve_conter=["inválid"]),
    Teste("CT-56", "Confirmação maiúscula 'S' é aceita",
          cadastra(1000, "EQ-A") + registra(10, 1000, 1)
          + exclui_inc(10, "S") + lista() + sai(),
          listagem=[]),
    Teste("CT-59", "Entradas inválidas seguidas de encerramento, sem vazamentos",
          op("9") + op("abc") + sai(),
          deve_conter=["Até mais"], valgrind=True),

    # ----- Stress e memória -----
    Teste("CT-58", "Fluxo completo sob Valgrind",
          base_arvore() + exclui_inc(20) + exclui_eq(1000) + sai(),
          deve_conter=["Até mais"], valgrind=True),
    Teste("CT-60", "Stress da ABB: 90 incidentes, 45 removidos",
          _stress_abb_entrada, listagem=_stress_abb_esperado),
    Teste("CT-61", "Stress da hash: 200 equipamentos com colisões",
          stress_hash(),
          contagens={"Cadastro Realizado": 200}, deve_conter=["EQ-1199"]),
]


# ---------------------------------------------------------------------------
# Execução e verificação
# ---------------------------------------------------------------------------
def compila(fonte: str, saida: str) -> str:
    cc = shutil.which("gcc") or shutil.which("cc")
    if cc is None:
        sys.exit("Compilador gcc não encontrado.")
    r = subprocess.run([cc, "-std=c99", "-Wall", "-g", fonte, "-o", saida],
                       capture_output=True, text=True)
    if r.returncode != 0:
        print(r.stderr)
        sys.exit("Falha na compilação.")
    return saida


def executa(binario: str, linhas: List[str], com_valgrind: bool):
    entrada = ("\n".join(linhas) + "\n").encode(ENCODING)
    cmd = [binario]
    if com_valgrind:
        cmd = ["valgrind", "--leak-check=full", "--error-exitcode=99", binario]
    try:
        p = subprocess.run(cmd, input=entrada, capture_output=True,
                           timeout=TIMEOUT_S)
    except subprocess.TimeoutExpired:
        return None, "", -1
    return (p.stdout.decode(ENCODING, "replace"),
            p.stderr.decode(ENCODING, "replace"),
            p.returncode)


def nuis_na_listagem(saida: str) -> List[int]:
    """Extrai os NUIs impressos após o último cabeçalho da opção 4."""
    marcador = "----- Listar todos os Incidentes"
    if marcador not in saida:
        return []
    bloco = saida.split(marcador)[-1].split("MENU PRINCIPAL")[0]
    return [int(n) for n in re.findall(r"identificação:\s*(\d+)", bloco)]


def analisa_valgrind(err: str) -> List[str]:
    falhas = []
    for rotulo in ("definitely lost", "indirectly lost", "possibly lost"):
        m = re.search(rotulo + r": ([\d,]+) bytes", err)
        if m and m.group(1).replace(",", "") != "0":
            falhas.append(f"vazamento -> {m.group(0)}")
    m = re.search(r"ERROR SUMMARY: ([\d,]+) errors", err)
    if m and m.group(1).replace(",", "") != "0":
        falhas.append(f"Valgrind reportou erros -> {m.group(0)}")
    return falhas


def avalia(teste: Teste, binario: str, usar_valgrind: bool) -> List[str]:
    vg = usar_valgrind and teste.valgrind
    out, err, rc = executa(binario, teste.entrada, vg)
    if out is None:
        return [f"programa não encerrou em {TIMEOUT_S}s (possível loop infinito)"]

    falhas = []
    if rc != 0:
        falhas.append(f"código de saída {rc} (esperado 0)")
    for trecho in teste.deve_conter:
        if trecho not in out:
            falhas.append(f'esperado conter "{trecho}"')
    for trecho in teste.nao_deve_conter:
        if trecho in out:
            falhas.append(f'não deveria conter "{trecho}"')
    for trecho, n in teste.contagens.items():
        real = out.count(trecho)
        if real != n:
            falhas.append(f'"{trecho}" apareceu {real}x (esperado {n}x)')
    if teste.listagem is not None:
        obtida = nuis_na_listagem(out)
        if obtida != teste.listagem:
            falhas.append(f"listagem obtida {obtida}, esperada {teste.listagem}")
    if vg:
        falhas += analisa_valgrind(err)
    return falhas


def main():
    ap = argparse.ArgumentParser(description="Testes automatizados do Lest")
    ap.add_argument("--fonte", default=os.path.join(
        os.path.dirname(os.path.abspath(__file__)), "..", "main.c"))
    ap.add_argument("--bin", help="binário já compilado (pula a compilação)")
    ap.add_argument("--valgrind", action="store_true",
                    help="verifica vazamentos nos testes marcados")
    ap.add_argument("-k", metavar="ID", help="roda só o teste indicado")
    args = ap.parse_args()

    if args.valgrind and shutil.which("valgrind") is None:
        sys.exit("Valgrind não encontrado (use Linux ou WSL).")

    if args.bin:
        binario = os.path.abspath(args.bin)
    else:
        nome = "lest_teste.exe" if os.name == "nt" else "lest_teste"
        binario = compila(os.path.abspath(args.fonte),
                          os.path.join(os.path.dirname(os.path.abspath(__file__)), nome))

    testes = [t for t in TESTES if args.k is None or t.id == args.k]
    if not testes:
        sys.exit(f"Nenhum teste com ID {args.k}.")

    aprovados = 0
    for t in testes:
        falhas = avalia(t, binario, args.valgrind)
        if not falhas:
            aprovados += 1
            print(f"[PASSOU] {t.id:<9} {t.descricao}")
        else:
            print(f"[FALHOU] {t.id:<9} {t.descricao}")
            for f in falhas:
                print(f"           - {f}")

    print(f"\n{aprovados}/{len(testes)} testes aprovados.")
    sys.exit(0 if aprovados == len(testes) else 1)


if __name__ == "__main__":
    main()