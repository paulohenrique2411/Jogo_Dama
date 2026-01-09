#pragma once
#include <vector>
#include "Conexao_cli.h"
#include "Tabuleiro.h"
#include "Movimentacao.h"


#define SIM        'S'
#define NAO        'N'

class Jogo : public Mensagem
{
private:
    Conexao* c;
    Jogador  jo;

    void fluxoJogo(const char& jogador);

public:
    Jogo(Conexao* c);

    void inicioJogo();
    void finalPartida(int tipo, Tabuleiro tab);
};

