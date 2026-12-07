# Compactador Huffman

Implementação em C de um compactador e descompactador de arquivos utilizando o **algoritmo de codificação de Huffman** com fila de prioridade baseada em **Min-Heap**.

## Estrutura do Projeto

```text
Compactador-Huffman/
├── Makefile
└── src/
    ├── main.c       # Interface de linha de comando (-c / -d)
    ├── huffman.h    # Estruturas e protótipos da árvore e codificação de Huffman
    ├── huffman.c    # Contagem de frequências, árvore, serialização, compressão e descompressão
    ├── MinHeap.h    # Estrutura e protótipos da Min-Heap
    └── MinHeap.c    # Operações da fila de prioridade (inserção, extração e heapify)
```

## Pré-requisitos

- `gcc`
- `make`

## Compilação

Na raiz do projeto, execute:

```bash
make
```

Isso compilará os arquivos em `src/` e gerará o executável `./huffman`.

Outros alvos disponíveis no `Makefile`:
- `make clean`: remove arquivos objeto (`bin/*.o`) e o executável `huffman`.
- `make fclean`: executa `clean` e remove o diretório `bin/`.
- `make re`: limpa tudo e recompila do zero.

## Como Usar

### Compactar um arquivo

```bash
./huffman -c <arquivo_entrada> <arquivo_saida>
```

Exemplo:

```bash
./huffman -c exemplo.txt exemplo.huff
```

### Descompactar um arquivo

```bash
./huffman -d <arquivo_compactado> <arquivo_descompactado>
```

Exemplo:

```bash
./huffman -d exemplo.huff recuperado.txt
```

## Como Funciona

1. **Compressão (`-c`)**:
   - Calcula a frequência de cada byte (`0..255`) no arquivo de entrada.
   - Constrói a árvore de Huffman usando uma `MinHeap`.
   - Gera os códigos binários de prefixo para cada símbolo presente.
   - Grava no arquivo de saída o total de bytes originais, a árvore serializada em pré-ordem e os dados codificados bit a bit.
2. **Descompressão (`-d`)**:
   - Lê o total de bytes originais e reconstrói a árvore de Huffman a partir do cabeçalho serializado.
   - Percorre a árvore bit a bit até restaurar todos os bytes do arquivo original.
