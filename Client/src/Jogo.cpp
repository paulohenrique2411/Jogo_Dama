#include "Jogo.h"


Jogo::Jogo(Conexao* c): c(c){

    jo.derrotas = {};
    jo.empate = {};
    jo.vitorias = {};

    inicioJogo();
}


void Jogo::inicioJogo(){

    string jogador;
    string resposta;

    if(!c->receive_msg(jogador)) return;

    jo.m_pecas = jogador[0];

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
string              mensagem;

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

        if(j->getFinalPartida() == EMPATE){
            c->send_jogada(*j);
            finalPartida(EMPATE, *tab);
        }else if(j->getFinalPartida() == VITORIA){
            c->send_jogada(*j);
            finalPartida(VITORIA, *tab);
        }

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



void Jogo::finalPartida(int tipo, Tabuleiro tab){

    switch (tipo)
    {
    case EMPATE:
        jo.empate ++;
        msgFinalPartida(EMPATE, jo);
        break;
    case VITORIA:
        if(tab.getQntde_brancas() == 0 && jo.m_pecas == PECAS_PRETAS){ // Preto ganha
            jo.vitorias ++;
            jo.adv_derrotas ++;
            msgFinalPartida(VITORIA_B, jo);
        }else if(tab.getQntde_pretas() == 0 && jo.m_pecas == PECAS_BRANCAS ){ // Branco ganha
            jo.vitorias ++;
            jo.adv_derrotas ++;
            msgFinalPartida(VITORIA_W, jo);
        }else if(tab.getQntde_brancas() == 0 && jo.m_pecas == PECAS_BRANCAS){
            jo.derrotas ++;
            jo.adv_vitorias ++;
            msgFinalPartida(VITORIA_B, jo);
        }else{
            jo.derrotas ++;
            jo.adv_vitorias ++;
            msgFinalPartida(VITORIA_W, jo);
        }
        break;
    
    default:
        break;
    }


}