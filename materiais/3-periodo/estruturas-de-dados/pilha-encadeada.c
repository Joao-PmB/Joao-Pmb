#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

// Registro do Livro aqui
typedef struct {
    char* titulo;
    char* autor;
    char* editora;
} Livro;

Livro* criarLivro(void) {
    Livro* l = (Livro*) malloc(sizeof(Livro));
    char buf[256];

    printf("  Titulo  : ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    l->titulo = strdup(buf);

    printf("  Autor   : ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    l->autor = strdup(buf);

    printf("  Editora : ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    l->editora = strdup(buf);

    return l;
}

void mostrarLivro(Livro* l) {
    if (!l) return;
    printf("  Titulo  : %s\n", l->titulo);
    printf("  Autor   : %s\n", l->autor);
    printf("  Editora : %s\n", l->editora);
}

// Registro do No
typedef struct No {
    Livro*     dados;
    struct No* prox;
} No;

No* montaNo(Livro* l) {
    No* n = (No*) malloc(sizeof(No));
    n->dados = l;
    n->prox  = NULL;
    return n;
}

Livro* desmontaNo(No* n) {
    Livro* l = n->dados;
    free(n);
    return l;
}

// Registro Pilha
typedef struct {
    No* topo;
    int qde;
} Pilha;

Pilha* criarPilha(void) {
    Pilha* p = (Pilha*) malloc(sizeof(Pilha));
    p->topo = NULL;
    p->qde  = 0;
    return p;
}

int vazia(Pilha* p) {
    return p->topo == NULL;
}

int empilha(Pilha* p, Livro* l) {
    No* n = montaNo(l);
    n->prox = p->topo;
    p->topo = n;
    p->qde++;
    return 1;
}

Livro* desempilha(Pilha* p) {
    if (vazia(p)) return NULL;
    No* n = p->topo;
    p->topo = n->prox;
    p->qde--;
    return desmontaNo(n);
}

void mostrarPilha(Pilha* p) {
    if (vazia(p)) { printf("  Pilha vazia.\n"); return; }
    printf("  Livros na pilha (%d):\n", p->qde);
    No* atual = p->topo;
    int i = 1;
    while (atual) {
        printf("\n  [%d]\n", i++);
        mostrarLivro(atual->dados);
        atual = atual->prox;
    }
}

void destruirPilha(Pilha* p) {
    while (!vazia(p)) {
        Livro* l = desempilha(p);
        free(l->titulo);
        free(l->autor);
        free(l->editora);
        free(l);
    }
    free(p);
}

// Programa TestaPilha
void menu(Pilha* obj) {
    int opcao;
    do {
        printf("\n===== MENU =====\n");
        printf("1. Empilhar livro\n");
        printf("2. Desempilhar livro\n");
        printf("3. Mostrar pilha\n");
        printf("4. Verificar se esta vazia\n");
        printf("0. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1: {
                printf("Dados do livro:\n");
                Livro* item = criarLivro();
                empilha(obj, item);
                printf("Livro empilhado.\n");
                break;
            }
            case 2: {
                Livro* item = desempilha(obj);
                if (!item) {
                    printf("Pilha vazia!\n");
                } else {
                    printf("Livro desempilhado:\n");
                    mostrarLivro(item);
                    free(item->titulo);
                    free(item->autor);
                    free(item->editora);
                    free(item);
                }
                break;
            }
            case 3:
                mostrarPilha(obj);
                break;
            case 4:
                printf("Pilha %s vazia.\n", vazia(obj) ? "esta" : "nao esta");
                break;
            case 0:
                printf("Encerrando...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
}

int main(void) {
    setlocale(LC_ALL, "");

    Pilha* obj = criarPilha();
    menu(obj);
    destruirPilha(obj);
    return 0;
}