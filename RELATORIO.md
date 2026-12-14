# Relatório Técnico — Projeto C: Gerador e Solucionador de Labirintos

**Disciplina:** Estrutura de Dados Avançada (EDA) — Ciência da Computação, IFAM  
**Equipe:** Antônio Kássio, Breno Daniel, Raimundo Nonato  
**Período:** 23/11/2026 a 14/12/2026  
**Repositório:** `[https://github.com/Raimundoivy/labirintos-eda]`

---

## 1. Modelagem e Decisões de Implementação

### 1.1 Modelagem do Labirinto como Grafo

Um labirinto de dimensões $L \times C$ é modelado como um grafo não-direcionado $G = (V, E)$, no qual cada célula $(i, j)$ ($0 \le i < L$, $0 \le j < C$) corresponde ao vértice $v = i \cdot C + j$, totalizando $n = |V| = L \cdot C$ vértices. Existe uma aresta $\{u, v\} \in E$ se, e somente se, $u$ e $v$ forem vizinhos ortogonais (norte, sul, leste, oeste) sem parede divisória. Um labirinto é dito **perfeito** quando $G$ é uma árvore — isto é, conexo e acíclico, com exatamente $|E| = L \cdot C - 1$ passagens, garantindo um único caminho simples entre quaisquer duas células.

Para a representação em memória em `src/grafo.hpp` e `src/grafo.cpp`, optou-se por listas de adjacência em **bloco contíguo fixo** de 4 inteiros por vértice (`std::vector<int> adj_` de tamanho $4 \cdot |V|$ acompanhado de `std::vector<unsigned char> grau_`), evitando a fragmentação e a sobrecarga de ponteiros de `std::vector<std::vector<int>>`. Como cada célula tem grau máximo 4, o acesso aos vizinhos é feito em $O(1)$ com alta localidade de cache, comportando até `MAX_VERTICES = 4'000'000` ($2000 \times 2000$ células). A matriz ASCII de $(2L+1) \times (2C+1)$ caracteres (`#`, espaço, `E`, `S`, `.`, `$`, `*`) é materializada exclusivamente para desenho em terminal e serialização em arquivo.

### 1.2 Principais Decisões de Implementação

* **Estruturas próprias sem STL proibida:** `Grafo`, `Pilha<T>`, `Fila<T>`, `UnionFindIngenuo`, `UnionFindOtimizado`, `Heap<T, Compare, Observador>` e `mergesort` foram implementados integralmente em pares `.hpp`/`.cpp` compilados com `g++ -std=c++17 -Wall -Wextra -O2` via `Makefile` com rastreamento automático de dependências (`-MMD -MP`).
* **Reprodutibilidade e aleatoriedade:** toda geração utiliza exclusivamente `std::mt19937` inicializado por semente explícita do usuário; o embaralhamento de pesos das paredes no Kruskal emprega Fisher-Yates escrito pela equipe.
* **Heap genérica com observador:** a mesma classe `Heap` atende como *Max-Heap* no `Ranking` (com atualização de pontuação em $O(\lg n)$ via vetor auxiliar de posições mantido por uma lambda observadora `[this]` a cada troca interna e desempate estável pelo `mergesort`) e como *Min-Heap* de eventos ordenados por turno na partida simulada.
* **Robustez de entrada e casos-limite:** os leitores validam cabeçalhos, dimensões, caracteres permitidos, bordas de `#`, unicidade de `E` e `S`, removem `\r` de finais de linha Windows (CRLF) e recusam arquivos malformados via `ErroArquivo` indicando linha e motivo. No caso-limite $1 \times 1$, entrada e saída coincidem na mesma célula (gravada como `E` e aceita com `E` ou `S`). A DFS recursiva é restringida no menu a `LIMITE_DFS_RECURSIVA = 100 * 100` células, delegando grades maiores à DFS iterativa.

---

## 2. Análise Teórica

### 2.1 Complexidade de Tempo e Espaço por Requisito Funcional

Seja $n = L \cdot C = |V|$ o número de células do labirinto (com $|E| \le 2n - L - C = O(n)$ na grade). Para os demais módulos, $k$ denota o número de jogadores/eventos, $m$ o número de denominações de moedas, $V$ o valor do troco e $p$ o número de itens.

| RF | Módulo / Operação | Tempo | Espaço | Justificativa resumida |
| :--- | :--- | :---: | :---: | :--- |
| **RF1** | Grafo, desenho ASCII, carga/gravação | $\Theta(n)$ | $\Theta(n)$ | Alocação do bloco $4n$, leitura/escrita da grade $(2L+1)(2C+1)$ e inserção de aresta em $O(1)$. |
| **RF2** | Kruskal (UF otimizado) | $\Theta(n \lg n)$ | $\Theta(n)$ | $O(n)$ paredes geradas e embaralhadas; `mergesort` em $\Theta(n \lg n)$ domina as $O(n)$ operações `find`/`union` em $O(n\,\alpha(n))$. |
| **RF2** | Kruskal (UF ingênuo, E1) | $O(n^2)$ | $\Theta(n)$ | Sem *rank* nem compressão, árvores degeneram até altura $\Theta(n)$, levando cada `findSet` a $O(n)$. |
| **RF3** | Geração DFS (rec./iter.), verificação e comparação | $\Theta(n)$ | $\Theta(n)$ | Cada vértice é visitado uma vez e até 4 vizinhos são testados em $O(1)$; pilha e vetor `visitado` têm tamanho $n$. |
| **RF4** | BFS, reconstrução e célula mais distante | $\Theta(n)$ | $\Theta(n)$ | Cada célula entra e sai da `Fila` própria uma vez; `dist` e `pred` ocupam $\Theta(n)$. |
| **RF5** | Ranking (Max-Heap) e Eventos (Min-Heap) | $O(\lg k)$ por op.; $\Theta(k)$ `build`; $\Theta(k \lg k)$ ordenação | $\Theta(k)$ | Inserção, extração e alteração ajustam a altura $\lfloor \lg k \rfloor$; construção *bottom-up* é linear; `heapsort`/desempate custam $\Theta(k \lg k)$. |
| **RF6** | Rota de moedas: ingênua vs. PD | $O\left(\binom{L+C-2}{L-1}\right)$ vs. $\Theta(L \cdot C)$ | $O(L+C)$ vs. $\Theta(L \cdot C)$ | Ingênua reexplora cada caminho; PD preenche tabela $L \times C$ em $O(1)$ por célula e reconstrói em $O(L+C)$. |
| **RF6** | Troco mínimo: PD vs. Guloso | $\Theta(m \cdot V)$ vs. $O(m \lg m + m)$ | $\Theta(V)$ vs. $\Theta(m)$ | PD avalia $m$ moedas para cada valor $1..V$; guloso ordena denominações e faz uma varredura. |
| **RF7** | Par mais próximo: D&C vs. Força Bruta | $\Theta(p \lg p)$ vs. $\Theta(p^2)$ | $\Theta(p)$ vs. $O(1)$ aux. | D&C pré-ordena por $x$ e $y$ com `mergesort` e combina em $\Theta(p)$; força bruta testa $\binom{p}{2}$ pares. |
| **RF8** | Mergesort genérico e estável | $\Theta(p \lg p)$ | $\Theta(p)$ | Divisão ao meio em $\lg p$ níveis com intercalação linear em vetor auxiliar; estabilidade via `!comp(aux[j], aux[i])`. |
| **RF9** | Modo benchmark | $\Theta(\text{execuções} \cdot \sum T_i)$ | Conforme $T_i$ | Repete 5 sementes por tamanho e resume média/desvio em $\Theta(5)$. |

### 2.2 Recorrência do Par Mais Próximo e Constante da Faixa Central

O algoritmo pré-ordena os $n$ pontos em dois vetores ($P_x$ por $x$ e $P_y$ por $y$) em $\Theta(n \lg n)$ usando `mergesort`. Em cada passo recursivo, divide $P_x$ e $P_y$ em duas metades de tamanho $n/2$ em tempo $\Theta(n)$, resolve recursivamente ambos os lados obtendo $\delta = \min(\delta_E, \delta_D)$, constrói em $\Theta(n)$ a faixa central $F = \{p \in P_y : |p.x - x_{\text{meio}}| < \delta\}$ (já ordenada por $y$) e verifica pares que cruzam a linha divisória. A recorrência resultante é:

$$T(n) = 2T\!\left(\frac{n}{2}\right) + \Theta(n)$$

Pelo **Teorema Mestre** ($a = 2$, $b = 2$, $f(n) = \Theta(n)$), temos $n^{\log_b a} = n^{\log_2 2} = n^1$. Como $f(n) = \Theta(n^{\log_b a})$ (**Caso 2**), conclui-se que $T(n) = \Theta(n \lg n)$.

**Por que bastam comparações constantes na faixa central:** para qualquer ponto $p \in F$, qualquer ponto $q \in F$ com $q.y \ge p.y$ capaz de ter distância menor que $\delta$ precisa cair dentro do retângulo de largura $2\delta$ (centrado em $x_{\text{meio}}$) e altura $\delta$ acima de $p.y$. Particionando esse retângulo em **8 quadrados** de lado $\frac{\delta}{2} \times \frac{\delta}{2}$ (4 à esquerda e 4 à direita de $x_{\text{meio}}$), a diagonal máxima de cada quadrado é $\frac{\delta}{2}\sqrt{2} \approx 0{,}707\delta < \delta$. Como todos os pontos de um mesmo lado da linha divisória estão a distância $\ge \delta$ entre si, cada quadrado contém **no máximo 1 ponto**. Logo, existem no máximo 8 pontos em todo o retângulo (incluindo o próprio $p$), bastando testar **no máximo 7 pontos seguintes** em $F$ — interrompendo o laço assim que $q.y - p.y \ge \delta$. Assim, a etapa de combinação permanece $\Theta(n)$.

### 2.3 Prova de Corretude dos Geradores de Labirintos Perfeitos

Um grafo não-direcionado $G = (V, E)$ com $|V| = n = L \cdot C$ vértices é uma árvore (labirinto perfeito) se, e somente se, é **conexo** e possui **$|E| = n - 1$ arestas**.

* **Kruskal randomizado (`gerarKruskal`):** inicia com $n$ componentes conexas unitárias ($0$ arestas). Percorrendo as paredes internas da grade (grafo conexo), uma aresta $\{u, v\}$ só é inserida quando `findSet(u) != findSet(v)`. **Invariante:** após $k$ arestas inseridas, o grafo é acíclico e possui exatamente $n - k$ componentes conexas (unir componentes distintas nunca cria ciclo e reduz o número de componentes em 1). Como a grade subjacente é conexa, o algoritmo alcança $1$ única componente após exatamente $k = n - 1$ paredes derrubadas (onde inclusive interrompe o laço). Logo, $G$ é conexo com $L \cdot C - 1$ arestas — uma árvore.
* **DFS aleatória (`gerarDfsRecursiva` e `gerarDfsIterativa`):** inicia na entrada marcando-a como visitada ($1$ vértice, $0$ arestas). Uma aresta $\{v, w\}$ só é aberta quando $w$ é uma vizinha **ainda não visitada** de $v$, imediatamente marcada como visitada. **Invariante:** o subgrafo induzido pelos $k$ vértices visitados é sempre uma árvore com $k - 1$ arestas (conectar um vértice inédito a um vértice já alcançável preserva a conexidade e não pode fechar ciclos). Como a grade é conexa e o algoritmo só faz *backtracking* quando todas as vizinhas de $v$ já foram visitadas, todos os $n$ vértices são alcançados, encerrando com $G$ conexo e exatamente $L \cdot C - 1$ passagens.

### 2.4 Estouro de Pilha na DFS Recursiva × DFS Iterativa

Na DFS recursiva, cada transição para uma célula não visitada empilha um novo *stack frame* na pilha de chamadas do sistema operacional (*call stack*), guardando endereço de retorno, parâmetros e variáveis locais. No **pior caso**, o sorteio cava um único corredor longo sem ramificações (um caminho hamiltoniano em espiral ou "serpente"), alcançando **profundidade máxima de recursão igual a $L \cdot C$**. Em um labirinto $2000 \times 2000$ ($n = 4 \cdot 10^6$ células), mesmo um *frame* modesto de 48 a 64 bytes exigiria entre **192 MB e 256 MB** de *call stack*, estourando o limite padrão de ~8 MB do Linux (ou ~1–2 MB no Windows) e causando *segmentation fault*.

A **DFS iterativa** elimina o problema usando a `Pilha<int>` própria alocada dinamicamente na **memória *heap*** (RAM), que cresce até o limite de memória do sistema e armazena apenas um `int` (4 bytes) por vértice ativo — no pior caso de $4 \cdot 10^6$ células, cerca de 16 MB, executando sem risco de estouro.

### 2.5 Falha do Troco Guloso e Corretude da Programação Dinâmica

A estratégia **gulosa** escolhe sempre a maior moeda $c \le V$, reduzindo o problema para $V - c$. Ela falha porque sistemas arbitrários de moedas **não satisfazem a propriedade da escolha gulosa**: uma escolha localmente ótima pode impedir uma combinação globalmente menor. No contraexemplo testado pela equipe — sistema $\{1, 3, 4\}$ e valor $V = 6$ — o guloso escolhe $4$ e completa com $1 + 1$ (**3 moedas**), enquanto a solução ótima é $3 + 3$ (**2 moedas**). Em sistemas canônicos como $\{1, 5, 10, 25\}$, a escolha gulosa coincide com o ótimo.

A **Programação Dinâmica** nunca falha porque o problema do troco sempre exibe **subestrutura ótima**: se uma solução ótima para o valor $v > 0$ contém uma moeda $c_i \le v$, então as moedas restantes formam necessariamente uma solução ótima para $v - c_i$ (caso contrário, substituir essa parte por uma solução menor melhoraria o ótimo de $v$, contradição). Isso fundamenta a recorrência:

$$dp[0] = 0, \qquad dp[v] = 1 + \min_{\substack{c_i \in M \\ c_i \le v}} dp[v - c_i]$$

Calculando `dp[v]` para todo $v = 1, \dots, V$ de forma *bottom-up*, a PD avalia todas as primeiras escolhas possíveis sobre subproblemas ótimos já resolvidos, garantindo a quantidade mínima exata (ou indicando impossibilidade quando $dp[V] = \infty$).

---

## 3. Benchmarks, Gráficos e Discussão

Os experimentos foram executados com `g++ -std=c++17 -Wall -Wextra -O2` e cronometrados via `std::chrono::steady_clock`. Cada ponto representa a **média e o desvio-padrão amostral de 5 execuções** com sementes distintas (`0` a `4`), gravados em `bench/benchmark.csv` e plotados por `bench/graficos.py`.

### 3.1 Experimento E1 — Kruskal: Union-Find Ingênuo × Rank + Path Compression

| $n = L \cdot C$ | UF Ingênuo: Média ± Desvio (ms) | Razão $t / n^2$ (ms) | UF Otimizado: Média ± Desvio (ms) | Razão $t / (n \lg n)$ (ms) |
| ---: | ---: | ---: | ---: | ---: |
| 2.500 ($50^2$) | $1{,}790 \pm 0{,}321$ | $2{,}86 \times 10^{-7}$ | — | — |
| 4.900 ($70^2$) | $2{,}960 \pm 0{,}850$ | $1{,}23 \times 10^{-7}$ | — | — |
| 10.000 ($100^2$) | $8{,}192 \pm 0{,}951$ | $8{,}19 \times 10^{-8}$ | $1{,}851 \pm 0{,}127$ | $1{,}39 \times 10^{-5}$ |
| 32.400 ($180^2$) | $164{,}407 \pm 38{,}099$ | $1{,}57 \times 10^{-7}$ | $6{,}528 \pm 0{,}092$ | $1{,}34 \times 10^{-5}$ |
| 108.900 ($330^2$) | $2.250{,}738 \pm 267{,}064$ | $1{,}90 \times 10^{-7}$ | $24{,}711 \pm 1{,}024$ | $1{,}36 \times 10^{-5}$ |
| 360.000 ($600^2$) | $34.627{,}842 \pm 1.250{,}945$ | $2{,}67 \times 10^{-7}$ | $98{,}251 \pm 4{,}347$ | $1{,}48 \times 10^{-5}$ |
| 1.210.000 ($1100^2$) | — *(> 300 s/exec.)* | — | $466{,}734 \pm 44{,}888$ | $1{,}91 \times 10^{-5}$ |
| 4.000.000 ($2000^2$) | — | — | $2.067{,}285 \pm 437{,}589$ | $2{,}36 \times 10^{-5}$ |

**Discussão:** em $n = 360.000$ ($600^2$), a versão otimizada é **352 vezes mais rápida** ($98{,}25\text{ ms}$ contra $34{,}63\text{ s}$). A série ingênua precisou ser encerrada em $600^2$ (acrescentando $50^2$ e $70^2$ para preservar 6 tamanhos) porque uma única execução em $1100^2$ ultrapassou 300 s sem concluir — reflexo direto do crescimento $O(n^2) = O(L^4)$ do *quick-union* sem heurísticas. Na versão otimizada, a razão $t/(n \lg n)$ permanece praticamente constante entre $1{,}34 \times 10^{-5}$ e $1{,}48 \times 10^{-5}\text{ ms}$ até $n = 360.000$, confirmando que o custo de `find`/`union` torna-se $O(\alpha(n)) \approx O(1)$ e o `mergesort` das paredes domina o tempo total; o aumento suave até $2{,}36 \times 10^{-5}\text{ ms}$ em $4 \cdot 10^6$ células decorre da saturação da cache L3 ao ordenar ~8 milhões de arestas. Já no ingênuo, $t/n^2$ cresce na cauda ($8{,}19 \times 10^{-8} \to 2{,}67 \times 10^{-7}\text{ ms}$) conforme árvores longas se formam e aumentam as faltas de cache nas cadeias de ponteiros.

### 3.2 Experimento E2 — Kruskal + BFS × DFS Iterativa + BFS

| $n = L \cdot C$ | Kruskal + BFS (ms) | Razão $t / (n \lg n)$ (ms) | DFS Iterativa + BFS (ms) | Razão $t / n$ (ms) |
| ---: | ---: | ---: | ---: | ---: |
| 10.000 ($100^2$) | $2{,}107 \pm 0{,}105$ | $1{,}59 \times 10^{-5}$ | $0{,}397 \pm 0{,}037$ | $3{,}97 \times 10^{-5}$ |
| 32.400 ($180^2$) | $7{,}573 \pm 0{,}572$ | $1{,}56 \times 10^{-5}$ | $1{,}225 \pm 0{,}048$ | $3{,}78 \times 10^{-5}$ |
| 108.900 ($330^2$) | $26{,}950 \pm 0{,}239$ | $1{,}48 \times 10^{-5}$ | $4{,}761 \pm 0{,}528$ | $4{,}37 \times 10^{-5}$ |
| 360.000 ($600^2$) | $102{,}188 \pm 3{,}677$ | $1{,}54 \times 10^{-5}$ | $15{,}139 \pm 0{,}482$ | $4{,}21 \times 10^{-5}$ |
| 1.210.000 ($1100^2$) | $446{,}494 \pm 16{,}769$ | $1{,}83 \times 10^{-5}$ | $53{,}471 \pm 2{,}670$ | $4{,}42 \times 10^{-5}$ |
| 4.000.000 ($2000^2$) | $1.910{,}993 \pm 98{,}971$ | $2{,}18 \times 10^{-5}$ | $182{,}109 \pm 7{,}019$ | $4{,}55 \times 10^{-5}$ |

**Discussão:** ambos os fluxos escalam bem até $4 \cdot 10^6$ células, mas `DFS iterativa + BFS` executa em apenas $182{,}11\text{ ms}$ no maior tamanho — **10,5 vezes mais rápida** que `Kruskal + BFS` ($1{,}91\text{ s}$). A razão $t/n$ da `DFS + BFS` mantém-se notavelmente plana ($3{,}78 \times 10^{-5}$ a $4{,}55 \times 10^{-5}\text{ ms}$ ao longo de um fator $400\times$ em $n$), validando o comportamento $\Theta(n)$. No Kruskal + BFS, o termo adicional $\lg n$ da ordenação via `mergesort` somado à construção e embaralhamento das $\approx 2n$ paredes explica a diferença constante e crescente em relação à DFS, estabilizando $t/(n \lg n)$ em torno de $1{,}5\text{–}2{,}2 \times 10^{-5}\text{ ms}$. Estruturalmente (opção 13 do menu), a DFS tende a produzir corredores longos com menor número de becos sem saída, enquanto o Kruskal gera ramificações mais curtas e maior quantidade de folhas.

### 3.3 Experimento E3 — Rota de Moedas: Recursiva Ingênua × Programação Dinâmica

| Grade ($L \times L$) | $n = L^2$ | Ingênua: Média ± Desvio (ms) | $t / \binom{2L-2}{L-1}$ (ms) | PD: Média ± Desvio (ms) | $t / n$ (ms) |
| :---: | ---: | ---: | ---: | ---: | ---: |
| $4 \times 4$ | 16 | $0{,}00024 \pm 0{,}00011$ | $1{,}20 \times 10^{-5}$ | — | — |
| $6 \times 6$ | 36 | $0{,}00224 \pm 0{,}00015$ | $8{,}89 \times 10^{-6}$ | — | — |
| $8 \times 8$ | 64 | $0{,}03040 \pm 0{,}00029$ | $8{,}86 \times 10^{-6}$ | — | — |
| $11 \times 11$ | 121 | $1{,}65648 \pm 0{,}01502$ | $8{,}97 \times 10^{-6}$ | — | — |
| $16 \times 16$ | 256 | $1.515{,}107 \pm 6{,}010$ | $9{,}77 \times 10^{-6}$ | $0{,}0113 \pm 0{,}0206$ | $4{,}41 \times 10^{-5}$ |
| $64 \times 64$ | 4.096 | — | — | $0{,}0187 \pm 0{,}0013$ | $4{,}58 \times 10^{-6}$ |
| $256 \times 256$ | 65.536 | — | — | $0{,}2657 \pm 0{,}0122$ | $4{,}05 \times 10^{-6}$ |
| $1024 \times 1024$ | 1.048.576 | — | — | $3{,}4798 \pm 0{,}1769$ | $3{,}32 \times 10^{-6}$ |
| $2048 \times 2048$ | 4.194.304 | — | — | $15{,}6238 \pm 1{,}1903$ | $3{,}72 \times 10^{-6}$ |

*(Os menores pontos da ingênua, $2 \times 2$ com $0{,}00010\text{ ms}$ e $3 \times 3$ com $0{,}00012\text{ ms}$, e os intermediários da PD, $32^2$, $128^2$ e $512^2$, constam integralmente no `benchmark.csv` e nos gráficos.)*

**Discussão:** a explosão combinatória fica evidente em $16 \times 16$ ($n = 256$), onde a recursão ingênua percorre $\binom{30}{15} = 155.117.520$ caminhos e gasta **$1{,}52\text{ s}$**, enquanto a PD resolve a mesma grade em **$0{,}011\text{ ms}$** (ganho superior a $134.000\times$) e chega a $2048 \times 2048$ ($4{,}19 \times 10^6$ células) em apenas **$15{,}62\text{ ms}$**. Assim que o tempo supera o ruído de relógio ($L \ge 6$), a razão $t / \binom{2L-2}{L-1}$ da ingênua estabiliza com precisão em **$8{,}9\text{–}9{,}8 \times 10^{-6}\text{ ms}$ por caminho**. Na PD, o primeiro ponto ($n = 256$) sofre ruído de aquecimento/alocação inicial (desvio de $0{,}021\text{ ms}$); a partir de $n = 4.096$, $t/(L \cdot C)$ converge para uma constante entre **$3{,}3 \times 10^{-6}$ e $4{,}6 \times 10^{-6}\text{ ms/célula}$**, validando $\Theta(L \cdot C)$.

### 3.4 Experimento E4 — Par Mais Próximo: Força Bruta × Divisão e Conquista

| $n$ (itens) | Força Bruta (ms) | Razão $t / n^2$ (ms) | Divisão e Conquista (ms) | Razão $t / (n \lg n)$ (ms) |
| ---: | ---: | ---: | ---: | ---: |
| 500 | $0{,}573 \pm 0{,}010$ | $2{,}29 \times 10^{-6}$ | $0{,}114 \pm 0{,}005$ | $2{,}55 \times 10^{-5}$ |
| 1.000 | $2{,}254 \pm 0{,}022$ | $2{,}25 \times 10^{-6}$ | $0{,}233 \pm 0{,}005$ | $2{,}34 \times 10^{-5}$ |
| 2.000 | $9{,}039 \pm 0{,}098$ | $2{,}26 \times 10^{-6}$ | $0{,}517 \pm 0{,}030$ | $2{,}36 \times 10^{-5}$ |
| 4.000 | $37{,}018 \pm 1{,}613$ | $2{,}31 \times 10^{-6}$ | $1{,}177 \pm 0{,}068$ | $2{,}46 \times 10^{-5}$ |
| 8.000 | $146{,}867 \pm 2{,}267$ | $2{,}29 \times 10^{-6}$ | $2{,}417 \pm 0{,}034$ | $2{,}33 \times 10^{-5}$ |
| 16.000 | $583{,}341 \pm 2{,}129$ | $2{,}28 \times 10^{-6}$ | $5{,}262 \pm 0{,}057$ | $2{,}35 \times 10^{-5}$ |
| 64.000 | — | — | $24{,}914 \pm 0{,}417$ | $2{,}44 \times 10^{-5}$ |
| 256.000 | — | — | $120{,}245 \pm 2{,}329$ | $2{,}61 \times 10^{-5}$ |
| 1.024.000 | — | — | $690{,}734 \pm 73{,}060$ | $3{,}38 \times 10^{-5}$ |

*(Os pontos intermediários de D&C — $32\text{k}$, $128\text{k}$ e $512\text{k}$ — também estão presentes em `benchmark.csv` e nos gráficos.)*

**Discussão:** na força bruta, cada duplicação de $n$ multiplica o tempo quase exatamente por 4 ($0{,}57 \to 2{,}25 \to 9{,}04 \to 37{,}02 \to 146{,}87 \to 583{,}34\text{ ms}$), mantendo $t/n^2$ rigorosamente estável em **$2{,}25\text{–}2{,}31 \times 10^{-6}\text{ ms}$**. Em $n = 16.000$, a Divisão e Conquista já é **110,9 vezes mais rápida** ($5{,}26\text{ ms}$ vs. $583{,}34\text{ ms}$), e processa mais de **$10^6$ itens** ($1.024.000$) em apenas **$0{,}69\text{ s}$** — volume que demandaria cerca de 40 minutos na força bruta. A razão $t/(n \lg n)$ mantém-se estável em torno de **$2{,}33\text{–}2{,}61 \times 10^{-5}\text{ ms}$** até $n = 256.000$, confirmando a previsão do Teorema Mestre, com discreta elevação para $3{,}38 \times 10^{-5}\text{ ms}$ em $1{,}024 \times 10^6$ pontos devido ao tráfego de memória principal nos vetores auxiliares $P_x$, $P_y$ e da faixa central.

---

## 4. Tabela de Divisão de Tarefas (Quem Fez o Quê) *(~0,5 pág.)*

| Integrante | Requisitos | Módulos / Algoritmos Implementados | Entregas e Tarefas Complementares |
| :--- | :--- | :--- | :--- |
| **Raimundo Nonato** | RF1, RF3, RF4 | `grafo`, `desenho`, `labirinto`, `geracao_dfs` (recursiva e iterativa), `verificacao`, `bfs`, `comparacao` (Kruskal × DFS) | Estrutura do repositório, `Makefile`, leitura/gravação e casos-limite de `labirinto.txt`, menu interativo (`main.cpp`) e `README.md` |
| **Antônio Kássio** | RF2, RF5 | `union_find` (ingênuo e otimizado com *rank* + *path compression*), `kruskal` (com Fisher-Yates), `heap` genérica (Max-Heap e Min-Heap), `ranking`, `partida` (simulação por turnos) | Leitores de `jogadores.txt` e `eventos.txt`, `gerador.cpp`, integração de E1/E2 no benchmark, proposta de 1 página e consolidação do relatório |
| **Breno Daniel** | RF6, RF7, RF8, RF9 | `moedas` (rota ingênua/PD e troco PD/guloso), `par_mais_proximo` (D&C e força bruta), `mergesort` genérico e estável, `fila` FIFO e `pilha` | Leitores de `moedas.txt`, `loja.txt` e `itens.txt`, infraestrutura de benchmark (`benchmark.cpp/.hpp`), geração de `bench/benchmark.csv`, script `bench/graficos.py` e testes automatizados |

---