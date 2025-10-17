#include "binary_tree.h"
#include "basic_datatypes.h"
#include <stdint.h>
#include <stdlib.h>
#include "components.h"
#include "containers.h"

void append_head(Binary_Tree *tree, void *data) 
{
        if (tree->Head != NULL) {
                ERROR_MSG("append head called on non empty Tree?");
                return;
        }
        Tree_Node *new_node = malloc(sizeof(Tree_Node));
        new_node->data = data;
        tree->Head = new_node;
}

void append_left(Tree_Node *node, void *data) 
{
        Tree_Node *new_node = malloc(sizeof(Tree_Node));
        new_node->data = data;
        node->left = new_node;
}

void append_right(Tree_Node *node, void *data) 
{
        Tree_Node *new_node = malloc(sizeof(Tree_Node));
        new_node->data = data;
        node->right = new_node;
}

void append_to_tree_blind(Binary_Tree *tree, void *data)
{
        if (tree->Head == NULL) {
                append_head(tree, data);
                return;
        }
        Con_Queue q = init_queue(NULL, NULL, NULL);
        Tree_Node *working_node;
        push_queue(tree->Head, &q);
        while ((working_node = (Tree_Node *)pop_queue(&q)) != NULL) {
                if (working_node->left == NULL) {
                        append_left(working_node, data);
                        break;
                } else {
                        push_queue(working_node->left, &q); 
                }
                if (working_node->right == NULL) {
                        append_right(working_node, data);
                        break;
                } else {
                        push_queue(working_node->right, &q);
                } 
        }
        free_queue(&q);
}

void append_to_tree_governed(Binary_Tree *tree, void *data, partition_function *test_func)
{
        if (tree->Head == NULL) {
                append_head(tree, data);
                return;
        }
        Tree_Node *working_node = tree->Head;
        while (true) {
                switch (test_func(working_node->data)) {
                        case 0:
                        if (working_node->left == NULL) {
                                        append_left(working_node, data);
                                        return;
                        }
                        working_node = working_node->left;
                        break;
                        case 1:
                        if (working_node->right == NULL) {
                                        append_right(working_node, data);
                                        return;
                        }
                        working_node = working_node->right;
                        break;
                }
        }
}

void swap_nodes(Tree_Node *n1, Tree_Node *n2)
{
        n1->data = (void *)((uintptr_t)n1->data ^ (uintptr_t)n2->data);
        n2->data = (void *)((uintptr_t)n1->data ^ (uintptr_t)n2->data);
        n1->data = (void *)((uintptr_t)n1->data ^ (uintptr_t)n2->data);
}

void delete_node(Tree_Node *node) 
{
        if (node->left != NULL || node->right != NULL) {
                ERROR_MSG("to delete a node it must be a leaf node");
                return;
        }
        free(node);
}
