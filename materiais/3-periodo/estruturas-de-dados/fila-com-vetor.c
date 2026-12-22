#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

// REGISTRO dO CLIENTE
typedef struct {
    char*   nome;
    char*   endereco;
    char*   telefone;
    int     idade;
    double  peso;
} Cliente;

// REGISTRO FILA AQUI
typedef struct {
    int       capacidade;
    int       final;
    Cliente** vetor;
} Fila;

// FUNÇÕES CLIENTE 
Cliente* criarCliente(void) {
    Cliente* c = (Cliente*) malloc(sizeof(Cliente));
    if (!c) { fprintf(stderr, "Erro: sem memória para Cliente.\n"); return NULL; }

    char buf[256];

    printf("  Nome      : ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    c->nome = strdup(buf);

    printf("  Endereço  : ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    c->endereco = strdup(buf);

    printf("  Telefone  : ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    c->telefone = strdup(buf);

    printf("  Idade     : ");
    scanf("%d", &c->idade);
    getchar();

    printf("  Peso (kg) : ");
    scanf("%lf", &c->peso);
    getchar();

    return c;
}

void exibirCliente(Cliente* c) {
    if (!c) { printf("  [cliente nulo]\n"); return; }
    printf("  Nome      : %s\n", c->nome);
    printf("  Endereço  : %s\n", c->endereco);
    printf("  Telefone  : %s\n", c->telefone);
    printf("  Idade     : %d\n", c->idade);
    printf("  Peso      : %.2f kg\n", c->peso);
}

static void liberarCliente(Cliente* c) {
    if (!c) return;
    free(c->nome);
    free(c->endereco);
    free(c->telefone);
    free(c);
}

// FUNÇÕES  DE FILA
Fila* criarFilaVazia(int capacidade) {
    if (capacidade < 2) { fprintf(stderr, "Erro: capacidade mínima é 2.\n"); return NULL; }
    Fila* f = (Fila*) malloc(sizeof(Fila));
    if (!f) { fprintf(stderr, "Erro: sem memória para Fila.\n"); return NULL; }
    f->capacidade = capacidade;
    f->final      = 0;
    f->vetor      = (Cliente**) malloc(sizeof(Cliente*) * capacidade);
    if (!f->vetor) { fprintf(stderr, "Erro: sem memória para vetor.\n"); free(f); return NULL; }
    return f;
}

int filaVazia(Fila* f) { return f->final == 0; }
int filaCheia(Fila* f) { return f->final == f->capacidade; }

int enfileirar(Fila* f, Cliente* c) {
    if (filaCheia(f)) return 0;
    f->vetor[f->final++] = c;
    return 1;
}

Cliente* desenfileirar(Fila* f) {
    if (filaVazia(f)) return NULL;
    Cliente* removido = f->vetor[0];
    for (int i = 0; i < f->final - 1; i++)
        f->vetor[i] = f->vetor[i + 1];
    f->final--;
    return removido;
}

void liberarFila(Fila* f) {
    if (!f) return;
    for (int i = 0; i < f->final; i++) liberarCliente(f->vetor[i]);
    free(f->vetor);
    free(f);
}

// PROGRAMA TESTA FILA
int main(void) {
    setlocale(LC_ALL, "");   //para nao dar erro na acentuação

    Fila*    fila;
    Cliente* aux;
    int      capacidade;

    printf("=== Teste de Fila com Vetor ===\n\n");
    printf("Informe a capacidade da fila (>= 2): ");
    scanf("%d", &capacidade);
    getchar();

    fila = criarFilaVazia(capacidade);
    if (!fila) return 1;

    int opcao;
    do {
        printf("\n--- MENU ---\n");
        printf("1. Enfileirar cliente\n");
        printf("2. Desenfileirar cliente\n");
        printf("3. Verificar se fila está vazia\n");
        printf("4. Verificar se fila está cheia\n");
        printf("5. Exibir todos os clientes na fila\n");
        printf("0. Sair\n");
        printf("Opção: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                if (filaCheia(fila)) {
                    printf("Fila cheia! Não é possível enfileirar.\n");
                } else {
                    printf("Dados do novo cliente:\n");
                    aux = criarCliente();
                    if (enfileirar(fila, aux))
                        printf("Cliente enfileirado com sucesso.\n");
                }
                break;
            case 2:
                aux = desenfileirar(fila);
                if (!aux) {
                    printf("Fila vazia! Nenhum cliente para remover.\n");
                } else {
                    printf("Cliente removido:\n");
                    exibirCliente(aux);
                    liberarCliente(aux);
                }
                break;
            case 3:
                printf("Fila %s vazia.\n", filaVazia(fila) ? "está" : "não está");
                break;
            case 4:
                printf("Fila %s cheia.\n", filaCheia(fila) ? "está" : "não está");
                break;
            case 5:
                if (filaVazia(fila)) {
                    printf("A fila está vazia.\n");
                } else {
                    printf("Clientes na fila (%d/%d):\n", fila->final, fila->capacidade);
                    for (int i = 0; i < fila->final; i++) {
                        printf("\n[%d]\n", i + 1);
                        exibirCliente(fila->vetor[i]);
                    }
                }
                break;
            case 0:
                printf("Encerrando...\n");
                break;
            default:
                printf("Opção inválida.\n");
        }
    } while (opcao != 0);

    liberarFila(fila);
    return 0;
}