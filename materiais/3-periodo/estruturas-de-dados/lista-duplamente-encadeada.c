#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h> //depois tem q tentar resolver os erros desse locale aq

// Registro do ItemCompra aqui
typedef struct {
    char*  descricao;
    int    qde;
    double preco;
} ItemCompra;

ItemCompra* criarItemCompra(void) {
    ItemCompra* i = (ItemCompra*) malloc(sizeof(ItemCompra));
    char buf[256];

    printf("  Descricao : ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    i->descricao = strdup(buf);

    printf("  Quantidade: ");
    scanf("%d", &i->qde);
    getchar();

    printf("  Preco     : ");
    scanf("%lf", &i->preco);
    getchar();

    return i;
}

void mostrarItemCompra(ItemCompra* i) {
    if (!i) return;
    printf("  Descricao : %s\n", i->descricao);
    printf("  Quantidade: %d\n", i->qde);
    printf("  Preco     : R$ %.2f\n", i->preco);
}

// Registro do No
typedef struct No {
    ItemCompra* dados;
    struct No*  proximo;
    struct No*  anterior;
} No;

No* montarNo(ItemCompra* i) {
    No* n     = (No*) malloc(sizeof(No));
    n->dados    = i;
    n->proximo  = NULL;
    n->anterior = NULL;
    return n;
}

ItemCompra* desmontarNo(No* n) {
    ItemCompra* i = n->dados;
    free(n);
    return i;
}

// Registro da Lista
typedef struct {
    No* primeiro;
    int qde;
} Lista;

void criarLista(Lista* l) {
    l->primeiro = NULL;
    l->qde      = 0;
}

int listaVazia(Lista* l) {
    return l->primeiro == NULL;
}

void inserir(Lista* l, ItemCompra* i) {
    No* n = montarNo(i);
    n->proximo = l->primeiro;
    if (l->primeiro != NULL)
        l->primeiro->anterior = n;
    l->primeiro = n;
    l->qde++;
}

ItemCompra* retirar(Lista* l, ItemCompra* chave) {
    if (listaVazia(l)) return NULL;
    No* atual = l->primeiro;
    while (atual) {
        if (strcmp(atual->dados->descricao, chave->descricao) == 0) {
            if (atual->anterior != NULL)
                atual->anterior->proximo = atual->proximo;
            else
                l->primeiro = atual->proximo;
            if (atual->proximo != NULL)
                atual->proximo->anterior = atual->anterior;
            l->qde--;
            return desmontarNo(atual);
        }
        atual = atual->proximo;
    }
    return NULL;
}

ItemCompra* buscar(Lista* l, ItemCompra* chave) {
    No* atual = l->primeiro;
    while (atual) {
        if (strcmp(atual->dados->descricao, chave->descricao) == 0)
            return atual->dados;
        atual = atual->proximo;
    }
    return NULL;
}

void mostrarLista(Lista* l) {
    if (listaVazia(l)) { printf("  Lista vazia.\n"); return; }
    printf("  Itens na lista (%d):\n", l->qde);
    No* atual = l->primeiro;
    int i = 1;
    while (atual) {
        printf("\n  [%d]\n", i++);
        mostrarItemCompra(atual->dados);
        atual = atual->proximo;
    }
}

void destruirLista(Lista* l) {
    while (!listaVazia(l)) {
        No* n       = l->primeiro;
        l->primeiro = n->proximo;
        free(n->dados->descricao);
        free(n->dados);
        free(n);
        l->qde--;
    }
}

// Programa do TestaLista
int menu(Lista* obj) {
    int opcao;
    ItemCompra* it;
    do {
        printf("\n===== MENU =====\n");
        printf("1. Inserir item\n");
        printf("2. Retirar item\n");
        printf("3. Buscar item\n");
        printf("4. Mostrar lista\n");
        printf("5. Verificar se esta vazia\n");
        printf("0. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                printf("Dados do item:\n");
                it = criarItemCompra();
                inserir(obj, it);
                printf("Item inserido.\n");
                break;

            case 2: {
                printf("Descricao do item a retirar: ");
                ItemCompra chave;
                char buf[256];
                fgets(buf, sizeof(buf), stdin);
                buf[strcspn(buf, "\n")] = '\0';
                chave.descricao = buf;
                it = retirar(obj, &chave);
                if (!it) {
                    printf("Item nao encontrado.\n");
                } else {
                    printf("Item retirado:\n");
                    mostrarItemCompra(it);
                    free(it->descricao);
                    free(it);
                }
                break;
            }

            case 3: {
                printf("Descricao do item a buscar: ");
                ItemCompra chave;
                char buf[256];
                fgets(buf, sizeof(buf), stdin);
                buf[strcspn(buf, "\n")] = '\0';
                chave.descricao = buf;
                it = buscar(obj, &chave);
                if (!it) printf("Item nao encontrado.\n");
                else { printf("Item encontrado:\n"); mostrarItemCompra(it); }
                break;
            }

            case 4:
                mostrarLista(obj);
                break;

            case 5:
                printf("Lista %s vazia.\n", listaVazia(obj) ? "esta" : "nao esta");
                break;

            case 0:
                printf("Encerrando...\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
    
    return 0;
}

int main(void) {
    setlocale(LC_ALL, "");

    Lista obj;
    criarLista(&obj);
    menu(&obj);
    destruirLista(&obj);

    return 0;
}