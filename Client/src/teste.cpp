#include <iostream>
#include <vector>
#include <string>
#include "Conexao_cli.h"
#include "Jogo.h"

using namespace std;



int main()
{

    shared_ptr <Conexao> c(new Conexao);

    Jogo jo(c);


    return 0;
}