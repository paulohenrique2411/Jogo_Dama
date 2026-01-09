#pragma once
#include <iostream>
#include <string>
#include "Jogada.h"
#include "Jogo.h"
using namespace std;

#define SINALIZADOR     "================================================================================"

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
};


#define SINALIZA cout << SINALIZADOR << endl;
