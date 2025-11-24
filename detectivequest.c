#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 10

// Estruturas para as pistas e suspeitos
typedef struct Pista {
    char descricao[100];
    struct Pista* esquerda;
    struct Pista* direita;
} Pista;

typedef struct Suspeito {
    char nome[50];
} Suspeito;

typedef struct HashNode {
    char pista[100];
    Suspeito suspeito;
    struct HashNode* proximo;
} HashNode;

typedef struct Sala {
    char nome[50];
    char pistaEstatica[100];
    struct Sala* esquerda;
    struct Sala* direita;
} Sala;

// Cria uma sala
Sala* criarSala(const char* nome, const char* pista) {
    Sala* novaSala = (Sala*)malloc(sizeof(Sala));
    strcpy(novaSala->nome, nome);
    strcpy(novaSala->pistaEstatica, pista);
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    return novaSala;
}

// Cria uma nova pista
Pista* inserirPista(Pista* raiz, const char* descricao) {
    if (raiz == NULL) {
        Pista* novaPista = (Pista*)malloc(sizeof(Pista));
        strcpy(novaPista->descricao, descricao);
        novaPista->esquerda = NULL;
        novaPista->direita = NULL;
        return novaPista;
    }
    if (strcmp(descricao, raiz->descricao) < 0) {
        raiz->esquerda = inserirPista(raiz->esquerda, descricao);
    } else {
        raiz->direita = inserirPista(raiz->direita, descricao);
    }
    return raiz;
}

// Função para inserir na Tabela Hash
int hashFunction(const char* pista) {
    int hash = 0;
    for (int i = 0; i < strlen(pista); i++) {
        hash += pista[i];
    }
    return hash % HASH_SIZE;
}

void inserirNaHash(HashNode* tabela[], const char* pista, const char* suspeito) {
    int index = hashFunction(pista);
    HashNode* novoNo = (HashNode*)malloc(sizeof(HashNode));
    strcpy(novoNo->pista, pista);
    strcpy(novoNo->suspeito.nome, suspeito);
    novoNo->proximo = tabela[index];
    tabela[index] = novoNo;
}

// Função para explorar as salas
void explorarSalas(Sala* sala, Pista** pistasColetadas, HashNode* tabela[]) {
    if (sala == NULL) return;

    printf("Você está na sala: %s\n", sala->nome);
    printf("Pista: %s\n", sala->pistaEstatica);

    // Coletar pista
    *pistasColetadas = inserirPista(*pistasColetadas, sala->pistaEstatica);
    inserirNaHash(tabela, sala->pistaEstatica, "Suspeito Desconhecido"); // Exemplo, a lógica real pode variar

    char escolha;
    do {
        printf("Escolha: esquerda (e), direita (d), ou sair (s): ");
        scanf(" %c", &escolha);
        if (escolha == 'e') {
            explorarSalas(sala->esquerda, pistasColetadas, tabela);
        } else if (escolha == 'd') {
            explorarSalas(sala->direita, pistasColetadas, tabela);
        }
    } while (escolha != 's');
}

// Função para verificar suspeitos
void verificarSuspeitoFinal(Pista* pistas, HashNode* tabela[], const char* suspeitoAcusado) {
    // Contar quantas pistas apontam para o suspeitoAcusado
    int contagem = 0;
    while (pistas != NULL) {
        int index = hashFunction(pistas->descricao);
        HashNode* no = tabela[index];
        while (no != NULL) {
            if (strcmp(no->suspeito.nome, suspeitoAcusado) == 0) {
                contagem++;
                break;
            }
            no = no->proximo;
        }
        pistas = pistas->esquerda; // ou andar pela árvore da maneira que desejar
    }
    
    if (contagem >= 2) {
        printf("Ac

