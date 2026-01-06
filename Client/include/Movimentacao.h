#include <iostream>
#include <unistd.h>
#include <termios.h>
#include <cstring>
#include "Tabuleiro.h"

using namespace std;

#define SETA_CIMA       'A'
#define SETA_BAIXO      'B'
#define SETA_DIREITA    'C'
#define SETA_ESQUERDA   'D'
#define ENTER           10

class Movimentacao
{
private:
    static struct termios orig_termios;
    Tabuleiro*   tab;
    Jogada*      j;

public:
    Movimentacao(Tabuleiro* tab, Jogada* j);
    ~Movimentacao();

    void ativaModoRaw();
    static void desativaModoRaw();

    void selecionarPosicao();
};
