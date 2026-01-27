cub3d - Raycasting Engine in C





























Um motor gráfico 3D inspirado no clássico Wolfenstein 3D, desenvolvido do zero em linguagem C utilizando a biblioteca SDL3. Este projeto implementa o algoritmo DDA (Digital Differential Analyzer) para renderização em tempo real.

🚀 Funcionalidades

•
Motor de Raycasting: Renderização 3D a partir de um mapa 2D.

•
Algoritmo DDA: Detecção de colisão de raios otimizada.

•
Movimentação Fluida: Sistema de colisão que permite deslizar pelas paredes.

•
Arquitetura Modular: Código organizado em módulos (Engine, Player, Map, Main).

•
Otimização: Pré-cálculo de funções trigonométricas e encapsulamento de dados em structs.

🛠️ Tecnologias Utilizadas

•
Linguagem C: Foco em performance e gerenciamento de memória.

•
SDL3: Manipulação de janelas, eventos e buffer de pixels.

•
Matemática Vetorial: Rotação de câmera e projeção de perspectiva.

📦 Como Compilar e Rodar

Pré-requisitos

•
Compilador GCC (MinGW no Windows).

•
Biblioteca SDL3 instalada.

Compilação

No terminal, utilize o Makefile incluso:


mingw32-make



Ou compile diretamente via GCC:


gcc src/*.c -o cub3d.exe -I"./include" -lSDL3 -lm



Execução

Certifique-se de que o arquivo SDL3.dll está na pasta raiz e execute:

./cub3d.exe



📂 Estrutura do Projeto

•
include/: Arquivos de cabeçalho (.h).

•
src/: Implementação dos módulos (.c).

•
obj/: Arquivos de objeto gerados na compilação.

•
Makefile: Automação do processo de build.

🎓 Aprendizados

Este projeto foi fundamental para o aprofundamento em:

1. Gerenciamento de Memória: Manipulação direta de buffers de pixels.

2. Engenharia de Software: Aplicação de padrões de modularidade e abstração em C.

3. Computação Gráfica: Entendimento prático de como motores 3D funcionam "sob o capô".




Desenvolvido por Alisson Silva como parte dos estudos em programação C.


