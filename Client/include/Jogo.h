#pragma once
#include <vector>
#include "Conexao_cli.h"
#include "Tabuleiro.h"
#include "Movimentacao.h"

struct Jogador
{
    int     vitorias;
    int     derrotas;
    int     adv_vitorias;
    int     adv_derrotas;
    int     empate;
    char    m_pecas;
};


#define SIM        'S'
#define NAO        'N'
// #define EMPATE      0
#define VITORIA     1
#define VITORIA_W   2
#define VITORIA_B   3


class Jogo : public Mensagem
{
private:
    Conexao* c;
    Jogador  jo;

    void fluxoJogo(const char& jogador);

public:
    Jogo(Conexao* c);

    void inicioJogo();
    // void finalPartida(int tipo, Tabuleiro tab);
};

