#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

// Registro Contato aqui
typedef struct {
    char* nome;
    char* endereco;
    long long cpf;
} Contato;

Contato* criarContato(void) {
    Contato* c = (Contato*) malloc(sizeof(Contato));
    if (!c) { fprintf(stderr, "Erro: sem memoria para Contato.\n"); return NULL; }

    char buf[256];

    printf("  Nome      : ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    c->nome = strdup(buf);

    printf("  Endereco  : ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    c->endereco = strdup(buf);

    printf("  CPF       : ");
    scanf("%lld", &c->cpf);
    getchar();

    return c;
}

void mostrarContato(Contato* c) {
    if (!c) { printf("  [contato nulo]\n"); return; }
    printf("  Nome      : %s\n", c->nome);
    printf("  Endereco  : %s\n", c->endereco);
    printf("  CPF       : %011lld\n", c->cpf);
}

void destruirContato(Contato* c) {
    if (!c) return;
    free(c->nome);
    free(c->endereco);
    free(c);
}

// Registro da Lista
typedef struct {
    int       ultimo;
    int       capacidade;
    Contato** vetor;
} Lista;

Lista* criarLista(int capacidade) {
    if (capacidade < 1) { fprintf(stderr, "Erro: capacidade minima e 1.\n"); return NULL; }
    Lista* l = (Lista*) malloc(sizeof(Lista));
    if (!l) { fprintf(stderr, "Erro: sem memoria para Lista.\n"); return NULL; }
    l->capacidade = capacidade;
    l->ultimo     = -1;
    l->vetor      = (Contato**) malloc(sizeof(Contato*) * capacidade);
    if (!l->vetor) { fprintf(stderr, "Erro: sem memoria para vetor.\n"); free(l); return NULL; }
    return l;
}

void destruirLista(Lista* l) {
    if (!l) return;
    for (int i = 0; i <= l->ultimo; i++) destruirContato(l->vetor[i]);
    free(l->vetor);
    free(l);
}

int listaVazia(Lista* l) { return l->ultimo == -1; }
int listaCheia(Lista* l) { return l->ultimo == l->capacidade - 1; }

int insereFinal(Lista* l, Contato* c) {
    if (listaCheia(l)) return 0;
    l->vetor[++l->ultimo] = c;
    return 1;
}

Contato* retira(Lista* l, Contato* c) {
    if (listaVazia(l)) return NULL;
    for (int i = 0; i <= l->ultimo; i++) {
        if (l->vetor[i] == c) {
            Contato* removido = l->vetor[i];
            for (int j = i; j < l->ultimo; j++)
                l->vetor[j] = l->vetor[j + 1];
            l->ultimo--;
            return removido;
        }
    }
    return NULL;
}

Contato* pesquisa(Lista* l, Contato* chave) {
    for (int i = 0; i <= l->ultimo; i++)
        if (l->vetor[i]->cpf == chave->cpf)
            return l->vetor[i];
    return NULL;
}

void mostraLista(Lista* l) {
    if (listaVazia(l)) { printf("  Lista vazia.\n"); return; }
    printf("  Contatos na lista (%d/%d):\n", l->ultimo + 1, l->capacidade);
    for (int i = 0; i <= l->ultimo; i++) {
        printf("\n  [%d]\n", i + 1);
        mostrarContato(l->vetor[i]);
    }
}

// Programa do TestaListaa;
void menu(Lista* objLista) {
    int opcao;
    do {
        printf("\n===== MENU =====\n");
        printf("1. Inserir contato no final\n");
        printf("2. Remover contato por CPF\n");
        printf("3. Pesquisar contato por CPF\n");
        printf("4. Mostrar todos os contatos\n");
        printf("5. Verificar se lista esta vazia\n");
        printf("6. Verificar se lista esta cheia\n");
        printf("0. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                if (listaCheia(objLista)) {
                    printf("Lista cheia! Nao e possivel inserir.\n");
                } else {
                    printf("Dados do novo contato:\n");
                    Contato* c = criarContato();
                    if (insereFinal(objLista, c))
                        printf("Contato inserido com sucesso.\n");
                }
                break;

            case 2: {
                printf("CPF do contato a remover: ");
                Contato chave;
                scanf("%lld", &chave.cpf);
                getchar();
                Contato* encontrado = pesquisa(objLista, &chave);
                if (!encontrado) {
                    printf("Contato nao encontrado.\n");
                } else {
                    Contato* removido = retira(objLista, encontrado);
                    printf("Contato removido:\n");
                    mostrarContato(removido);
                    destruirContato(removido);
                }
                break;
            }

            case 3: {
                printf("CPF do contato a pesquisar: ");
                Contato chave;
                scanf("%lld", &chave.cpf);
                getchar();
                Contato* encontrado = pesquisa(objLista, &chave);
                if (!encontrado)
                    printf("Contato nao encontrado.\n");
                else {
                    printf("Contato encontrado:\n");
                    mostrarContato(encontrado);
                }
                break;
            }

            case 4:
                mostraLista(objLista);
                break;

            case 5:
                printf("Lista %s vazia.\n", listaVazia(objLista) ? "esta" : "nao esta");
                break;

            case 6:
                printf("Lista %s cheia.\n", listaCheia(objLista) ? "esta" : "nao esta");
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

    int capacidade;
    printf("=== Lista de Contatos com Vetor ===\n\n");
    printf("Informe a capacidade da lista: ");
    scanf("%d", &capacidade);
    getchar();

    Lista* objLista = criarLista(capacidade);
    if (!objLista) return 1;

    menu(objLista);

    destruirLista(objLista);
    return 0;
}