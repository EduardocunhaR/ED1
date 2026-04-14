#include <stdio.h>
#include <stdlib.h>
#include <math.h> // Necessário para usar a função abs()
#include "Stack.h" // As ferramentas do TAD do professor

int main() {
    int n, valor;
    
    // 1. Criando as pilhas usando a função do professor (retorna ponteiros)
    Stack* pilhaA = Stack_create();
    Stack* pilhaB = Stack_create();

    // Lê a quantidade inicial
    if (scanf("%d", &n) != 1) return 0; 

    // Lê os números e guarda na Pilha A
    for (int i = 0; i < n; i++) {
        scanf("%d", &valor);
        Stack_push(pilhaA, valor); 
    }

    // --- O MOTOR PRINCIPAL DO JOGO ---
    while (n > 1) {
        
        // Passo 1: Tombo Silencioso (Inverte a Pilha A para a Pilha B)
        while (!Stack_empty(pilhaA)) {
            int carta_movida;
            Stack_pop(pilhaA, &carta_movida); // O pop tira de A e guarda na variável
            Stack_push(pilhaB, carta_movida); // O push joga a variável em B
        }

        // Passo 2: A Fábrica de Subtrações
        int anterior;
        Stack_pop(pilhaB, &anterior); // Puxa a primeira e guarda em 'anterior'
        printf("%d", anterior);

        int atual, resultado;
        
        // Processa o resto da pilha
        while (!Stack_empty(pilhaB)) {
            Stack_pop(pilhaB, &atual); // Puxa a próxima para 'atual'
            printf(" %d", atual);
            
            // Faz a conta e joga o resultado na Pilha A
            resultado = abs(anterior - atual);
            Stack_push(pilhaA, resultado);
            
            // Passa o bastão para a próxima conta
            anterior = atual;
        }
        
        printf("\n"); // Fim do turno
        n--; // Diminui a quantidade de elementos
    }

    // --- FIM DE JOGO ---
    if (!Stack_empty(pilhaA)) {
        int ultimo;
        Stack_pop(pilhaA, &ultimo);
        printf("%d\n", ultimo);
    }

    // 3. Destruindo as pilhas (Boa prática para devolver a memória ao computador)
    Stack_destroy(pilhaA);
    Stack_destroy(pilhaB);

    return 0;
}