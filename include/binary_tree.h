#ifndef BINARY_TREE_H
#define BINARY_TREE_H

typedef int partition_function(void *arg);

typedef struct Tree_Node {
        struct Tree_Node *left;
        struct Tree_Node *right;
        void *data;
} Tree_Node;

typedef struct Binary_Tree {
        Tree_Node *Head;
} Binary_Tree;

#endif // !BINARY_TREE_H
