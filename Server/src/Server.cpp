#include <iostream>
#include "Conexao.h"


using namespace std;



int main(){

    Conexao      c;
    string       mensagem;
    if(c.conexaoJogadores()){

        cout << "[DEBUG] Iniciando loop de mensagem..." << endl;
        while (true)
        {
            if(!c.receive_msg(PECAS_BRANCAS,mensagem)) break;
            cout << "[DEBUG] " << mensagem[mensagem.size() - 1] - '0' << endl;
            if(!c.send_msg(PECAS_PRETAS, mensagem)) break;
            if(mensagem[mensagem.size() - 1] - '0' == 1 ) continue;

            volta:

            if(!c.receive_msg(PECAS_PRETAS, mensagem)) break;
            cout << "[DEBUG] " << mensagem[mensagem.size() - 1] - '0' << endl;
            if(!c.send_msg(PECAS_BRANCAS, mensagem)) break;
            if(mensagem[mensagem.size() - 1] - '0' == 1 ) goto volta;
        }
        
    }else{
        perror("[ERROR] Não foi possivel estabalecer conexão com todos os jogadores\n");
        return -1;
    }

    return 0;
}