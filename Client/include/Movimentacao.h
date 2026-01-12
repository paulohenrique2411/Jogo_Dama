#include <iostream>
#include <unistd.h>
#include <termios.h>
#include <cstring>
#include "Tabuleiro.h"
#include "Mensagem.h"
#include "Conexao_cli.h"

using namespace std;

#define SETA_CIMA       'A'
#define SETA_BAIXO      'B'
#define SETA_DIREITA    'C'
#define SETA_ESQUERDA   'D'
#define ENTER           10

class Movimentacao : public Mensagem
{
private:
    static struct termios orig_termios;
    Tabuleiro*   tab;
    Jogada*      j;
    Conexao*     c;

public:
    Movimentacao(Tabuleiro* tab, Jogada* j, Conexao* c);
    ~Movimentacao();

    void ativaModoRaw();
    static void desativaModoRaw();

    void selecionarPosicao();
};


#define BACK_AZUL cout << "\033[44;37m";
#define RESET_BACK cout << "\033[0m";