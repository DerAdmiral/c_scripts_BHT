//
//  Copyright 2026 Andrin Azzola
//

#include <stdlib.h>
#include <string.h>

#include "csvtools.h"
#include "types.h"


#define IS_LEAF(nptr) ((nptr)->left == NULL || (nptr)->right == NULL)
#define IS_ROOT(nptr) ((nptr)-parent == NULL)

typedef struct bstree {
    struct node *buffer;
    size_t n;
    size_t max_size;
} bstree_t;

typedef struct node_heap {
    struct node *buffer;
    size_t n;
    size_t size;
} heap_t;

struct node {
    struct node* left;
    struct node* right;
    char key[51];
};

int dfs_inorder(bstree_t *tree);

int push(heap_t* h, struct node *node);

int heap_is_empty(heap_t* h);

void pop(heap_t* h, struct node *node);

int tree_insert(bstree_t* t, struct sstop* val);
int tree_is_empty(const bstree_t *t);

int main(int argc, char** argv) {
    if (argc < 3) {
        exit(1);
    }

    int sort_output = 0;
    int file_indx = 1;

    if (strcmp(argv[1], "--sort") == 0 || strcmp(argv[1], "-s") == 0) {
        sort_output = 1;
        file_indx = 2;
    }


    FILE* csv_fd = fopen(argv[file_indx], "r");
    if (!csv_fd) {
        printf("error");
        exit(1);
    }



    // parse the header
    csv_header_t csv_header;
    init_csv_line(&csv_header, 5);

    int err = NO_ERROR;

    csv_iterate(csv_fd, &csv_header, 5, &err);

    bstree_t t;

    if (sort_output) {
        t.buffer = malloc(sizeof(struct node) * 1000);
        t.n = 0;
        t.max_size = 1000;
    }

    csv_line line;
    init_csv_line(&line, 5);

    struct sstop stop;

    while (csv_iterate(csv_fd, &line, 5, &err)) {
        if (err) {
            continue;
        }

        if (parse_stop_from_line(&line, &stop)) {
            continue;
        }

        if (!strstr(stop.name, argv[argc-1] )) {
            continue;
        }


        if (sort_output) {
            if (tree_insert(&t, &stop) == -1) {
                free(line.buf.str.str);
                free(line.fields);

                free(csv_header.buf.str.str);
                free(csv_header.fields);
                free(t.buffer);
                fclose(csv_fd);
                exit(1);
            }
            continue;
        }

        printf("%s", stop.name);
    }

    if (sort_output) {
        dfs_inorder(&t);
    }
    free(line.buf.str.str);
    free(line.fields);

    free(csv_header.buf.str.str);
    free(csv_header.fields);
    free(t.buffer);
}

int heap_is_empty(heap_t *h) {
    return h->n == 0;
}

int push(heap_t* h, struct node *node) {
    if (h->buffer == NULL) {
        return -1;
    }

    if (h->n == h->size) {
        if (realloc(h->buffer, sizeof(struct node) * h->size * 2) == NULL) {
            return -1;
        }
    }

    memcpy(h->buffer + h->n, node, sizeof(struct node));
    h->n++;
    return 0;
}

void pop(heap_t* h, struct node *node) {
    if (!heap_is_empty(h)) {
        memset(node, 0, sizeof(struct node));
        memcpy(node, h->buffer + h->n-1, sizeof(struct node));
        h->n--;
    }
}

int tree_is_empty(const bstree_t *t) {
    return t->n == 0;
}

void node_init(struct node* n, char *key) {
    n->left = NULL;
    n->right = NULL;
    memset(n->key, '\0', sizeof(n->key));
    memcpy(n->key, key, strlen(key));
}

int tree_insert(bstree_t* t, struct sstop* val) {
    struct node n;
    node_init(&n, val->name);

    if (t->max_size == t->n) {
        if (realloc(t->buffer, sizeof(struct node) * t->max_size * 2) == NULL) {
            return -1;
        }
    }

    struct node *current_node = t->buffer;

    if (tree_is_empty(t)) {
        memcpy(t->buffer, &n, sizeof(struct node));
        t->n++;
        return 0;
    }

    while (current_node != NULL) {
        if (strcmp(current_node->key, val->name) <= 0 && current_node->left != NULL) {
            current_node = current_node->left;
            continue;
        }

        if (current_node->right != NULL) {
            current_node = current_node->right;
            continue;
        }
        break;
    }

    if (current_node == NULL) {
        printf("error: insertion failed");
        return -1;
    }

    // copy node into tree
    memcpy(t->buffer + t->n, &n, sizeof(struct node));

    // establish references
    if (strcmp(current_node->key, val->name) <= 0) {
        current_node->left = t->buffer + t->n;
    } else {
        current_node->right = t->buffer + t->n;
    }

    t->n++;

    return 0;
}

int heap_init(heap_t *h) {
    h->buffer = malloc(sizeof(struct node) * 1000);
    if (!h->buffer) {
        printf("error: couldnt allocate memory buffer for heap");
        return -1;
    }
    h->n = 0;
    h->size = 1000;
    return 0;
}

int dfs_inorder(bstree_t *tree) {
    if (tree == NULL) {
        return 0;
    }

    heap_t h;
    if (heap_init(&h) != 0) {
        return -1;
    }

    struct node n;
    struct node* current_node = tree->buffer;

    while (!heap_is_empty(&h) || current_node != NULL) {
        if (current_node) {
            push(&h, current_node);
            current_node = current_node->left;
        } else {
            pop(&h, &n);
            printf("%s\n", n.key);
            current_node = n.right;
        }
    }

    free(h.buffer);
    return 0;
}
