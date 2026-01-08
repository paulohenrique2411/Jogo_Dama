#include "Jogo.h"


Jogo::Jogo(Conexao* c): c(c){

    inicioJogo();
}


void Jogo::inicioJogo(){

    string jogador;
    string resposta;

    if(!c->receive_msg(jogador)) return;

    system("clear");

    msgInicio();

    cin >> resposta;
    c->send_msg(resposta);

    if(toupper(resposta[0]) == NAO){
        cout << "Obrigado por jogar :) \n";
        return;
    }

    resposta = {};
    if(!c->receive_msg(resposta)) return;

    if(toupper(resposta[0]) == NAO){
        cout << "O outro jogador não quis jogador :( \n";
        return;
    }

        

    fluxoJogo(jogador[0]);

    return;
}


void Jogo::fluxoJogo(const char& jogador){

Jogada*             j = new Jogada;
Tabuleiro*          tab = new Tabuleiro;
bool                minhavez;

minhavez = (jogador == PECAS_BRANCAS)? true : false;

j->setJogador(jogador);

Movimentacao mov(tab, j, c);

tab->limpaTela();
msgJogadorVez(j->getJogador());
tab->mostraTabuleiro(j->getJogador());
SINALIZA


while (true)
{
    if(minhavez){
        mov.selecionarPosicao();
        minhavez = false;
    }else{
        if(!c->recv_jogada(*j)) return;
        
        tab->verificarDama();

        if(tab->validaCapturaAll(*j)) j->setCaptura(true);

        if(tab->validaJogada_des(*j)){

        tab->alteraTabuleiro(*j);

        if(j->getCaptura() && tab->validaCaptura(*j)){
                tab->limpaTela();
                msgCaptura(j->getJogador());
                tab->mostraTabuleiro(jogador);
                tab->ultimaJogada(*j);
                SINALIZA
                minhavez = false;
                continue;
            }else{
                j->setCaptura(false);
                tab->limpaTela();
                msgJogadorVez();
                tab->mostraTabuleiro(jogador);
                tab->ultimaJogada(*j);
            }
            
        }else if(j->getCaptura()){
            tab->limpaTela();
            msgCapturarNv(j->getJogador());
            tab->mostraTabuleiro(jogador);
            SINALIZA
            continue;
        }else{
            tab->limpaTela();
            msgJogadaInv(j->getJogador());
            tab->mostraTabuleiro(jogador);
            SINALIZA
            continue;
        }
        j->setJogador(jogador);
        minhavez = true;
    }
}


delete j;
delete tab;


}