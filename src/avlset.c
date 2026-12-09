#include "avlset.h"
#include <stdlib.h>

struct Node {
    int32_t key;
    struct Node *left;
    struct Node *right;
};

struct AvlSet {
    struct Node *root;
};

AvlSet *avlset_create(void) {
    AvlSet *set = malloc(sizeof(*set));
    if (set)
        set->root = NULL;
    return set;
}

/* Освобождение дерева без рекурсии: безопасно для длинных цепочек. */
void avlset_clear(AvlSet *set) {
    if (!set)
        return;

    struct Node *node = set->root;
    while (node) {
        if (node->left) {
            struct Node *left = node->left;
            node->left = left->right;
            left->right = node;
            node = left;
        } else {
            struct Node *right = node->right;
            free(node);
            node = right;
        }
    }
    set->root = NULL;
}

void avlset_destroy(AvlSet *set) {
    if (!set)
        return;
    avlset_clear(set);
    free(set);
}

/* link хранит адрес указателя на текущую вершину. */
void avlset_insert(AvlSet *set, int32_t key) {
    struct Node **link = &set->root;

    while (*link) {
        if (key < (*link)->key)
            link = &(*link)->left;
        else if (key > (*link)->key)
            link = &(*link)->right;
        else
            return;
    }

    struct Node *node = malloc(sizeof(*node));
    if (!node)
        return;
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    *link = node;
}

void avlset_delete(AvlSet *set, int32_t key) {
    struct Node **link = &set->root;

    while (*link && (*link)->key != key) {
        if (key < (*link)->key)
            link = &(*link)->left;
        else
            link = &(*link)->right;
    }
    if (!*link)
        return;

    struct Node *node = *link;
    if (!node->left) {
        *link = node->right;
        free(node);
    } else if (!node->right) {
        *link = node->left;
        free(node);
    } else {
        /* Минимальный элемент правого поддерева. */
        struct Node **next = &node->right;
        while ((*next)->left)
            next = &(*next)->left;

        struct Node *successor = *next;
        node->key = successor->key;
        *next = successor->right;
        free(successor);
    }
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    const struct Node *node = set->root;
    while (node) {
        if (key < node->key)
            node = node->left;
        else if (key > node->key)
            node = node->right;
        else
            return true;
    }
    return false;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    const struct Node *node = set->root;
    const struct Node *answer = NULL;
    while (node) {
        if (node->key > key) {
            answer = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    if (!answer)
        return false;
    *result = answer->key;
    return true;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    const struct Node *node = set->root;
    const struct Node *answer = NULL;
    while (node) {
        if (node->key < key) {
            answer = node;
            node = node->right;
        } else {
            node = node->left;
        }
    }
    if (!answer)
        return false;
    *result = answer->key;
    return true;
}

/* Уровни 8–10 не реализуются. Заглушки сохранены из шаблона. */
bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    (void)set;
    (void)k;
    (void)result;
    return false;
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    (void)set;
    (void)key;
    return 0;
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0;
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0;
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
}
