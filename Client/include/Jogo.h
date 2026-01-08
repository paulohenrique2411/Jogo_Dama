#pragma once
#include <vector>
#include "Conexao_cli.h"
#include "Tabuleiro.h"
#include "Movimentacao.h"

struct Jogador
{
    int     m_qntd_pecas;
    int     vitorias;
    int     derrotas;
    char    m_pecas;
};


#define SIM 'S'
#define NAO 'N'



class Jogo : public Mensagem
{
private:
    Conexao* c;

    void fluxoJogo(const char& jogador);

public:
    Jogo(Conexao* c);

    void inicioJogo();
};

