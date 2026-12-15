# Diário de desenvolvimento

## Sprint 1 · 23/11 a 26/11

### Raimundo · 26/11

- Fiz: o Makefile, a classe `Grafo` com o bloco fixo de 4 vizinhos, o desenho ASCII, a leitura e a gravação do `labirinto.txt` com validação e o `main` que desenha um arquivo.
- Erro: o índice do bloco de vizinhos usava `static_cast<std::size_t>(v) * 4`, um cast sem necessidade.
- Solução: o maior vértice é 4.000.000, e 4.000.000 × 4 cabe em `int`. Tirei o cast.

### Kássio · 26/11

- Fiz: as duas implementações de Union-Find (`UnionFindIngenuo` e `UnionFindOtimizado`, com compressão de caminho e união por rank) e os testes unitários em `teste_union_find.cpp`.
- Erro: tentar unir dois vértices que já pertenciam ao mesmo componente sem retorno antecipado podia distorcer o controle de rank e a contagem de conjuntos.
- Solução: adicionei a checagem `findSet(u) == findSet(v)` antes de efetuar a união e cobri os casos de repetição e borda no `teste_union_find.cpp`.

### Breno · 26/11

- Fiz: as estruturas de dados próprias sem STL para fila circular, pilha e ordenação (mergesort).
- Erro: na fila circular, o índice de retirada avançava sem envolver a capacidade do vetor interno, causando acesso fora dos limites após várias operações.
- Solução: apliquei aritmética modular (inicio + 1) % capacidade e redimensionamento ao atingir a capacidade máxima.

## Sprint 2 · 27/11 a 03/12

### Kássio · 03/12

- Fiz: a geração de labirintos por Kruskal em `kruskal.hpp` (`gerarKruskal<UF>`) parametrizada pelo tipo de Union-Find, levantando as paredes da grade, embaralhando pesos com `std::mt19937` e ordenando com o `mergesort`.
- Erro: no caso-limite de labirinto 1 × 1, o vetor de paredes ficava vazio e o índice `paredes.size() - 1` em `size_t` causava underflow; além disso, o laço seguia testando paredes mesmo depois de a árvore geradora já estar completa.
- Solução: adicionei o retorno imediato para `n <= 1` no início de `gerarKruskal` e a parada antecipada ao derrubar `n - 1` paredes.

### Raimundo · 03/12

- Fiz: a geração por DFS recursiva e iterativa com a pilha do Breno, a verificação de labirinto perfeito com o ciclo ou a célula inalcançável, a BFS com a fila do Breno, a célula mais distante e o esqueleto do menu. Também limpei a fila, a pilha e o mergesort.
- Erro: a DFS recursiva em 2000 × 2000 passa dos 8 MB da pilha de chamadas e para com falha de segmentação.
- Solução: o menu aceita a recursiva só até 100 × 100 células e oferece a iterativa acima disso.

### Breno · 03/12

- Fiz: os algoritmos de coleta máxima de moedas na grade, o problema do troco, a primeira versão do par mais próximo e os leitores de moedas, loja e itens.
- Erro: a primeira versão do par mais próximo reordenava a faixa central por y dentro de cada chamada recursiva em Θ(n log² n), além de manter marcas de conflito de merge em moedas.cpp.
- Solução: os conflitos foram removidos e o algoritmo foi refatorado para manter índices pré-ordenados por x e y, atingindo Θ(n log n).

## Sprint 3 · 04/12 a 09/12

### Kássio · 09/12

- Fiz: a `Heap` genérica com suporte a observador de trocas e o módulo `Ranking` (`ranking.hpp`/`.cpp`) usando Max-Heap, vetor de posições sincronizado via lambda `[this]` para atualizar pontuações em O(lg n) e `rankingCompleto()` com desempate estável pelo `mergesort`.
- Erro: ao alterar a pontuação de um jogador já cadastrado, procurar o elemento linearmente derrubava a atualização para O(n), e sem acompanhar as trocas internas da heap o vetor auxiliar de posições perdia sincronia.
- Solução: conectei a `Heap` a uma lambda capturando `[this]` que atualiza o índice de cada jogador em O(1) a cada troca interna, mantendo a atualização de prioridade em O(lg n).

### Raimundo · 09/12

- Fiz: a comparação dos geradores com os becos sem saída e o comprimento de E a S, os casos-limite do labirinto em `dados/limites/`, a recusa de entradas inválidas no menu e um par `.hpp`/`.cpp` por estrutura, como pede a regra técnica 2.
- Erro: o labirinto 1 × 1 tem E e S na mesma célula, e o programa marcava essa célula com `@`. A seção 4 do enunciado só aceita `#`, espaço, `E` e `S`, e o arquivo salvo saía fora do formato.
- Solução: o 1 × 1 se desenha e se grava com `E`, e a leitura recusa o `@` como caractere inválido.

### Breno · 09/12

- Fiz: o benchmark do RF9 com os experimentos E1 a E4, medindo com steady_clock e 5 sementes por tamanho, e o bench/graficos.py, que gera os gráficos de tempo e de razão tempo / f(n).
- Erro: o E1 otimizado em 2000 × 2000 tinha média de 24.925 ms e desvio de 45.940 ms, contra 3.886 ms no E2, que roda o mesmo Kruskal. Uma execução travou e a razão tempo / (n lg n) subia do nada no último ponto. O E1 ingênuo travava ao rodar com mais de 4 tamanhos.
- Solução: rodei o benchmark de novo e o desvio caiu para 135 ms. Pus os lados 50 e 70 no E1 ingênuo, para chegar a 6 tamanhos, e acrescentei o gráfico da razão tempo / n² do ingênuo.

## Sprint 4 · 10/12 a 14/12

### Kássio · 14/12

- Fiz: o gerador reprodutível em `gerador.hpp`/`.cpp` para os 5 formatos de entrada (`jogadores`, `eventos`, `moedas`, `itens` e `loja`) com o teste de ida e volta `teste_gerador.cpp` validando contra os leitores, a integração de E1 (`UnionFindIngenuo` × `UnionFindOtimizado`) e E2 (`Kruskal + BFS` × `DFS iterativa + BFS`) no `benchmark.cpp`, a partida simulada em `partida.hpp`/`.cpp` com Min-Heap de eventos invisíveis no mapa e `teste_partida.cpp`, além da correção de UTF-8 no console do Windows.
- Erro: no `benchmark.cpp`, gerar o labirinto fora do cronômetro deixava Kruskal e DFS de fora da medição e tamanhos altos no `UnionFindIngenuo` (O(V²) = O(L⁴)) travavam a execução; na partida simulada, uma `ARMADILHA` não consumida criava laço infinito ao devolver o jogador para a entrada; e os acentos saíam corrompidos no terminal do Windows.
- Solução: encapsulei `(lado, semente)` em `PedidoLabirinto` para cronometrar geração + BFS limitando `LADOS_UF_INGENUO` até 150, limpei a célula do evento após ativação na partida e configurei `SetConsoleOutputCP(CP_UTF8)` e `SetConsoleCP(CP_UTF8)` sob `#ifdef _WIN32` no `main.cpp`.

### Raimundo · 13 e 14/12

- Fiz: o README com a compilação e o jogo, o teste da DFS iterativa em 2000 × 2000, a entrada do RF6, dos leitores, do par mais próximo e do benchmark na `main`, a geração por Kruskal, a comparação Kruskal × DFS, a ordenação dos itens pelo mergesort e o desenho com as moedas de `moedas.txt` e os itens de `itens.txt` no menu, o ranking de `jogadores.txt` e a partida simulada com `eventos.txt` no menu, os comentários de invariante e de complexidade que faltavam no desenho, na DFS e no menu, e a retirada do que o enunciado não pede, como as citações no código, o `make clean` e as validações extras do menu.
- Erro: tirei o `-MMD -MP` e o `-include` dos `.d` do Makefile. Depois de mudar um `.hpp`, o `make` dizia que não havia nada a fazer, e o programa rodava com o código velho.
- Solução: o `-MMD -MP` e o `-include` dos `.d` voltaram, e o `make` recompila todo `.cpp` que inclui o `.hpp` alterado.

### Breno · 14/12

- Fiz: o E1 ingênuo com 7 tamanhos (100² a 600²), o E1 otimizado e o E2 de 100² a 2000², o novo benchmark.csv e os gráficos, os invariantes de laço em moedas.cpp e o rebase da branch na main.
- Erro: um arquivo `loja.txt` com troco 2147483647 derrubava o programa inteiro com `std::length_error`, porque o `trocoPD` pede um vetor de `valor + 1` posições e o `valor + 1` estoura o `int`, o mesmo acontecia em `moedas.txt`: com `1 2` e `2147483647 2147483647`, a soma da rota estourava o `int` e o programa respondia -2.
- Solução: o `lerLoja` passou a recusar, com número de linha, troco acima de 1.000.000. O `lerMoedas` passou a recusar moeda acima de `INT_MAX / (L + C - 1)`. Cada limite ganhou um arquivo malformado e um arquivo no limite, e os dois entraram nos testes.