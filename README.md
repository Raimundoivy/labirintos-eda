# Labirinto EDA

Projeto C da disciplina de Estrutura de Dados e Algoritmos, 3º período de Ciência da Computação do IFAM.

## Como compilar

Você precisa do `g++` com suporte a C++17 e do `make`. Na raiz do repositório, rode:

```sh
make
```

O `make` cria o executável `labirinto`.

## Como jogar

Na raiz do repositório, rode:

```sh
./labirinto
```

O programa mostra o menu. Digite o número de uma opção e depois responda às perguntas da opção. Digite `0` para sair.

Carregue ou gere um labirinto antes de usar as outras opções. A pasta `dados/` tem arquivos de exemplo. Este exemplo carrega o labirinto 3 × 3 e mostra o caminho mais curto de `E` até `S`:

```
1
dados/exemplo_3x3.txt
6
```

Saída da opção 6:

```
> Caminho mais curto E -> S: 4 passos
#######
#E....#
#####.#
#   #.#
# ###.#
#    S#
#######
```

No desenho, `#` é parede, `E` é a entrada, `S` é a saída e `.` é o caminho.
