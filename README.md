# Jogo - Versão Final
- Universidade: UFRGS
- Disciplina: Algoritmos e Programação - Trabalho Final
- Semestre: I
- Inspiração do jogo: Donkey Kong
- Autor: Miguel Freitas da Rosa
- Engine: Raylib 6.0
- SO utilizado: Windows 11

# Instalação
    1. Raylib 6.0 (MinGW)

    Download:

    https://github.com/raysan5/raylib/releases/download/6.0/raylib-6.0_win64_mingw-w64.zip

    2. w64devkit (GCC para Windows)

    Download:

    https://github.com/skeeto/w64devkit/releases

# Instruções para compilação do jogo no Windows
- É necessário incluir as variáveis de ambiente abaixo:
    - Adicionar ao PATH o caminho do "w64devkit\bin"
    - Adicionar ao PATH o caminho do "raylib-mingw\bin"
    - Criar variável C_INCLUDE_PATH com valor do "raylib-mingw\include"
    - Criar variável LIBRARY_PATH com valor do "raylib-mingw\lib"   
- É possível compilar o jogo de forma automatizada usando tasks.json que está na pasta .vscode, e pressionando as teclas Ctrl+Shift+B