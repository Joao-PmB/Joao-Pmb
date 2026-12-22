#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

// Registro do  Cliente aqui
typedef struct {
    char* nome;
    char* fone;
    char* cpf;
} Cliente;

Cliente* criarCliente(void) {
    Cliente* c = (Cliente*) malloc(sizeof(Cliente));
    char buf[256];

    printf("  Nome  : ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    c->nome = strdup(buf);

    printf("  Fone  : ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    c->fone = strdup(buf);

    printf("  CPF   : ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    c->cpf = strdup(buf);

    return c;
}

void mostrarCliente(Cliente* c) {
    if (!c) return;
    printf("  Nome  : %s\n", c->nome);
    printf("  Fone  : %s\n", c->fone);
    printf("  CPF   : %s\n", c->cpf);
}

// Registro do No
typedef struct No {
    Cliente*   dados;
    struct No* ant;
} No;

No* montarNo(Cliente* c) {
    No* n = (No*) malloc(sizeof(No));
    n->dados = c;
    n->ant   = NULL;
    return n;
}

Cliente* desmontarNo(No* n) {
    Cliente* c = n->dados;
    free(n);
    return c;
}

// Registro da Fila
typedef struct {
    No* inicio;
    No* fim;
    int qde;
} Fila;

Fila* criarFila(void) {
    Fila* f = (Fila*) malloc(sizeof(Fila));
    f->inicio = NULL;
    f->fim    = NULL;
    f->qde    = 0;
    return f;
}

int vazia(Fila* f) {
    return f->inicio == NULL;
}

void enfileirar(Fila* f, Cliente* c) {
    No* aux = montarNo(c);
    if (vazia(f)) {
        f->inicio = aux;
        f->fim    = aux;
    } else {
        f->fim->ant = aux;
        f->fim      = aux;
    }
    f->qde++;
}

Cliente* desenfileirar(Fila* f) {
    if (vazia(f)) return NULL;
    No* aux      = f->inicio;
    f->inicio    = aux->ant;
    if (f->inicio == NULL)
        f->fim = NULL;
    f->qde--;
    return desmontarNo(aux);
}

void mostrarFila(Fila* f) {
    if (vazia(f)) { printf("  Fila vazia.\n"); return; }
    printf("  Clientes na fila (%d):\n", f->qde);
    No* atual = f->inicio;
    int i = 1;
    while (atual) {
        printf("\n  [%d]\n", i++);
        mostrarCliente(atual->dados);
        atual = atual->ant;
    }
}

void destruirFila(Fila* f) {
    while (!vazia(f)) {
        Cliente* c = desenfileirar(f);
        free(c->nome);
        free(c->fone);
        free(c->cpf);
        free(c);
    }
    free(f);
}

// Registro TestaFila
void menu(Fila* objFila) {
    int opcao;
    Cliente* objCliente;
    do {
        printf("\n===== MENU =====\n");
        printf("1. Enfileirar cliente\n");
        printf("2. Desenfileirar cliente\n");
        printf("3. Mostrar fila\n");
        printf("4. Verificar se esta vazia\n");
        printf("0. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                printf("Dados do cliente:\n");
                objCliente = criarCliente();
                enfileirar(objFila, objCliente);
                printf("Cliente enfileirado.\n");
                break;

            case 2:
                objCliente = desenfileirar(objFila);
                if (!objCliente) {
                    printf("Fila vazia!\n");
                } else {
                    printf("Cliente desenfileirado:\n");
                    mostrarCliente(objCliente);
                    free(objCliente->nome);
                    free(objCliente->fone);
                    free(objCliente->cpf);
                    free(objCliente);
                }
                break;

            case 3:
                mostrarFila(objFila);
                break;

            case 4:
                printf("Fila %s vazia.\n", vazia(objFila) ? "esta" : "nao esta");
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

    Fila* objFila = criarFila();
    menu(objFila);
    destruirFila(objFila);
    return 0;
}