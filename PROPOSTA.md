# Proposta de Projeto — Gerador e Solucionador de Labirintos (Projeto C)

**Disciplina:** Estrutura de Dados Avançada (EDA) — Ciência da Computação, IFAM  
**Equipe:** Antônio Kássio, Breno Daniel, Raimundo Nonato  
**Período:** 23/11/2026 a 14/12/2026 (4 sprints)  
**Repositório:** `https://github.com/Raimundoivy/labirintos-eda`

## 1. Visão Geral e Objetivo

O projeto consiste no desenvolvimento, em **C++17**, de um sistema em modo texto (ASCII) que gera, valida, resolve e pontua labirintos perfeitos, integrando mecânicas de jogo (ranking de jogadores, fila de eventos por turno, rota de moedas, troco mínimo e busca de itens próximos) e um modo de benchmark para análise experimental de desempenho. Todas as estruturas de dados e algoritmos centrais (grafo por listas de adjacência, Union-Find, Heap binária, pilha e fila próprias para DFS/BFS, Mergesort estável, Programação Dinâmica e Divisão e Conquista) serão implementados do zero pela equipe, sem o uso de equivalentes prontos da STL nas partes avaliadas.

## 2. Modelagem do Labirinto como Grafo

O tabuleiro de dimensões $L \times C$ é modelado como um **grafo não-direcionado** $G = (V, E)$:

* **Vértices ($V$):** cada célula $(i, j)$ corresponde ao vértice indexado por $v = i \cdot C + j$ ($0 \le i < L$, $0 \le j < C$), totalizando $|V| = L \cdot C$ vértices.
* **Arestas ($E$):** existe uma aresta entre dois vizinhos ortogonais (norte, sul, leste, oeste) se, e somente se, não houver parede entre eles.
* **Representação em memória:** as listas de adjacência são armazenadas em um bloco fixo de até 4 vizinhos por célula (evitando `std::vector<std::vector<int>>`). A matriz de caracteres $(2L + 1) \times (2C + 1)$ é utilizada exclusivamente para entrada/saída em arquivo e desenho ASCII no terminal (`#` parede, espaço passagem, `E` entrada, `S` saída, `.` caminho, `$` moeda e `*` item).
* **Labirinto perfeito:** configura-se como uma **árvore** — grafo conexo e acíclico com exatamente $|E| = L \cdot C - 1$ passagens, garantindo um único caminho simples entre quaisquer duas células.

## 3. Diretrizes Técnicas e Validação

* **Compilação e organização:** código modularizado em pares `.hpp`/`.cpp` dentro de `src/` e menu em `main.cpp`, compilado via `Makefile` único com `g++ -std=c++17 -Wall -Wextra -O2` sem warnings.
* **Aleatoriedade e reprodutibilidade:** uso exclusivo de `std::mt19937` com semente fornecida pelo usuário (sem distribuições da STL), com redução para $[0, n)$ e embaralhamento Fisher-Yates implementados pela equipe.
* **Testes, robustez e versionamento:** validação rigorosa de arquivos malformados nos 6 formatos de entrada, testes unitários automatizados em `testes/` (incluindo casos-limite em `dados/limites/`) e controle de versão via GitHub com Pull Requests e commits distribuídos entre os 3 integrantes ao longo das 4 sprints.

## 4. Divisão de Tarefas por Membro

| Integrante | Requisitos | Estruturas e Algoritmos | Tarefas Complementares |
| :--- | :--- | :--- | :--- |
| **Raimundo** | RF1, RF3, RF4 | Grafo, desenho ASCII, DFS (recursiva, iterativa e verificação) e BFS | Repositório, `Makefile`, leitura/gravação de `labirinto.txt`, menu interativo e `README.md` |
| **Kássio** | RF2, RF5 | Union-Find (ingênuo e otimizado com *rank* + *path compression*), Kruskal randomizado (com Fisher-Yates), Heap binária (ranking, eventos, `constroiHeap` e `heapSort`) | Leitores de `jogadores.txt` e `eventos.txt`, `gerador.cpp`, partida simulada, proposta de 1 página e consolidação do relatório |
| **Breno** | RF6, RF7, RF8 | Rota de moedas (ingênua e PD), troco mínimo (PD e guloso), par mais próximo (D&C e força bruta), Mergesort estável, fila FIFO e pilha | Mini-framework de testes, leitores de `moedas.txt`, `loja.txt` e `itens.txt`, infraestrutura de benchmark, CSV do RF9, `bench/graficos.py` e checklist de entrega |