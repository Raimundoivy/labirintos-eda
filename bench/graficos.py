import csv
import math
import os
import sys
from collections import defaultdict
import matplotlib.pyplot as plt


def ler_csv(caminho):
    series = defaultdict(list)
    with open(caminho, newline="", encoding="utf-8") as f:
        leitor = csv.DictReader(f)
        for linha in leitor:
            alg = linha["algoritmo"].strip()
            series[alg].append({
                "n": int(linha["n"]),
                "media": float(linha["media_ms"]),
                "desvio": float(linha["desvio_ms"]),
            })
    for alg in series:
        series[alg].sort(key=lambda item: item["n"])
    return series


def plotar_tempo(series, algs_labels, titulo, saida_png):
    encontrou = False
    plt.figure(figsize=(8, 5))
    for alg, rotulo in algs_labels:
        pontos = series.get(alg, [])
        if not pontos:
            continue
        encontrou = True
        ns = [p["n"] for p in pontos]
        medias = [p["media"] for p in pontos]
        desvios = [p["desvio"] for p in pontos]
        plt.errorbar(ns, medias, yerr=desvios, marker="o", capsize=4, label=rotulo)

    if not encontrou:
        plt.close()
        return

    plt.xscale("log", base=2)
    plt.yscale("log")
    plt.xlabel("Tamanho da entrada (n)")
    plt.ylabel("Tempo médio (ms)")
    plt.title(titulo)
    plt.grid(True, which="both", linestyle="--", alpha=0.5)
    plt.legend()
    plt.tight_layout()
    plt.savefig(saida_png, dpi=150)
    plt.close()


def plotar_razoes(series, configs, titulo, saida_png, escala_log=False):
    encontrou = False
    plt.figure(figsize=(8, 5))
    for alg, fn_teorica, rotulo in configs:
        pontos = series.get(alg, [])
        if not pontos:
            continue
        encontrou = True
        ns = [p["n"] for p in pontos]
        razoes = [p["media"] / fn_teorica(p["n"]) for p in pontos]
        plt.plot(ns, razoes, marker="s", label=rotulo)

    if not encontrou:
        plt.close()
        return

    plt.xscale("log", base=2)
    if escala_log:
        plt.yscale("log")
    plt.xlabel("Tamanho da entrada (n)")
    plt.ylabel("Razão tempo / f(n)")
    plt.title(titulo)
    plt.grid(True, which="both", linestyle="--", alpha=0.5)
    plt.legend()
    plt.tight_layout()
    plt.savefig(saida_png, dpi=150)
    plt.close()


def caminhos_e3_ingenua(n):
    # No CSV do benchmark.cpp, n = L * L (grade quadrada L x L)
    lado = math.isqrt(n)
    return float(math.comb(2 * lado - 2, lado - 1))


def main():
    pasta_bench = os.path.dirname(os.path.abspath(__file__))
    caminho_csv = sys.argv[1] if len(sys.argv) > 1 else os.path.join(pasta_bench, "benchmark.csv")
    series = ler_csv(caminho_csv)

    # E1: Union-Find ingenuo vs otimizado
    plotar_tempo(
        series,
        [("kruskal UF ingenuo", "UF Ingênuo"), ("kruskal UF otimizado", "UF Rank + Compressão")],
        "E1 — Union-Find (Tempo × n = L·C)",
        os.path.join(pasta_bench, "e1_tempo.png"),
    )
    plotar_razoes(
        series,
        [
            ("kruskal UF ingenuo", lambda n: float(n * n), "UF Ingênuo: tempo / n²"),
            ("kruskal UF otimizado", lambda n: n * math.log2(n), "UF Otimizado: tempo / (n lg n)"),
        ],
        "E1 — Razões Assintóticas Union-Find (eixo y logarítmico)",
        os.path.join(pasta_bench, "e1_razao_comparacao.png"),
        escala_log=True,
    )
    plotar_razoes(
        series,
        [("kruskal UF ingenuo", lambda n: float(n * n), "UF Ingênuo: tempo / n²")],
        "E1 — Razão Assintótica Union-Find Ingênuo (tempo / n²)",
        os.path.join(pasta_bench, "e1_razao_ingenua.png"),
    )
    plotar_razoes(
        series,
        [("kruskal UF otimizado", lambda n: n * math.log2(n), "UF Otimizado: tempo / (n lg n)")],
        "E1 — Razão Assintótica Union-Find Otimizado (tempo / (n lg n))",
        os.path.join(pasta_bench, "e1_razao.png"),
    )

    # E2: Kruskal + BFS vs DFS + BFS
    plotar_tempo(
        series,
        [("kruskal + BFS", "Kruskal + BFS — Θ(n lg n)"), ("DFS iterativa + BFS", "DFS + BFS — Θ(n)")],
        "E2 — Kruskal + BFS vs DFS + BFS (Tempo × n = L·C)",
        os.path.join(pasta_bench, "e2_tempo.png"),
    )
    plotar_razoes(
        series,
        [
            ("kruskal + BFS", lambda n: n * math.log2(n), "Kruskal + BFS: tempo / (n lg n)"),
            ("DFS iterativa + BFS", lambda n: float(n), "DFS + BFS: tempo / n"),
        ],
        "E2 — Razões Assintóticas (Kruskal + BFS vs DFS + BFS)",
        os.path.join(pasta_bench, "e2_razao.png"),
    )

    
    # E3: Rota de moedas ingenua vs PD (n = L * C)
    plotar_tempo(
        series,
        [("moedas ingenua", "Ingênua — O(C(2L-2, L-1))"), ("moedas PD", "PD — Θ(L·C)")],
        "E3 — Coleta de Moedas na Grade (Tempo × n = L·C)",
        os.path.join(pasta_bench, "e3_tempo.png"),
    )
    plotar_razoes(
        series,
        [("moedas ingenua", caminhos_e3_ingenua, "Ingênua: tempo / C(L+C-2, L-1)")],
        "E3 — Razão Assintótica da Versão Ingênua (eixo y logarítmico)",
        os.path.join(pasta_bench, "e3_razao_ingenua.png"),
        escala_log=True,
    )
    plotar_razoes(
        series,
        [("moedas PD", lambda n: float(n), "PD: tempo / (L·C)")],
        "E3 — Razão Assintótica da PD (tempo / n)",
        os.path.join(pasta_bench, "e3_razao_pd.png"),
    )

    # E4: Par mais proximo forca bruta vs D&C
    plotar_tempo(
        series,
        [("par forca bruta", "Força Bruta — Θ(n²)"), ("par divisao e conquista", "Divisão e Conquista — Θ(n lg n)")],
        "E4 — Par Mais Próximo (Tempo × n)",
        os.path.join(pasta_bench, "e4_tempo.png"),
    )
    plotar_razoes(
        series,
        [("par forca bruta", lambda n: float(n * n), "Força Bruta: tempo / n²")],
        "E4 — Razão Assintótica Força Bruta (tempo / n²)",
        os.path.join(pasta_bench, "e4_razao_fb.png"),
    )
    plotar_razoes(
        series,
        [("par divisao e conquista", lambda n: n * math.log2(n), "D&C: tempo / (n lg n)")],
        "E4 — Razão Assintótica Divisão e Conquista (tempo / (n lg n))",
        os.path.join(pasta_bench, "e4_razao_dc.png"),
    )
    print("Gráficos gerados em:", pasta_bench)


if __name__ == "__main__":
    main()