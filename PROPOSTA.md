# Proposta do Projeto C: Gerador e Solucionador de Labirintos

Disciplina: Estrutura de Dados Avançada (EDA), Ciência da Computação, IFAM  
Equipe: Antônio Kássio, Breno Daniel, Raimundo Nonato  
Período: 23/11/2026 a 14/12/2026, em 4 sprints  
Repositório: <https://github.com/Raimundoivy/labirintos-eda>

## Modelagem do labirinto como grafo

Um labirinto de $L \times C$ células é um grafo não dirigido $G = (V, E)$. A célula $(i, j)$, com $0 \le i < L$ e $0 \le j < C$, é o vértice $v = i \cdot C + j$. O grafo tem $|V| = L \cdot C$ vértices. Há uma aresta entre duas células vizinhas ao norte, ao sul, a leste ou a oeste quando não há parede entre elas.

Cada célula tem no máximo 4 vizinhas. Por isso, as listas de adjacência ficam num vetor só, com 4 posições por vértice. A matriz de $(2L + 1) \times (2C + 1)$ caracteres só serve para ler e gravar o arquivo e para desenhar o labirinto no terminal. Nela, `#` é parede, o espaço é passagem, `E` é a entrada, `S` é a saída e `.` é o caminho.

O labirinto é perfeito quando $G$ é uma árvore, ou seja, um grafo conexo e sem ciclos. Uma árvore de $L \cdot C$ vértices tem $L \cdot C - 1$ passagens. Nesse caso, há um só caminho simples entre duas células quaisquer.

## Divisão de tarefas por membro

| Integrante | Requisitos | Estruturas e algoritmos | Outras tarefas |
| :------------- | :------------ | :------------------------------------ | :------------------------------------ |
| Raimundo Nonato | RF1, RF3, RF4 | Grafo, desenho, DFS recursiva e iterativa, verificação e BFS | Repositório, `Makefile`, leitura e gravação de `labirinto.txt`, menu e `README.md` |
| Antônio Kássio | RF2, RF5 | Union-find ingênuo e com *rank* e compressão de caminho, Kruskal com Fisher–Yates, heap de ranking e de eventos | Leitores de `jogadores.txt` e `eventos.txt`, `gerador.cpp`, partida simulada, esta proposta e consolidação do relatório |
| Breno Daniel | RF6, RF7, RF8, RF9 | Rota de moedas ingênua e por PD, troco por PD e guloso, par mais próximo por divisão e conquista e por força bruta, `mergesort`, fila e pilha | Leitores de `moedas.txt`, `loja.txt` e `itens.txt`, benchmark, CSV do RF9, `bench/graficos.py` e testes |
