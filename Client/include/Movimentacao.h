#include <iostream>
#include <unistd.h>
#include <termios.h>
#include <cstring>
#include "Tabuleiro.h"
#include "Mensagem.h"
#include "Conexao_cli.h"
#include <memory>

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
    shared_ptr <Tabuleiro>   tab;
    shared_ptr <Jogada>      j;
    shared_ptr <Conexao>     c;

public:
    Movimentacao(shared_ptr <Tabuleiro> tab, shared_ptr <Jogada> j, shared_ptr <Conexao> c);
    ~Movimentacao();

    void ativaModoRaw();
    static void desativaModoRaw();

    void selecionarPosicao();
};

