# Projeto C: Gerador e Solucionador de Labirintos

Disciplina: Estrutura de Dados Avançada (EDA), Ciência da Computação, IFAM  
Equipe: Antônio Kássio, Breno Daniel, Raimundo Nonato  
Período: 23/11/2026 a 14/12/2026  
Repositório: <https://github.com/Raimundoivy/labirintos-eda>

## Modelagem

Um labirinto de $L \times C$ células é um grafo não dirigido $G = (V, E)$. A célula $(i, j)$, com $0 \le i < L$ e $0 \le j < C$, é o vértice $v = i \cdot C + j$, e o grafo tem $n = |V| = L \cdot C$ vértices. Há uma aresta $\{u, v\}$ quando $u$ e $v$ são vizinhas ao norte, ao sul, a leste ou a oeste e não há parede entre elas. O labirinto é perfeito quando $G$ é uma árvore, ou seja, um grafo conexo e sem ciclos. Uma árvore de $L \cdot C$ vértices tem $|E| = L \cdot C - 1$ passagens. Nesse caso, há um só caminho simples entre duas células quaisquer.

O grafo fica em `src/grafo.hpp` e `src/grafo.cpp`, em listas de adjacência guardadas num vetor só. O vetor `adj_` tem 4 inteiros por vértice, e o vetor `grau_` diz quantos deles estão em uso. Cada célula tem no máximo 4 vizinhas, então ler as vizinhas de uma célula custa $O(1)$. O grafo aceita até `MAX_VERTICES = 4'000'000` vértices, ou $2000 \times 2000$ células. A matriz de $(2L+1) \times (2C+1)$ caracteres (`#`, espaço, `E`, `S`, `.`, `$`, `*`) só serve para desenhar o labirinto e gravá-lo em arquivo.

## Decisões de implementação

A equipe escreveu `Grafo`, `Pilha<T>`, `Fila<T>`, `UnionFindIngenuo`, `UnionFindOtimizado`, `Heap<T, Comp>` e `mergesort`. O código não usa as partes da STL que o enunciado proíbe. Cada estrutura ou grupo de algoritmos tem um par `.hpp`/`.cpp`. Os *templates* (`Pilha<T>`, `Fila<T>`, `Heap<T, Comp>`, `mergesort` e `gerarKruskal`) ficam inteiros no `.hpp`. O `Makefile` compila tudo com `g++ -std=c++17 -Wall -Wextra -O2`. Com as opções `-MMD -MP`, o `make` compila de novo um arquivo quando um cabeçalho dele muda.

Toda geração usa só o `std::mt19937`, iniciado com a semente que o usuário digita. O Kruskal embaralha os pesos das paredes com o Fisher–Yates da equipe.

A mesma classe `Heap` serve ao `Ranking` e à partida simulada. No `Ranking`, ela é um heap de máximo por pontuação. Na partida, ela é um heap de mínimo dos eventos, por turno. Um vetor de posições diz onde cada jogador está no heap do `Ranking`. O heap chama uma função a cada troca, e essa função atualiza o vetor. Por isso, mudar uma pontuação custa $O(\lg n)$. No ranking completo, o `mergesort` estável põe em ordem de nome os jogadores com a mesma pontuação.

Os leitores conferem cabeçalhos, dimensões, caracteres e bordas de `#`. Eles também conferem se há um só `E` e um só `S`. Eles tiram o `\r` do fim das linhas gravadas no Windows. Um arquivo malformado é recusado com uma `ErroArquivo`, que diz a linha e o motivo. No labirinto $1 \times 1$, a entrada e a saída são a mesma célula. O programa grava essa célula como `E` e aceita `E` ou `S` na leitura. O menu só usa a DFS recursiva até `LIMITE_DFS_RECURSIVA = 100 * 100` células. Acima disso, o menu recusa a recursiva e pede a iterativa.

## Análise teórica

### Complexidade de cada RF

Nesta seção, $n = L \cdot C = |V|$ é o número de células, e a grade tem $|E| \le 2n - L - C = O(n)$ arestas. No ranking e na partida, $k$ é o número de jogadores ou de eventos. No troco, $m$ é o número de valores de moeda, e $V$ é o valor do troco. No par mais próximo e no `mergesort`, $p$ é o número de itens.

| RF | Operação | Tempo | Espaço | Justificativa |
| :----- | :--------------------- | :----------------: | :----------: | :----------------------------------------- |
| RF1 | Grafo, desenho, leitura e gravação | $\Theta(n)$ | $\Theta(n)$ | Aloca o bloco de $4n$ inteiros, lê ou grava a grade de $(2L+1)(2C+1)$ caracteres e insere cada aresta em $O(1)$. |
| RF2 | Kruskal com union-find otimizado | $\Theta(n \lg n)$ | $\Theta(n)$ | Gera e embaralha $O(n)$ paredes. O `mergesort`, em $\Theta(n \lg n)$, custa mais que as $O(n)$ operações `find` e `union`, que somam $O(n\,\alpha(n))$. |
| RF2 | Kruskal com union-find ingênuo (E1) | $O(n^2)$ | $\Theta(n)$ | Sem *rank* nem compressão, uma árvore pode chegar à altura $\Theta(n)$, e cada `findSet` custa $O(n)$. |
| RF3 | Geração por DFS recursiva e iterativa, verificação e comparação | $\Theta(n)$ | $\Theta(n)$ | A busca visita cada vértice uma vez e testa até 4 vizinhas em $O(1)$. A pilha e o vetor `visitado` têm tamanho $n$. |
| RF4 | BFS, caminho e célula mais distante | $\Theta(n)$ | $\Theta(n)$ | Cada célula entra e sai da `Fila` uma vez. Os vetores `dist` e `pred` ocupam $\Theta(n)$. |
| RF5 | Ranking (heap de máximo) e eventos (heap de mínimo) | $O(\lg k)$ por operação, $\Theta(k)$ na construção e $\Theta(k \lg k)$ na ordenação | $\Theta(k)$ | Inserir, extrair e alterar percorrem no máximo a altura $\lfloor \lg k \rfloor$. A construção de baixo para cima é linear. O `heapsort` e o desempate custam $\Theta(k \lg k)$. |
| RF6 | Rota de moedas, ingênua × PD | $O\left(\binom{L+C-2}{L-1}\right)$ × $\Theta(L \cdot C)$ | $O(L+C)$ × $\Theta(L \cdot C)$ | A ingênua percorre cada caminho de novo. A PD preenche a tabela $L \times C$ em $O(1)$ por célula e reconstrói a rota em $O(L+C)$. |
| RF6 | Troco mínimo, PD × guloso | $\Theta(m \cdot V)$ × $O(m \lg m)$ | $\Theta(V)$ × $\Theta(m)$ | A PD testa $m$ moedas para cada valor de 1 a $V$. O guloso ordena as moedas e faz uma passada. |
| RF7 | Par mais próximo, divisão e conquista × força bruta | $\Theta(p \lg p)$ × $\Theta(p^2)$ | $\Theta(p)$ × $O(1)$ extra | A divisão e conquista ordena antes por $x$ e $y$ com `mergesort` e combina em $\Theta(p)$. A força bruta testa $\binom{p}{2}$ pares. |
| RF8 | Mergesort genérico e estável | $\Theta(p \lg p)$ | $\Theta(p)$ | Divide ao meio em $\lg p$ níveis e intercala em tempo linear num vetor auxiliar. A condição `!comp(aux[j], aux[i])` mantém a ordem dos iguais. |
| RF9 | Modo benchmark | $\Theta(\text{execuções} \cdot \sum T_i)$ | Conforme $T_i$ | Roda 5 sementes por tamanho e calcula a média e o desvio. |

### Recorrência do par mais próximo

O algoritmo usa o `mergesort` para ordenar os $n$ pontos por $x$ no vetor $P_x$ e por $y$ no vetor $P_y$. Isso custa $\Theta(n \lg n)$. Cada chamada divide $P_x$ e $P_y$ em duas metades de $n/2$ pontos, em $\Theta(n)$, e resolve as duas metades. Seja $\delta = \min(\delta_E, \delta_D)$ a menor distância achada nas metades. A chamada monta em $\Theta(n)$ a faixa $F = \{p \in P_y : |p.x - x_{\text{meio}}| < \delta\}$, já ordenada por $y$, e compara os pares que cruzam a reta do meio. A recorrência do tempo é dada por

$$T(n) = 2T\!\left(\frac{n}{2}\right) + \Theta(n)$$

No Teorema Mestre, $a = 2$, $b = 2$ e $f(n) = \Theta(n)$. Então $n^{\log_b a} = n^{\log_2 2} = n$, e $f(n) = \Theta(n^{\log_b a})$. É o caso 2, e $T(n) = \Theta(n \lg n)$.

Seja $p$ um ponto da faixa. Seja $q$ um ponto de $F$ com $q.y \ge p.y$ e a menos de $\delta$ de $p$. Então $q$ fica num retângulo de largura $2\delta$ e de altura $\delta$. Esse retângulo é centrado em $x_{\text{meio}}$ e começa em $p.y$. Ele tem dois quadrados de lado $\delta$, um de cada lado da reta. Dois pontos do mesmo lado estão a pelo menos $\delta$ um do outro, então cada quadrado tem no máximo 4 pontos, um em cada canto. Um desses pontos é $p$, e sobram no máximo 7 pontos para comparar. O laço para quando $q.y - p.y \ge \delta$. Por isso, juntar as duas metades custa $\Theta(n)$.

### Labirintos perfeitos

Um grafo não dirigido conexo com $|E| = |V| - 1$ arestas é uma árvore. Então basta provar que cada gerador deixa o grafo conexo e com $L \cdot C - 1$ passagens.

No `gerarKruskal`, o grafo começa com $n$ componentes de uma célula e nenhuma aresta. O laço percorre as paredes internas e só insere a aresta $\{u, v\}$ quando `findSet(u) != findSet(v)`. O invariante do laço diz que, depois de $k$ arestas, o grafo não tem ciclo e tem $n - k$ componentes. Ligar duas componentes diferentes não cria ciclo e diminui em um o número de componentes. A grade é conexa, então o laço chega a uma componente só depois de $n - 1$ arestas, e para aí. No fim, $G$ é conexo e tem $L \cdot C - 1$ arestas.

No `gerarDfsRecursiva` e no `gerarDfsIterativa`, a busca começa na entrada. Ela marca a entrada como visitada, e o grafo tem um vértice e nenhuma aresta. Ela só abre a aresta $\{v, w\}$ quando $w$ é uma vizinha de $v$ ainda não visitada, e marca $w$ na hora. O invariante da busca diz que os $k$ vértices visitados formam uma árvore com $k - 1$ arestas. Ligar um vértice novo a um vértice da árvore mantém o grafo conexo e não fecha ciclo. A busca só volta de $v$ quando todas as vizinhas de $v$ já foram visitadas. Como a grade é conexa, a busca visita os $n$ vértices e termina com $G$ conexo e $L \cdot C - 1$ passagens.

### Pilha da DFS recursiva e da iterativa

Na DFS recursiva, cada célula nova é uma chamada a mais. Cada chamada ocupa um quadro na pilha de chamadas do programa, com o endereço de retorno, os parâmetros e as variáveis locais. No pior caso, o sorteio cava um corredor só, sem ramos, que passa por todas as células. Então a profundidade máxima da recursão é $L \cdot C$. Num labirinto de $2000 \times 2000$, são $4 \cdot 10^6$ chamadas. Com quadros de 48 a 64 bytes, a pilha precisaria de 192 MB a 256 MB. Neste computador, o limite da pilha é de 8 MB (`ulimit -s` dá 8192), e o programa termina com falha de segmentação.

A DFS iterativa guarda o caminho na `Pilha<int>` da equipe. Essa pilha fica na memória alocada dinamicamente e cresce até o limite de memória do sistema. Ela guarda um `int` de 4 bytes por célula do caminho. No pior caso, com $4 \cdot 10^6$ células, isso dá cerca de 16 MB, e a pilha não estoura.

### Troco guloso e PD

O guloso pega sempre a maior moeda $c \le V$ e passa a resolver $V - c$. Ele falha em alguns sistemas de moedas, porque neles a melhor escolha em cada passo não leva ao menor total. No contraexemplo dos testes da equipe, com as moedas $\{1, 3, 4\}$ e $V = 6$, o guloso pega $4 + 1 + 1$, 3 moedas, e o ótimo é $3 + 3$, 2 moedas. No mesmo teste, com $\{1, 5, 10, 25\}$ e $V = 37$, os dois acham 4 moedas.

A PD não falha porque o troco tem subestrutura ótima. Se a solução ótima de $v > 0$ usa uma moeda $c_i \le v$, as outras moedas formam uma solução ótima de $v - c_i$. Se houvesse uma solução menor para $v - c_i$, essa solução mais $c_i$ daria uma solução menor para $v$, o que contradiz a hipótese. Daí vem a recorrência dada por

$$dp[0] = 0, \qquad dp[v] = 1 + \min_{\substack{c_i \in M \\ c_i \le v}} dp[v - c_i]$$

A PD calcula `dp[v]` para $v = 1, \dots, V$, do menor valor para o maior. Em cada valor, ela testa todas as primeiras moedas possíveis sobre subproblemas já resolvidos. Então `dp[V]` é o menor número de moedas, ou $\infty$ quando o troco é impossível.

## Gráficos e discussão

A opção 11 do menu roda os experimentos. O `Makefile` compila o programa com `g++ -std=c++17 -Wall -Wextra -O2`, e o benchmark mede o tempo com `std::chrono::steady_clock`. Cada ponto é a média de 5 execuções, com as sementes `0` a `4`, e a tabela traz também o desvio-padrão amostral. Os valores estão em `bench/benchmark.csv`, e o `bench/graficos.py` desenha os gráficos. Os tempos estão em ms, e $\lg$ é o logaritmo na base 2.

### E1: union-find ingênuo × com rank e compressão de caminho

| $n = L \cdot C$ | Ingênuo (ms) | $t / n^2$ | Otimizado (ms) | $t / (n \lg n)$ |
| -------------------: | -----------------------------: | ----------------------: | -------------------------: | ----------------------: |
| 10.000 ($100^2$) | $8{,}096 \pm 0{,}978$ | $8{,}10 \times 10^{-8}$ | $2{,}007 \pm 0{,}212$ | $1{,}51 \times 10^{-5}$ |
| 19.600 ($140^2$) | $31{,}773 \pm 2{,}428$ | $8{,}27 \times 10^{-8}$ |  |  |
| 32.400 ($180^2$) | $129{,}846 \pm 11{,}338$ | $1{,}24 \times 10^{-7}$ | $6{,}380 \pm 0{,}263$ | $1{,}31 \times 10^{-5}$ |
| 62.500 ($250^2$) | $597{,}819 \pm 40{,}623$ | $1{,}53 \times 10^{-7}$ |  |  |
| 108.900 ($330^2$) | $2.086{,}064 \pm 87{,}831$ | $1{,}76 \times 10^{-7}$ | $24{,}449 \pm 0{,}331$ | $1{,}34 \times 10^{-5}$ |
| 202.500 ($450^2$) | $9.142{,}543 \pm 209{,}475$ | $2{,}23 \times 10^{-7}$ |  |  |
| 360.000 ($600^2$) | $32.004{,}100 \pm 1.353{,}026$ | $2{,}47 \times 10^{-7}$ | $95{,}141 \pm 3{,}227$ | $1{,}43 \times 10^{-5}$ |
| 1.210.000 ($1100^2$) |  |  | $392{,}002 \pm 3{,}385$ | $1{,}60 \times 10^{-5}$ |
| 4.000.000 ($2000^2$) |  |  | $1.698{,}804 \pm 63{,}653$ | $1{,}94 \times 10^{-5}$ |

![Tempo do E1](bench/e1_tempo.png){width=49%} ![Razões do E1](bench/e1_razao_comparacao.png){width=49%}

Em $n = 360.000$ ($600^2$), a versão otimizada leva $95{,}1\text{ ms}$, e a ingênua leva $32{,}0\text{ s}$. A otimizada é 336 vezes mais rápida. A diferença cresce com $n$, como o enunciado prevê. A série ingênua para em $600^2$. Pela razão medida em $600^2$, uma execução em $1100^2$ levaria cerca de 6 minutos. Uma execução em $2000^2$ levaria cerca de 66 minutos, e o benchmark faz 5 execuções por tamanho. A razão $t/n^2$ do ingênuo triplica, de $8{,}1 \times 10^{-8}$ para $2{,}5 \times 10^{-7}\text{ ms}$. Sem *rank* nem compressão, cada `findSet` percorre cadeias longas do vetor `representante`. Essas cadeias passam por posições espalhadas do vetor. Quanto maior $n$, mais desses acessos não acham o dado na cache. Na versão otimizada, $t/(n \lg n)$ fica entre $1{,}31$ e $1{,}51 \times 10^{-5}\text{ ms}$ até $n = 360.000$. O `mergesort` das paredes domina o tempo, porque `find` e `union` custam $O(\alpha(n))$. Em $4 \cdot 10^6$ células, a razão sobe para $1{,}94 \times 10^{-5}\text{ ms}$. A causa provável são os vetores de cerca de 8 milhões de paredes, que não cabem na cache.

### E2: Kruskal × DFS iterativa, com BFS

| $n = L \cdot C$ | Kruskal + BFS (ms) | $t / (n \lg n)$ | DFS iterativa + BFS (ms) | $t / n$ |
| -------------------: | ------------------------: | ----------------------: | -----------------------: | ----------------------: |
| 10.000 ($100^2$) | $2{,}240 \pm 0{,}334$ | $1{,}69 \times 10^{-5}$ | $0{,}819 \pm 1{,}006$ | $8{,}19 \times 10^{-5}$ |
| 32.400 ($180^2$) | $7{,}421 \pm 0{,}058$ | $1{,}53 \times 10^{-5}$ | $1{,}439 \pm 0{,}243$ | $4{,}44 \times 10^{-5}$ |
| 108.900 ($330^2$) | $27{,}102 \pm 0{,}363$ | $1{,}49 \times 10^{-5}$ | $4{,}281 \pm 0{,}101$ | $3{,}93 \times 10^{-5}$ |
| 360.000 ($600^2$) | $99{,}991 \pm 0{,}964$ | $1{,}51 \times 10^{-5}$ | $14{,}710 \pm 0{,}424$ | $4{,}09 \times 10^{-5}$ |
| 1.210.000 ($1100^2$) | $418{,}123 \pm 4{,}906$ | $1{,}71 \times 10^{-5}$ | $51{,}715 \pm 1{,}037$ | $4{,}27 \times 10^{-5}$ |
| 4.000.000 ($2000^2$) | $1.699{,}733 \pm 9{,}582$ | $1{,}94 \times 10^{-5}$ | $179{,}031 \pm 4{,}845$ | $4{,}48 \times 10^{-5}$ |

![Tempo do E2](bench/e2_tempo.png){width=49%} ![Razões do E2](bench/e2_razao.png){width=49%}

Em $4 \cdot 10^6$ células, `DFS iterativa + BFS` leva $179\text{ ms}$, e `Kruskal + BFS` leva $1{,}70\text{ s}$. A DFS é 9,5 vezes mais rápida. De $n = 108.900$ até $4 \cdot 10^6$, $n$ cresce 37 vezes. Nesse intervalo, a razão $t/n$ da `DFS + BFS` fica entre $3{,}9$ e $4{,}5 \times 10^{-5}\text{ ms}$. Essa razão quase constante concorda com $\Theta(n)$. O primeiro ponto é ruído, porque o desvio ($1{,}006\text{ ms}$) é maior que a média ($0{,}819\text{ ms}$). O fator $\lg n$ do Kruskal vem do `mergesort` das cerca de $2n$ paredes. O *union-find* com *rank* e compressão e a BFS são quase lineares. Entre $10^4$ e $4 \cdot 10^6$, $\lg n$ só vai de 13,3 a 21,9. Por isso, o Kruskal também fica perto de linear. A razão $t/(n \lg n)$ do Kruskal fica entre $1{,}49$ e $1{,}94 \times 10^{-5}\text{ ms}$. A opção 13 do menu compara a forma dos labirintos, com $300 \times 300$ células e 5 sementes. No Kruskal, o caminho médio de E a S tem 1.498,8 passos, e o labirinto tem 27.582 becos sem saída. Na DFS, o caminho tem 19.916 passos, e há 9.010,6 becos. A DFS cava corredores longos, e o Kruskal faz mais ramos.

### E3: rota de moedas ingênua × PD

| Grade | $n = L^2$ | Ingênua (ms) | $t / \binom{2L-2}{L-1}$ | PD (ms) | $t / n$ |
| :----------------: | --------: | -------------------------: | ----------------------: | ------------------------: | ----------------------: |
| $2 \times 2$ | 4 | $0{,}00132 \pm 0{,}00278$ | $6{,}60 \times 10^{-4}$ |  |  |
| $3 \times 3$ | 9 | $0{,}00010 \pm 0{,}00007$ | $1{,}67 \times 10^{-5}$ |  |  |
| $4 \times 4$ | 16 | $0{,}00022 \pm 0{,}00005$ | $1{,}10 \times 10^{-5}$ |  |  |
| $6 \times 6$ | 36 | $0{,}00222 \pm 0{,}00016$ | $8{,}81 \times 10^{-6}$ |  |  |
| $8 \times 8$ | 64 | $0{,}02976 \pm 0{,}00031$ | $8{,}67 \times 10^{-6}$ |  |  |
| $11 \times 11$ | 121 | $1{,}744 \pm 0{,}163$ | $9{,}44 \times 10^{-6}$ |  |  |
| $16 \times 16$ | 256 | $1.517{,}730 \pm 14{,}290$ | $9{,}78 \times 10^{-6}$ | $0{,}00352 \pm 0{,}00396$ | $1{,}38 \times 10^{-5}$ |
| $32 \times 32$ | 1.024 |  |  | $0{,}00506 \pm 0{,}00216$ | $4{,}94 \times 10^{-6}$ |
| $64 \times 64$ | 4.096 |  |  | $0{,}01246 \pm 0{,}00303$ | $3{,}04 \times 10^{-6}$ |
| $128 \times 128$ | 16.384 |  |  | $0{,}0765 \pm 0{,}0247$ | $4{,}67 \times 10^{-6}$ |
| $256 \times 256$ | 65.536 |  |  | $0{,}2423 \pm 0{,}0143$ | $3{,}70 \times 10^{-6}$ |
| $512 \times 512$ | 262.144 |  |  | $0{,}8909 \pm 0{,}1274$ | $3{,}40 \times 10^{-6}$ |
| $1024 \times 1024$ | 1.048.576 |  |  | $3{,}505 \pm 0{,}351$ | $3{,}34 \times 10^{-6}$ |
| $2048 \times 2048$ | 4.194.304 |  |  | $15{,}272 \pm 0{,}781$ | $3{,}64 \times 10^{-6}$ |

![Tempo do E3](bench/e3_tempo.png){width=32%} ![Razão da ingênua](bench/e3_razao_ingenua.png){width=32%} ![Razão da PD](bench/e3_razao_pd.png){width=32%}

Em $16 \times 16$, a recursão ingênua percorre $\binom{30}{15} = 155.117.520$ caminhos e gasta $1{,}52\text{ s}$. A PD resolve a mesma grade em $0{,}0035\text{ ms}$. Em $2048 \times 2048$, com $4{,}19 \times 10^6$ células, a PD leva $15{,}3\text{ ms}$. Até $4 \times 4$, o tempo da ingênua é da ordem de $10^{-4}\text{ ms}$, perto da resolução do relógio. Em $2 \times 2$, o desvio passa da média. A partir de $6 \times 6$, a razão $t / \binom{2L-2}{L-1}$ fica entre $8{,}7$ e $9{,}8 \times 10^{-6}\text{ ms}$ por caminho. Essa razão quase constante concorda com o crescimento exponencial. Na PD, o ponto de $16 \times 16$ também é ruído, porque o desvio é maior que a média. A partir de $32 \times 32$, $t/(L \cdot C)$ fica entre $3{,}0$ e $4{,}9 \times 10^{-6}\text{ ms}$ por célula. Esse resultado concorda com $\Theta(L \cdot C)$.

### E4: par mais próximo, força bruta × divisão e conquista

| $n$ (itens) | Força bruta (ms) | $t / n^2$ | Divisão e conquista (ms) | $t / (n \lg n)$ |
| ----------: | ----------------------: | ----------------------: | -----------------------: | ----------------------: |
| 500 | $0{,}553 \pm 0{,}013$ | $2{,}21 \times 10^{-6}$ | $0{,}112 \pm 0{,}005$ | $2{,}49 \times 10^{-5}$ |
| 1.000 | $2{,}263 \pm 0{,}185$ | $2{,}26 \times 10^{-6}$ | $0{,}236 \pm 0{,}006$ | $2{,}37 \times 10^{-5}$ |
| 2.000 | $9{,}460 \pm 0{,}877$ | $2{,}37 \times 10^{-6}$ | $0{,}513 \pm 0{,}018$ | $2{,}34 \times 10^{-5}$ |
| 4.000 | $36{,}163 \pm 0{,}564$ | $2{,}26 \times 10^{-6}$ | $1{,}103 \pm 0{,}036$ | $2{,}31 \times 10^{-5}$ |
| 8.000 | $145{,}670 \pm 2{,}132$ | $2{,}28 \times 10^{-6}$ | $2{,}449 \pm 0{,}083$ | $2{,}36 \times 10^{-5}$ |
| 16.000 | $575{,}563 \pm 4{,}159$ | $2{,}25 \times 10^{-6}$ | $5{,}498 \pm 0{,}375$ | $2{,}46 \times 10^{-5}$ |
| 32.000 |  |  | $11{,}565 \pm 0{,}254$ | $2{,}42 \times 10^{-5}$ |
| 64.000 |  |  | $23{,}774 \pm 0{,}646$ | $2{,}33 \times 10^{-5}$ |
| 128.000 |  |  | $53{,}484 \pm 1{,}388$ | $2{,}46 \times 10^{-5}$ |
| 256.000 |  |  | $117{,}088 \pm 2{,}649$ | $2{,}55 \times 10^{-5}$ |
| 512.000 |  |  | $267{,}933 \pm 4{,}612$ | $2{,}76 \times 10^{-5}$ |
| 1.024.000 |  |  | $628{,}645 \pm 6{,}272$ | $3{,}08 \times 10^{-5}$ |

![Tempo do E4](bench/e4_tempo.png){width=32%} ![Razão da força bruta](bench/e4_razao_fb.png){width=32%} ![Razão da divisão e conquista](bench/e4_razao_dc.png){width=32%}

Na força bruta, cada vez que $n$ dobra, o tempo fica cerca de 4 vezes maior. A razão $t/n^2$ fica entre $2{,}21$ e $2{,}37 \times 10^{-6}\text{ ms}$. Em $n = 16.000$, a divisão e conquista é 105 vezes mais rápida, com $5{,}50\text{ ms}$ contra $575{,}6\text{ ms}$. Ela processa $1.024.000$ itens em $0{,}63\text{ s}$. Pela razão medida, a força bruta levaria cerca de 39 minutos com esses itens. A razão $t/(n \lg n)$ fica entre $2{,}31$ e $2{,}55 \times 10^{-5}\text{ ms}$ até $n = 256.000$, como o Teorema Mestre prevê. Em $1{,}024 \times 10^6$ itens, a razão sobe para $3{,}08 \times 10^{-5}\text{ ms}$. A causa provável são os vetores auxiliares `porX_`, `porY_` e `aux_`, que deixam de caber na cache.

## Quem fez o quê

| Integrante | Requisitos | Módulos | Outras tarefas |
| :------------- | :------------ | :------------------------------------ | :------------------------------------ |
| Raimundo Nonato | RF1, RF3, RF4 | `grafo`, `desenho`, `labirinto`, `geracao_dfs` (recursiva e iterativa), `verificacao`, `bfs`, `comparacao` (Kruskal × DFS) | Estrutura do repositório, `Makefile`, leitura, gravação e casos-limite de `labirinto.txt`, menu interativo (`main.cpp`) e `README.md` |
| Antônio Kássio | RF2, RF5 | `union_find` (ingênuo e otimizado com *rank* e compressão de caminho), `kruskal` (com Fisher-Yates), `heap` genérico (de máximo e de mínimo), `ranking`, `partida` (simulação por turnos) | Leitores de `jogadores.txt` e `eventos.txt`, `gerador.cpp`, E1 e E2 no benchmark, proposta de 1 página e consolidação do relatório |
| Breno Daniel | RF6, RF7, RF8, RF9 | `moedas` (rota ingênua e por PD, troco por PD e guloso), `par_mais_proximo` (divisão e conquista e força bruta), `mergesort` genérico e estável, `fila` e `pilha` | Leitores de `moedas.txt`, `loja.txt` e `itens.txt`, benchmark (`benchmark.cpp` e `benchmark.hpp`), `bench/benchmark.csv`, `bench/graficos.py` e testes |
