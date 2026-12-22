// Controle de estoque de um supermercado.
// Cadastra produtos, salva em arquivo texto e lê de volta para um vetor.
//Aluno: João Pedro de Moraes Barros

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MAX_PRODUTOS 50
#define NOME_ARQUIVO "estoque.txt"

// Aqui são os dados de cada produto do estoque
typedef struct {
    char nome[50];
    int quantidade;
    float preco;
} Produto;

void gerarArquivoPeloUsuario();
int lerArquivoParaVetor(Produto lista[]);
void mostrarVetorNaTela(Produto lista[], int qtd);
void salvarVetorNoArquivo(Produto lista[], int qtd);

int main() {
    Produto estoque[MAX_PRODUTOS];
    int totalProdutos = 0;

    printf("============================================\n");
    printf("        SUPERMERCADO TEM D' TUDO            \n");
    printf("      Sistema de Controle de Estoque        \n");
    printf("============================================\n\n");

    printf("->Gerando dados iniciais e gravando no arquivo '%s'...\n", NOME_ARQUIVO);
    gerarArquivoPeloUsuario();

    
    totalProdutos = lerArquivoParaVetor(estoque);
    
    if (totalProdutos > 0) {
        printf("~~Concluído!!! %d produtos carregados no vetor de registros.~~\n", totalProdutos);
    } else {
        printf("~~Aviso: Nenhum produto foi carregado.~~\n");
    }

    mostrarVetorNaTela(estoque, totalProdutos);

    printf("\n->Salvando o vetor de registros de volta no arquivo...\n");
    salvarVetorNoArquivo(estoque, totalProdutos);
    printf("-> Processo concluido.\n");

    printf("\nPrograma finalizado. Pressione Enter para sair do prograsma ai.");
    getchar(); 
    getchar();
    
    return 0;
}

// Vai perguntar os produtos ao usuário e grava no arquivo (sobrescreve o anterior)
void gerarArquivoPeloUsuario() {
    FILE *arq = fopen(NOME_ARQUIVO, "w");
    int qtd, i;
    Produto temp; 

    if (arq == NULL) {
        printf("Erro critico: Nao foi possivel criar o arquivo!\n");
        exit(1);
    }

    printf("Quantos produtos deseja cadastrar agora? ");
    scanf("%d", &qtd);

    for (i = 0; i < qtd; i++) {
        printf("\n--- Produto %d ---\n", i + 1);
        printf("Nome (sem espacos): ");
        scanf("%s", temp.nome); 
        printf("Quantidade: ");
        scanf("%d", &temp.quantidade);
        printf("Preco: ");
        scanf("%f", &temp.preco);

        fprintf(arq, "%s %d %.2f\n", temp.nome, temp.quantidade, temp.preco);
    }

    fclose(arq);
    printf("-> Dados iniciais gravados com sucesso.\n");
}

// Esse carrega o arquivo no vetor e retorna quantos produtos foram lidos
int lerArquivoParaVetor(Produto lista[]) {
    FILE *arq = fopen(NOME_ARQUIVO, "r");
    int i = 0;

    if (arq == NULL) {
        printf("Erro: Arquivo nao encontrado!\n");
        
        return 0;
    }

    while (fscanf(arq, "%s %d %f", lista[i].nome, &lista[i].quantidade, &lista[i].preco) != EOF) {
        i++;
        if (i >= MAX_PRODUTOS) break; 
    }

    fclose(arq);
    return i; 
}

// Imprime os produtos em formato de tabela
void mostrarVetorNaTela(Produto lista[], int qtd) {
    printf("\n--- CONTEUDO DO VETOR NA MEMORIA (PARA VISUALIZACAO NA TELA) ---\n");
    printf("--------------------------------------------\n");
    printf("%-20s | %-10s | %-10s\n", "PRODUTO", "QTD", "PRECO");
    printf("--------------------------------------------\n");
    
    for (int i = 0; i < qtd; i++) {
        printf("%-20s | %-10d | R$ %-9.2f\n", lista[i].nome, lista[i].quantidade, lista[i].preco);
    }
    printf("--------------------------------------------\n");
}

// Grava o conteúdo do vetor de volta no arquivo
void salvarVetorNoArquivo(Produto lista[], int qtd) {
    FILE *arq = fopen(NOME_ARQUIVO, "w");
    
    if (arq == NULL) {
        printf("Erro ao abrir arquivo para salvar.\n");
        
        return;
    }

    for (int i = 0; i < qtd; i++) {
        fprintf(arq, "%s %d %.2f\n", lista[i].nome, lista[i].quantidade, lista[i].preco);
    }

    fclose(arq);
}