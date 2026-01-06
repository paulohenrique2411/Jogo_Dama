#include "Jogo.h"


Jogo::Jogo(Conexao* c): c(c){

    inicioJogo();
}


void Jogo::inicioJogo(){

    string resposta;

    c->receive_msg(resposta);

    msgInicio();


    if (resposta[0] == PECAS_BRANCAS)
    {
        resposta = {};
        cin >> resposta;

        c->send_msg(resposta);

        if(toupper(resposta[0]) == NAO){
            cout << "Obrigado por jogar :) \n";
            return;
        }

        resposta = {};
        c->receive_msg(resposta);

        if(toupper(resposta[0]) == NAO){
            cout << "O outro jogador não quis jogador :( \n";
            return;
        }
    }else{
        resposta = {};
        cin >> resposta;
        c->send_msg(resposta);

        if(toupper(resposta[0]) == NAO){
            cout << "Obrigado por jogar :) \n";
            return;
        }

        resposta = {};
        c->receive_msg(resposta);

        if(toupper(resposta[0]) == NAO){
            cout << "O outro jogador não quis jogador :( \n";
            return;
        }

    }
        

    

}