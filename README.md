# 🎮 BREAKOUT

<div align="center">

Um clássico dos jogos de arcade desenvolvido em C

<img src="https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white" /> <img src="https://img.shields.io/badge/Raylib-000000?style=for-the-badge&logo=raylib&logoColor=white" /> <img src="https://img.shields.io/badge/Status-Concluído-2563EB?style=for-the-badge" />

Destrua os blocos, acumule pontos e tente alcançar a maior pontuação!

</div>

## 👾 Sobre o projeto

    O Breakout é um jogo inspirado no clássico arcade de mesmo nome, desenvolvido em linguagem C 
    com o auxílio da biblioteca Raylib.

    O objetivo é controlar uma plataforma para rebater uma bolinha e destruir todos os blocos presentes
    na tela,
    acumulando pontos e evitando perder todas as vidas.

    O projeto foi desenvolvido com foco na aplicação prática de conceitos de programação, 
    organização de código e desenvolvimento de jogos.

## ✨ Funcionalidades

    🎯 Destruição de blocos
    🏓 Movimentação
    ❤️ Sistema de vidas
    🏆 Pontuação
    ⚡ Power-up
    🚀 Dificuldade progressiva
    🥇 Vitória e derrota

## 🎮 Controles

<div align="center">

⬅️ Movimentar para a esquerda

➡️ Movimentar para a direita

[SPACE] Iniciar ou continuar a partida

</div>

## 🛠️ Tecnologias

<div align="center">

<img src="https://skillicons.dev/icons?i=c,git,github" />

<br/>

<img src="https://img.shields.io/badge/Raylib-00599C?style=flat-square" /> <img src="https://img.shields.io/badge/Makefile-2563EB?style=flat-square" />

</div>

## 📂 Estrutura do projeto

breakout/
│
├── src/
│   ├── include/
│   ├── Alvo.c
│   ├── Bolinha.c
│   ├── GameWindow.c
│   ├── GameWorld.c
│   ├── Jogador.c
│   ├── ResourceManager.c
│   └── main.c
│
├── resources/
│   ├── images/
│   ├── musics/
│   └── sfx/
│
├── lib/
│   ├── linux_amd64/
│   ├── macos/
│   ├── wasm/
│   └── win64_mingw-w64/
│
├── Makefile
├── build.sh
├── build.bat
├── build.ps1
└── buildMacOS.sh

## ⚙️ Como executar

#### Pré-requisitos

    Compilador GCC.
    Biblioteca Raylib.
    GNU Make (opcional).

#### Windows

Com o ambiente MinGW-w64 configurado, execute:

    ./build.bat

Também é possível utilizar:

    make compile
    make run

#### Linux

Execute os seguintes comandos no terminal:

    chmod +x build.sh
    ./build.sh

Limpar arquivos compilados

    make clean

## 🧠 Conhecimentos aplicados

    Programação estruturada em C.
    Organização modular com arquivos .c e .h.
    Estruturas de dados (struct).
    Alocação dinâmica de memória.
    Detecção e tratamento de colisões.
    Manipulação de coordenadas e vetores.
    Controle de estados de jogo.
    Utilização de delta time.
    Desenvolvimento de interfaces gráficas com Raylib.

## 👨‍💻 Desenvolvedor

#### Lucas Barcellos

Estudante de Ciência da Computação no IFSP, interessado em desenvolvimento de software e em aprimorar continuamente meus conhecimentos em programação.

⭐ Se você gostou do projeto, considere deixar uma estrela no repositório!

<div align="center">

<a href="https://github.com/barcellosz">
  <img src="https://img.shields.io/badge/GitHub-barcellosz-181717?style=for-the-badge&logo=github&logoColor=white" />
</a>

<a href="https://www.linkedin.com/in/lucas-barcellos-dos-santos-bba83a406/">
  <img src="https://img.shields.io/badge/LinkedIn-Lucas%20Barcellos-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white" />
</a>

</div>
