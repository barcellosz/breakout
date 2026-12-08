# README

# 🎮 Breakout

Um jogo inspirado no clássico **Breakout**, desenvolvido em linguagem C utilizando a biblioteca [Raylib](https://www.raylib.com/). O objetivo é controlar uma plataforma, rebater uma bolinha e destruir todos os blocos da tela sem perder todas as vidas.

---

## 🕹️ Sobre o projeto

O Breakout é um projeto desenvolvido para praticar conceitos de programação em C, lógica de jogos, detecção de colisões e manipulação de elementos gráficos.

Durante a partida, o jogador deve movimentar a plataforma para rebater a bolinha e atingir os blocos distribuídos pela tela. Cada bloco destruído contribui para a pontuação, e alguns possuem características especiais.

## ✨ Funcionalidades

- 🎯 Destruição de blocos por meio de colisões.
- 🏓 Movimentação da plataforma controlada pelo jogador.
- ❤️ Sistema de vidas, com três vidas iniciais.
- 🏆 Sistema de pontuação.
- 🎨 Blocos com diferentes cores e características.
- ⚡ Power-up que aumenta temporariamente o tamanho da plataforma.
- 🚀 Aumento progressivo da velocidade da bolinha conforme a pontuação.
- 🥇 Tela de vitória ao destruir todos os blocos.
- 💔 Tela de derrota ao perder todas as vidas.

## 🎮 Controles

| Tecla | Ação |
|:---:|---|
| ⬅️ Seta esquerda | Movimentar a plataforma para a esquerda |
| ➡️ Seta direita | Movimentar a plataforma para a direita |
| Espaço | Iniciar a partida ou continuar após perder uma vida |

## 🛠️ Tecnologias utilizadas

- **C** — Linguagem utilizada no desenvolvimento.
- **Raylib** — Biblioteca gráfica para criação e gerenciamento do jogo.
- **GCC** — Compilador utilizado para gerar o executável.
- **Makefile** — Automação do processo de compilação.

## 📂 Estrutura do projeto

```text
breakout/
│
├── src/
│   ├── include/
│   │   ├── Alvo.h
│   │   ├── Bolinha.h
│   │   ├── GameWorld.h
│   │   └── Jogador.h
│   │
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
└── README.md
```

## ⚙️ Como executar

### Pré-requisitos

- GCC (ou compilador compatível).
- Biblioteca Raylib.
- GNU Make (para utilizar o Makefile).

### Windows

Com o MinGW-w64 instalado e configurado, abra o terminal na pasta do projeto e execute:

```bash
./build.bat
```

Também é possível executar o arquivo `breakout.exe`, caso já esteja compilado.

### Linux

Abra o terminal na pasta do projeto e execute:

```bash
chmod +x build.sh
./build.sh
```

### Compilação com Makefile

O projeto também disponibiliza um Makefile com comandos para facilitar o desenvolvimento:

```bash
make compile
```

Para executar a versão compilada:

```bash
make run
```

Para limpar os arquivos gerados:

```bash
make clean
```

## 🧠 Conceitos aplicados

Durante o desenvolvimento, foram utilizados conceitos importantes da programação:

- Programação estruturada em linguagem C.
- Organização do código em arquivos `.c` e `.h`.
- Estruturas (`struct`) para representar os elementos do jogo.
- Alocação dinâmica de memória.
- Detecção e resolução de colisões.
- Manipulação de vetores e coordenadas.
- Controle de estados do jogo.
- Atualização de elementos utilizando delta time.

---

## 👨‍💻 Desenvolvedor

**Lucas Barcellos**

Estudante de Ciência da Computação no IFSP, interessado em desenvolvimento de software e em aprimorar continuamente meus conhecimentos em programação.

📌 [GitHub](https://github.com/barcellosz)

---

⭐ Se você gostou do projeto, considere deixar uma estrela no repositório!