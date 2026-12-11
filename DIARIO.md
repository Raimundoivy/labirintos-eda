# Diário de desenvolvimento

## Sprint 1 · 23/11 a 26/11

### Raimundo · 26/11

- Fiz: o Makefile, a classe `Grafo` com o bloco fixo de 4 vizinhos, o desenho ASCII, a leitura e a gravação do `labirinto.txt` com validação e o `main` que desenha um arquivo.
- Commits e PRs: f1fdc85 a e837269, nos PRs #26, #27 e #28.
- Erro: o índice do bloco de vizinhos usava `static_cast<std::size_t>(v) * 4`, um cast sem necessidade.
- Solução: o maior vértice é 4.000.000, e 4.000.000 × 4 cabe em `int`. Tirei o cast.

### Kássio · 26/11

- Fiz:
- Commits e PRs:
- Erro:
- Solução:

### Breno · 26/11

- Fiz:
- Commits e PRs:
- Erro:
- Solução:

## Sprint 2 · 27/11 a 03/12

### Raimundo · 03/12

- Fiz: a geração por DFS recursiva e iterativa com a pilha do Breno, a verificação de labirinto perfeito com o ciclo ou a célula inalcançável, a BFS com a fila do Breno, a célula mais distante e o esqueleto do menu. Também limpei a fila, a pilha e o mergesort.
- Commits e PRs: e2dc038 a 637dab0, nos PRs #30, #31 e #32.
- Erro: a DFS recursiva em 2000 × 2000 passa dos 8 MB da pilha de chamadas e para com falha de segmentação.
- Solução: o menu aceita a recursiva só até 100 × 100 células e oferece a iterativa acima disso.

## Sprint 3 · 04/12 a 09/12

### Raimundo · 09/12

- Fiz: a comparação dos geradores com os becos sem saída e o comprimento de E a S, os casos-limite do labirinto em `dados/limites/`, a recusa de entradas inválidas no menu e um par `.hpp`/`.cpp` por estrutura, como pede a regra técnica 2.
- Commits e PRs: ded6694 a 6844151, nos PRs #33 a #38.
- Erro: o labirinto 1 × 1 tem E e S na mesma célula, e o programa marcava essa célula com `@`. A seção 4 do enunciado só aceita `#`, espaço, `E` e `S`, e o arquivo salvo saía fora do formato.
- Solução: o 1 × 1 se desenha e se grava com `E`, e a leitura recusa o `@` como caractere inválido.

## Sprint 4 · 10/12 a 14/12
