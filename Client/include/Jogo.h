#pragma once
#include <vector>
#include "Conexao_cli.h"
#include "Tabuleiro.h"
#include "Movimentacao.h"
#include <memory>

#define SIM        'S'
#define NAO        'N'

#define REINICIA    1
#define PARA        2
#define CONTINUA    3

class Jogo : public Mensagem
{
private:
    
    shared_ptr <Conexao> c;

    Jogador  jo;

    void fluxoJogo();

    int validaRetorno(shared_ptr <Jogada> j,shared_ptr <Tabuleiro> tab,bool& vez);

public:
    Jogo(shared_ptr <Conexao> c);

    void inicioJogo();
    bool finalPartida(int tipo,shared_ptr <Tabuleiro> tab);
};

