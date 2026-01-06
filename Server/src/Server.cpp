#include <iostream>
#include "Conexao.h"


using namespace std;



int main(){

    Conexao      c;
    bool         ret = true;
    string       mensagem;
    if(!c.conexaoJogadores()){
        while (ret)
        {
            ret = c.receive_msg(PECAS_BRANCAS,mensagem);
            ret = c.send_msg(PECAS_PRETAS, mensagem);
            ret = c.receive_msg(PECAS_PRETAS, mensagem);
            ret = c.send_msg(PECAS_BRANCAS, mensagem);
        }
        
    }else{
        perror("[ERROR] Não foi possivel estabalecer conexão com todos os jogadores\n");
        return -1;
    }

    return 0;
}