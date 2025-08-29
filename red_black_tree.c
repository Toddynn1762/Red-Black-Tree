#include <stdio.h>
#include <stdlib.h>

#define RED 1
#define BLACK 0

typedef struct No {
    int valor;
    struct No* esquerda;
    struct No* direita;
    struct No* pai;
    int cor;
} No;

// gerenciar a arvore rubro-negra
typedef struct ArvoreRN {
    No* raiz;
    No* NIL;
} ArvoreRN;


// --- Protótipos de Funções Corrigidos e Completos ---
void rotacao_esquerda(ArvoreRN* arvore, No* x);
void rotacao_direita(ArvoreRN* arvore, No* x);
void inserir(ArvoreRN* arvore, int valor); // CORRIGIDO: Assinatura da função
void fix_insercao(ArvoreRN* arvore, No* k); // ADICIONADO: Protótipo faltante
void imprimir_em_ordem(ArvoreRN* arvore); // CORRIGIDO: Nome da função
void imprimir_em_ordem_recursivo(ArvoreRN* arvore, No* no); // ADICIONADO: Protótipo faltante
void liberar_recursivo(ArvoreRN* arvore, No* no);
No* buscar(ArvoreRN* arvore, int valor);
void liberar_arvore(ArvoreRN* arvore);
No* criar_no(int valor);
ArvoreRN* criar_arvore_rb();


No* criar_no(int valor) {
    No* novo = (No*)malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro ao alocar memoria\n");
        exit(1);
    }
    novo->valor = valor;
    novo->cor = RED;
    novo->esquerda = NULL;
    novo->direita = NULL;
    novo->pai = NULL;
    return novo;
}

// funcao para iniciar a arvore rubro negra
ArvoreRN* criar_arvore_rb() {
    ArvoreRN *arvore = (ArvoreRN*)malloc(sizeof(ArvoreRN));
    if (arvore == NULL) {
        printf("Erro ao alocar memoria\n");
        exit(1);
    }

    arvore->NIL = (No*)malloc(sizeof(No));
    arvore->NIL->cor = BLACK;
    arvore->NIL->valor = 0;
    arvore->NIL->esquerda = NULL;
    arvore->NIL->direita = NULL;
    arvore->NIL->pai = NULL;

    arvore->raiz = arvore->NIL;
    return arvore;
}

void rotacao_esquerda(ArvoreRN *arvore, No* x) {
    No *y = x->direita;
    x->direita = y->esquerda;
    if (y->esquerda != arvore->NIL) {
        y->esquerda->pai = x;
    }
    y->pai = x->pai;
    if (x->pai == arvore->NIL) {
        arvore->raiz = y;
    } else if (x == x->pai->esquerda) {
        x->pai->esquerda = y;
    } else {
        x->pai->direita = y;
    }
    y->esquerda = x;
    x->pai = y;
}

//rotacao para a direita (parâmetro 'y' trocado por 'x' por consistência)
void rotacao_direita(ArvoreRN *arvore, No* x) {
    No *y = x->esquerda;
    x->esquerda = y->direita;
    if (y->direita != arvore->NIL) {
        y->direita->pai = x;
    }
    y->pai = x->pai;
    if (x->pai == arvore->NIL) {
        arvore->raiz = y;
    } else if (x == x->pai->direita) {
        x->pai->direita = y;
    } else {
        x->pai->esquerda = y;
    }
    y->direita = x;
    x->pai = y;
}

void inserir(ArvoreRN *arvore, int valor) {
    No *novoNo = criar_no(valor);
    novoNo->esquerda = arvore->NIL;
    novoNo->direita = arvore->NIL;

    No *y = arvore->NIL;
    No *x = arvore->raiz;

    while (x != arvore->NIL) {
        y = x;
        if (novoNo->valor < x->valor) {
            x = x->esquerda;
        } else {
            x = x->direita;
        }
    }

    novoNo->pai = y;
    if (y == arvore->NIL) {
        arvore->raiz = novoNo;
    } else if (novoNo->valor < y->valor) {
        y->esquerda = novoNo;
    } else {
        y->direita = novoNo;
    }

    //se novo no e a raiz, pinta de preto e retorna
    if (novoNo->pai == arvore->NIL) {
        novoNo->cor = BLACK;
        return;
    }

    //se o avo e nulo, retorna
    if (novoNo->pai->pai == arvore->NIL) {
        return;
    }

    //corrige a arvore
    fix_insercao(arvore, novoNo);
}

void fix_insercao(ArvoreRN *arvore, No* k) {
    No *u; //tio

    while (k != arvore->raiz && k->pai->cor == RED) {
        if (k->pai == k->pai->pai->direita) {
            u = k->pai->pai->esquerda; // Tio
            if (u->cor == RED) {
                u->cor = BLACK;
                k->pai->cor = BLACK;
                k->pai->pai->cor = RED;
                k = k->pai->pai;
            } else {
                if (k == k->pai->esquerda) {
                    k = k->pai;
                    rotacao_direita(arvore, k);
                }
                k->pai->cor = BLACK;
                k->pai->pai->cor = RED;
                rotacao_esquerda(arvore, k->pai->pai);
            }
        } else {
            u = k->pai->pai->direita; // Tio
            if (u->cor == RED) {
                u->cor = BLACK;
                k->pai->cor = BLACK;
                k->pai->pai->cor = RED;
                k = k->pai->pai;
            } else {
                if (k == k->pai->direita) {
                    k = k->pai;
                    rotacao_esquerda(arvore, k);
                }
                k->pai->cor = BLACK;
                k->pai->pai->cor = RED;
                rotacao_direita(arvore, k->pai->pai);
            }
        }
    }
    arvore->raiz->cor = BLACK;
}

void imprimir_em_ordem(ArvoreRN *arvore) {
    imprimir_em_ordem_recursivo(arvore, arvore->raiz);
}

void imprimir_em_ordem_recursivo(ArvoreRN *arvore, No *no) {
    if (no != arvore->NIL) {
        imprimir_em_ordem_recursivo(arvore, no->esquerda);
        printf("Valor: %d, Cor: %s\n", no->valor, no->cor == RED ? "R" : "B");
        imprimir_em_ordem_recursivo(arvore, no->direita);
    }
}

//testar busca simples
No* buscar(ArvoreRN *arvore, int valor) {
    No* atual = arvore->raiz;
    while (atual != arvore->NIL && valor != atual->valor) {
        if (valor < atual->valor) {
            atual = atual->esquerda;
        } else {
            atual = atual->direita;
        }
    }
    return atual == arvore->NIL ? NULL : atual;
}

//funcao de liberar a arvore
void liberar_arvore(ArvoreRN *arvore) {
    liberar_recursivo(arvore, arvore->raiz);
    free(arvore->NIL);
    free(arvore);
}

void liberar_recursivo(ArvoreRN *arvore, No* no) {
    if (no != arvore->NIL) {
        liberar_recursivo(arvore, no->esquerda);
        liberar_recursivo(arvore, no->direita);
        free(no);
    }
}

int main() {
    ArvoreRN *arvore = criar_arvore_rb();
    inserir(arvore, 10);
    inserir(arvore, 20);
    inserir(arvore, 30);
    inserir(arvore, 15);
    inserir(arvore, 25);
    inserir(arvore, 5);
    inserir(arvore, 1);
    printf("Impressao em ordem:\n");
    imprimir_em_ordem(arvore);

    printf("\n\n\n");
    printf("Teste de busca:\n");

    int valor_de_busca = 15;
    No* resultado = buscar(arvore, valor_de_busca);
    if (resultado != NULL) {
        printf("Valor %d encontrado na arvore.\n", valor_de_busca);
    } else {
        printf("Valor %d nao encontrado na arvore.\n", valor_de_busca);
    }

    printf("\n\nBuscando um elemento que nao existe:\n");
    valor_de_busca = 100;
    resultado = buscar(arvore, valor_de_busca);
    if (resultado != NULL) {
        printf("Valor %d encontrado na arvore.\n", valor_de_busca);
    } else {
        printf("Valor %d nao encontrado na arvore.\n", valor_de_busca);
    }

    liberar_arvore(arvore);
    return 0;
}