#include <iostream>
#include <iostream>
#include <vector>
#include <string>
#include "Conexao_cli.h"
#include "Jogo.h"
#include "Mensagem.h"

using namespace std;



int main()
{
    // Tabuleiro* tab = new Tabuleiro;
    // Jogada* j = new Jogada;
    // j->alteraJogador();
    // j->alteraJogador();


    // Movimentacao mov(tab, j);


    // mov.selecionarPosicao();

    // delete j;
    // delete tab;

    Conexao c;

    Jogo jo(&c);


    return 0;
}