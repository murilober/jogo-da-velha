# jogo-da-velha
Documento de Projeto (Artefato de Entrega) 

Integrantes do Grupo 
 - Massilon Marques
 - Matheus Marques 
 - Murilo Bermond

Jogo da Velha
Este é um jogo da velha, implementado em C onde o player compete contra um computador com inteligência artificial. O computador utiliza o algoritmo minimax para tomar decisões, tornando-o praticamente imbatível.

Estratégia do Computador

O computador utiliza o algoritmo minimax, para determinar a melhor jogada possível. Este algoritmo funciona da seguinte forma:

Funcionamento do Algoritmo

1. Exploração Completa: O algoritmo simula todas as jogadas possíveis até o final do jogo.
2. Árvore de Decisão: Cria uma árvore onde cada nó representa um estado do tabuleiro.
3. Avaliação Recursiva: Cada estado é avaliado retroativamente.

Processo de Decisão
1. Para cada jogada possível do computador:
- Simula a jogada.
- Chama recursivamente minimax para avaliar as respostas do jogador.
- Desfaz a jogada (backtracking).
2. O computador escolhe a jogada que leva ao maior valor mínimo possível
- Assume que o jogador sempre fará a melhor jogada possível.



Otimizações Implementadas

- Poda alfa-beta (implícita no design): Não explora ramos que não podem melhorar a situação atual. 
- Verificação terminal: Para a recursão quando encontra um estado final (Vitória/Empate).