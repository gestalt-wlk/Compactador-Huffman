#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MinHeap.h"

#include "huffman.h"

Node* create_node(unsigned char c, unsigned long long freq)
{
    Node *new_node = (Node*)malloc(sizeof(Node));

    if(new_node == NULL)
    {
        perror("Erro ao alocar memória para o nó.");
        return NULL;
    }

    new_node->c = c;
    new_node->freq = freq;
    new_node->left = NULL;
    new_node->right = NULL;

    return new_node;
}

bool is_leaf(Node *node)
{
    return (node->left == NULL && node->right == NULL);
}

void serialize_huffman_tree(Node *node, FILE *file)
{
    if(node == NULL)
    {
        return;
    }

    if(is_leaf(node))
    {
        unsigned char leaf_node_mark = '1';
        fwrite(&leaf_node_mark, sizeof(unsigned char), 1, file);
        fwrite(&(node->c), sizeof(unsigned char), 1, file);
    }
    else 
    {
        unsigned char internal_node_mark = '0';
        fwrite(&internal_node_mark, sizeof(unsigned char), 1, file);
        serialize_huffman_tree(node->left, file);
        serialize_huffman_tree(node->right, file);
    }
}

Node* deserialize_huffman_tree(FILE *file)
{
    unsigned char mark;
    if(fread(&mark, sizeof(unsigned char), 1, file) != 1){
        fprintf(stderr, "Erro ao ler o arquivo durante a desserialização da árvore de Huffman.\n");
        return NULL;
    }

    if(mark == '1')
    {
        unsigned char read_char;
        fread(&read_char, sizeof(unsigned char), 1, file);

        Node *new_node = create_node(read_char, 0);
        return new_node;
    }
    else if(mark == '0')
    {
        Node *new_node = create_node('0',0);
        new_node->left = deserialize_huffman_tree(file);
        new_node->right = deserialize_huffman_tree(file);
        return new_node;
    }else{
        return NULL;
    }
}

void free_tree(Node *node)
{
    if(node == NULL)
    {
        return;
    }

    free_tree(node->left);
    free_tree(node->right);
    free(node);
}

void print_huffman_tree(Node *node)
{
    if(node == NULL)
    {
        return;
    }

    printf("--- Árvore de Hufmman ---\n");
    print_tree_util_(node, 0);
    printf("\n-------------------------\n");
}

void print_tree_util_(Node *node, int offset)
{
    if(node == NULL)
    {
        return;
    }

    offset += OFFSET_INCREMENT;

    print_tree_util_(node->right, offset);

    printf("\n");
    for (int i = OFFSET_INCREMENT; i< offset; i++)
    {
        printf("  ");
    }

    if(is_leaf(node))
    {
        printf("'%c' (f:%llu)", node->c, node->freq);
    } 
    else if (node->c == ' ')
    {
        printf("' ' (f:%llu)\n", node->freq);
    }
    else
    {
        printf(" * (f:%llu)\n", node->freq);
    }

    print_tree_util_(node->left, offset);
}

unsigned long long count_frequencies(FILE *file, unsigned long long freq[256]){

    for(int i = 0; i < 256; i++){
        freq[i] = 0;
    }

    unsigned long long total = 0;
    int c;

    while((c = fgetc(file)) != EOF){
        freq[c] ++;
        total ++;
    }

    return total;
}

Node *build_huffman_tree(unsigned long long freq[256]){
    MinHeap *mh = create_min_heap(256);

    for(int i = 0; i < 256; i++){
        if(freq[i] > 0){
            Node *new_node = create_node((unsigned char)i, freq[i]);
            heap_insert(mh, new_node);
        }
    }

    if(mh->size == 0){
        free_min_heap(mh);
        return NULL;
    }

    while(mh->size >1){
        Node *left = heap_extract_min(mh);
        Node *right = heap_extract_min(mh);
        Node *new_node = create_node('0', left->freq + right->freq);
        new_node->left = left;
        new_node->right = right;
        heap_insert(mh, new_node);
    }

    Node *root = heap_extract_min(mh);
    free_min_heap(mh);
    return root;
}

void aux(Node *htree, char *chars[256], unsigned char *buffer, int depth) {
    if (htree ==NULL){
        return;
    }

    if(is_leaf(htree)){
        buffer[depth] = '\0';
        chars[htree->c] = (char *)malloc((depth + 1) * sizeof(char));
        if(chars[htree->c] == NULL){
            perror("Erro ao alocar memória para o código do caractere.");
            exit(EXIT_FAILURE);
        }
        strcpy((char *)chars[htree->c], (const char *)buffer);
        return;
    }else{

        buffer[depth] = '0';
        aux(htree->left, chars, buffer, depth + 1);
        buffer[depth] = '1';
        aux(htree->right, chars, buffer, depth + 1);
    }
}

void gerar_codigos(Node *htree, char *chars[256]){
    if(htree == NULL){
        return;
    }

    if(is_leaf(htree)){
        chars[htree->c] = malloc(2);
        strcpy(chars[htree->c], "0");
        return;
    }

    unsigned char buffer[256];
    unsigned int depth = 0;
    aux(htree, chars, buffer, depth);
}

void compress(const char *input_file, const char *output_file){

    FILE *in = fopen(input_file, "rb");
if (in == NULL) {
    perror("Erro ao abrir arquivo");
    return;
}

FILE *out = fopen(output_file, "wb");
if (out == NULL){
    perror("erro ao abrir arquivo");
    fclose(in);
    return;
}

unsigned long long freq[256];

unsigned long long total = count_frequencies(in, freq);

fprintf(out, "%llu\n", total);

if(total == 0){
    fputc('\n', out);
    fclose(in);
    fclose(out);
    return;
}

char *chars[256];

for(int i = 0; i < 256; i++){
    chars[i] = NULL;
}

Node *tree = build_huffman_tree(freq);
gerar_codigos(tree, chars);

serialize_huffman_tree(tree, out);
fputc('\n', out);

rewind(in);

unsigned char acumulador = 0;
int counter = 0;

int c;

while((c = fgetc(in)) != EOF){
    char *codigo = chars[c];
    int j = 0;

    while(codigo[j] != '\0'){
        acumulador *= 2;

        if(codigo[j] == '1'){
            acumulador += 1;
        }

        counter++;

        if(counter == 8){
            fputc(acumulador, out);
            acumulador = 0;
            counter = 0;
        }

        j++;
    }
}

if(counter > 0){
    while(counter < 8){
        acumulador *= 2;
        counter++;
    }
    fputc(acumulador, out);
}

print_size(chars);

//print_huffman_tree(tree);

free_tree(tree);


fclose(in);
fclose(out);
}

void decompress(const char *compressed_file, const char *decompressed_file){

    FILE *in = fopen(compressed_file, "rb");
if (in == NULL) {
    perror("Erro ao abrir arquivo");
    return;
}

FILE *out = fopen(decompressed_file, "wb");
if (out == NULL){
    perror("erro ao abrir arquivo");
    fclose(in);
    return;
}

unsigned long long total = 0;

if (fscanf(in, "%llu", &total) != 1){

    fclose(in);
    fclose(out);
    return;

}

fgetc(in);
if(total == 0){
    fclose(in);
    fclose(out);
    return;
}

Node *tree = deserialize_huffman_tree(in);

if(tree == NULL){
    fclose(in);
    fclose(out);
    free_tree(tree);
    return;
}

fgetc(in);

if(is_leaf(tree)){

    for(unsigned long long i = 0; i < total; i++){
        fputc(tree->c, out);
    }

    free_tree(tree);
    fclose(in);
    fclose(out);
    return;
}

unsigned long long written = 0;
Node *current = tree;

int byte;
while(written < total && (byte = fgetc(in)) != EOF){
    int peso = 128;

    while(peso >= 1 && written < total){

        if(byte >= peso){
            byte -= peso;
            current = current->right;
        } else {
            current = current->left;
        }

        if(is_leaf(current)){
            fputc(current->c, out);
            written++;
            current = tree;
        }
        peso /= 2;
    }

}

free_tree(tree);
fclose(in);
fclose(out);
return;

}

void print_size(char *chars[256]){
    for(int i = 0; i < 256; i++){

    if(chars[i] != NULL){
        //printf("Caracter: '%c' - Código: %s\n", i, chars[i]);
        free(chars[i]);
    }
}
}