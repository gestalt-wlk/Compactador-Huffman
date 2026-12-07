#ifndef HUFFMAN_H
#include <stdio.h>
#include <stdbool.h>


#define HUFFMAN_H

#define OFFSET_INCREMENT 5

typedef struct Node{
    unsigned char c;
    unsigned long long freq;
    struct Node *left;
    struct Node *right;
} Node;

Node* create_node(unsigned char c, unsigned long long freq);

bool is_leaf(Node *node);

void serialize_huffman_tree(Node *node, FILE *file);

Node* deserialize_huffman_tree(FILE *file);

void free_tree(Node *node);

void print_huffman_tree(Node *node);

void print_tree_util_(Node *node, int offset);

unsigned long long count_frequencies(FILE *file, unsigned long long freq[256]);

Node *build_huffman_tree(unsigned long long freq[256]);

void gerar_codigos(Node *htree, char *chars[256]);

void aux(Node *htree, char *chars[256], unsigned char *buffer, int depth);

void compress(const char *input_file, const char *output_file);

void decompress(const char *compressed_file, const char *decompressed_file);

void print_size(char *chars[256]);

#endif

