#pragma once
#include <vector>
#include "Conexao.h"
#include "Mensagem.h"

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
public:
    Jogo(Conexao* c);

    void inicioJogo();
};

