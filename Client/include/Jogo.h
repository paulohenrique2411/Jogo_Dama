#pragma once
#include <vector>
#include "Conexao_cli.h"
#include "Tabuleiro.h"
#include "Movimentacao.h"


#define SIM        'S'
#define NAO        'N'

#define CONTINUA    1
#define PARA        2

class Jogo : public Mensagem
{
private:
    Conexao* c;
    Jogador  jo;

    void fluxoJogo(const char& jogador);

    int validaRetorno(Jogada j, Tabuleiro& tab,bool& vez);

public:
    Jogo(Conexao* c);

    void inicioJogo();
    bool finalPartida(int tipo, Tabuleiro tab);
};

