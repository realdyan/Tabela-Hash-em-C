#include <stdio.h>
#include <stdlib.h>
#include <string.h>

 // Define Tamanho fixo da tabela hash
#define TAMANHO_TABELA 10   
/*
-------------------------------------------------
 Estrutura 1: Tabela hash com encadeamento(chaining)
-------------------------------------------------
*/

// Nó da lista ligada usada para encadeamento
// [PONTO DE ATENÇÃO #2]Definição do nó da lista ligada para encadeamento...
typedef struct Nodo {
    char valor[50];
    struct Nodo* proximo;
} Nodo;

// Tabela hash: vetor de ponteiros para o inicio da lista
Nodo* tabela_chaining[TAMANHO_TABELA];

// Função hash simples: soma dos valores ASCII e modulo pelo tamanho da ...
// [PONTO DE ATENÇÃO #3]função hash: trasnfora a palvra em indice da ....
int funcao_hash(const char* chave) {
    int soma = 0;
    for (int i = 0; chave[i] != '\0'; i++) {
        soma += chave[i];
    }
    return soma % TAMANHO_TABELA;
}

// Inserção com encadeamento
// [PONTO DE ATENÇÃO #4]função de inserção com encadeamento...
void inserir_chaining(const char* valor) {
    int indice = funcao_hash(valor);
    Nodo* novo = (Nodo*)malloc(sizeof(Nodo));
    strcpy(novo->valor, valor);
    novo->proximo = tabela_chaining[indice];
    tabela_chaining[indice] = novo;
}

// Busca com encadeamento
// [PONTO DE ATENÇÃO #5]função de busca: busca elementos na lista ligada (chaining)...
Nodo* buscar_chaining(const char* valor) {
    int indice = funcao_hash(valor);
    Nodo* atual = tabela_chaining[indice];
    while (atual != NULL) {
        if (strcmp(atual->valor, valor) == 0) { 
            return atual; // Encontrado
        }
        atual = atual->proximo;
    }
    return NULL; // Não encontrado
}

// Remoção com encadeamento
// [PONTO DE ATENÇÃO #6]função de remoção: remove  na lista ligada (chaining)...
void remover_chaining(const char* valor) {
    int indice = funcao_hash(valor);
    Nodo* atual = tabela_chaining[indice];
    Nodo* anterior = NULL;
    while (atual != NULL) {
        if (strcmp(atual->valor, valor) == 0) {
            if (anterior == NULL) {
                tabela_chaining[indice] = atual->proximo;
            } else {
                anterior->proximo = atual->proximo;
            }
            free(atual);
            printf("Elemento '%s' removido com sucesso.\n", valor);
            return;
        }
        anterior = atual;
        atual = atual->proximo;
    }
    printf("Elemento '%s' não encontrado para remoção.\n", valor);
}


// Visualização da tabela hash com encadeamento
// [PONTO DE ATENÇÃO #7]função de visualização: mostra a tabela hash com encadeamento...
void mostrar_chaining() {
    printf("Tabela Hash (chaining):\n");
    for (int i = 0; i < TAMANHO_TABELA; i++) {
        printf("Índice %d: ", i);
        Nodo* atual = tabela_chaining[i];
        while (atual != NULL) {
            printf("%s -> ", atual->valor);
            atual = atual->proximo;
        }
        printf("NULL\n");
    }
}


/*
-------------------------------------------------
 Estrutura 2: Tabela Hash com Sondagem Linear
-------------------------------------------------
*/

// Estrutura de entrada para sondagem linear
typedef struct {
    char valor[50];
    int ocupado; // 0 = livre, 1 = ocupado  
} Entrada;

Entrada tabela_linear[TAMANHO_TABELA];


// Inserção com sondagem linear
// [PONTO DE ATENÇÃO #4]função de inserção com sondagem linear LOGICA PAR ASONDAGEM LINER
void inserir_linear(const char* valor) {
    int indice = funcao_hash(valor);
    for (int i = 0; i < TAMANHO_TABELA; i++) {
        int pos = (indice + i) % TAMANHO_TABELA;
        if (tabela_linear[pos].ocupado == 0 || tabela_linear[pos].ocupado == -1) {
            strcpy(tabela_linear[pos].valor, valor);
            tabela_linear[pos].ocupado = 1;
            return;
        }
    }
    printf("Tabela cheia, não é possível inserir '%s'.\n", valor);
}

// Busca com sondagem linear
// [PONTO DE ATENÇÃO #5]função de busca com sondagem linear LOGICA PARA SONDAEM LINEAR
int buscar_linear(const char* valor) {
    int indice = funcao_hash(valor);
    for (int i = 0; i < TAMANHO_TABELA; i++) {
        int pos = (indice + i) % TAMANHO_TABELA;
        if (tabela_linear[pos].ocupado == 0) {
            return -1; // Não encontrado
        }
        if (tabela_linear[pos].ocupado == 1 && strcmp(tabela_linear[pos].valor, valor) == 0) {
            return pos; // Encontrado
        }
    }
    return -1; // Não encontrado
}

// Visualização da tabela com sondagem linear
// [PONTO DE ATENÇÃO #7]função de visualização: mostra a tabela hash com sondagem linear..
void mostrar_linear() {
    printf("Tabela Hash (Linear Probing):\n");
    for (int i = 0; i < TAMANHO_TABELA; i++) {
        if (tabela_linear[i].ocupado == 1) {
            printf("Índice %d: %s\n", i, tabela_linear[i].valor);
        } else if (tabela_linear[i].ocupado == -1) {
            printf("Índice %d: REMOVIDO\n", i);
        } else {
            printf("Índice %d: LIVRE\n", i);
        }
    }
}


// Remoção com sondagem linear
// [PONTO DE ATENÇÃO #6]função de remoção: remove por marcação na tabela..
void remover_linear(const char* valor) {
    int pos = buscar_linear(valor);
    if (pos == -1) {
        printf("'%s' Não encontrado para remoção (linear).\n", valor);
        return;
    }
    tabela_linear[pos].ocupado = -1; // Marca como removido
    printf("Elemento '%s'(linear) removido com sucesso.\n", valor);
    }


// ========== FUNÇÃO PRINCIPAL(MAIN) ==========
int main() {
    // Inicializa as tabelas
    for (int i = 0; i < TAMANHO_TABELA; i++) {
        tabela_chaining[i] = NULL;
        tabela_linear[i].ocupado = 0; // Marca como livre
    }

    // Palavras de exemplo
    const char* palavras[] = { 
        "Ana", "Bruno", "Carlos", "Amanda", "Paulo",
        "Lucas", "Marina", "Joana", "Roberto", "Clara", "Daniel"
    };

    int n = sizeof(palavras) / sizeof(palavras[0]);

    // Inserção nas duas taelas
    for (int i = 0; i < n; i++) {
        inserir_chaining(palavras[i]);
        inserir_linear(palavras[i]);
    }

    // Visualização das tabelas
    mostrar_chaining();
    mostrar_linear();

    // Busca por alguns nomes
    printf("\nBuscando 'Bruno' (chaining): %s\n", buscar_chaining("Bruno") ? "Encontrado" : "Não encontrado");
    printf("\nBuscando 'Joana' (linear): %s\n", buscar_linear("Joana") ? "Encontrado" : "Não encontrado");
    printf("\nBuscando 'Felipe' (chaining): %s\n", buscar_chaining("Felipe") ? "Encontrado" : "Não encontrado");
    
    // Remoção de alguns nomes
    remover_chaining("Carlos");
    remover_linear("Carlos"); // Teste de não existente 
    remover_chaining("Zeca");
    remover_linear("Zeca"); // Teste de não existente

    // Visualização final das tabelas
    mostrar_chaining();
    mostrar_linear();

    // Liberação de memória para tabela chaining
    for (int i = 0; i < TAMANHO_TABELA; i++) {
        Nodo* atual = tabela_chaining[i];
        while (atual != NULL) {
            Nodo* temp = atual;
            atual = atual->proximo;
            free(temp);
        }
    }

    
    
    
    return 0;
}