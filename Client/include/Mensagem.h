#include <iostream>
#include <string>
#include "Jogada.h"

using namespace std;

class Mensagem
{
private:
    
    static constexpr string_view    NOME_JOGADOR_W  = "BRANCAS";
    static constexpr string_view    NOME_JOGADOR_B  = "PRETAS";
    static constexpr string_view    SINALIZADOR     = "================================================================================";

public:

    void msgCaptura(const char& jogador);

    void msgCapturarNv(const char& jogador);

    void msgJogadorVez(const char& jogador);

    void msgDama(const char& jogador);

    void msgJogadaInv(const char& jogador);
    void msgJogadaInv();

    void msgInicio();
};


#define SINALIZA cout << SINALIZADOR << endl;
