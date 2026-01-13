#pragma once
#include <iostream>
#include <string>
#include "Jogada.h"

using namespace std;

#define SINALIZADOR     "================================================================================"
#define COR_VERMELHO    "\033[41m"
#define COR_VERDE       "\033[42m"
#define RESETA          "\033[48;5;236m\033[37m"

#define VITORIA     1
#define VITORIA_W   2
#define VITORIA_B   3
#define EMPATE      101 //LETRA E

struct Jogador
{
    int     vitorias;
    int     derrotas;
    int     adv_vitorias;
    int     adv_derrotas;
    int     empate;
    char    m_pecas;
};

class Mensagem
{
private:
    
    static constexpr string_view    NOME_JOGADOR_W  = "BRANCAS";
    static constexpr string_view    NOME_JOGADOR_B  = "PRETAS";

public:

    void msgCaptura(const char& jogador);

    void msgCapturarNv(const char& jogador);
    void msgCapturarNv();

    void msgJogadorVez(const char& jogador);
    void msgJogadorVez();

    void msgDama(const char& jogador);

    void msgJogadaInv(const char& jogador);
    void msgJogadaInv();

    void msgFinalPartida(int tipo,Jogador jo);

    void msgInicio();
    void msgAgradecimento();
};


#define SINALIZA cout << SINALIZADOR << endl;
