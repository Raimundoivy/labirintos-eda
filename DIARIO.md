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

## Sprint 2 · 27/11 a 30/11

## Sprint 3 · 01/12 a 04/12

## Sprint 4 · 05/12 a 08/12
