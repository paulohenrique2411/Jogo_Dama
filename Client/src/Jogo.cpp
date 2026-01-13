#include "Jogo.h"


Jogo::Jogo(Conexao* c): c(c){

    jo.derrotas = {};
    jo.empate = {};
    jo.vitorias = {};
    jo.adv_derrotas = {};
    jo.adv_vitorias = {};

    inicioJogo();
}


void Jogo::inicioJogo(){

    COR_FUNDO;
    string jogador;
    string resposta;

    if(!c->receive_msg(jogador)) return;

    jo.m_pecas = jogador[0];

    system("clear");


    msgInicio();

    cin >> resposta;
    c->send_msg(resposta);

    if(toupper(resposta[0]) == NAO){
        msgAgradecimento();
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
int                 ret = {};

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
        j->setJogador(jogador);
        mov.selecionarPosicao();
        minhavez = false;
    }else{
        if(!c->recv_jogada(*j)) return;

        ret = validaRetorno(*j, *tab, minhavez);

        if(ret == REINICIA){
            j->setFinalPartida(0);
            tab->limpaTela();
            if(minhavez){
                msgJogadorVez();
                tab->mostraTabuleiro(jogador);
            }else{
                msgJogadorVez(j->getJogador());
                tab->mostraTabuleiro(jogador);
            }
            SINALIZA
            continue;
        }else if(ret == PARA){
            return;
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
        minhavez = true;
    }

    COR_FUNDO;

    ret = validaRetorno(*j, *tab, minhavez);

    COR_FUNDO;

        if(ret == REINICIA){
            j->setFinalPartida(0);
            tab->limpaTela();
            if(minhavez){
                msgJogadorVez();
                tab->mostraTabuleiro(jogador);
            }else{
                msgJogadorVez(j->getJogador());
                tab->mostraTabuleiro(jogador);
            }
            SINALIZA
            continue;
        }else if(ret == PARA){
            return;
        }
}


delete j;
delete tab;


}



bool Jogo::finalPartida(int tipo, Tabuleiro tab){

    string retorno;

    system("clear");

    switch (tipo)
    {
    case EMPATE:
        jo.empate ++;
        msgFinalPartida(EMPATE, jo);
        cin >>  retorno;
        
        c->send_msg(retorno);

        if(toupper(retorno[0]) != 'S' ){
            return false;
        }   
        c->receive_msg(retorno);
        break;
    case VITORIA:
        if(tab.getQntde_brancas() == 0 && jo.m_pecas == PECAS_PRETAS){ // Preto ganha
            jo.vitorias ++;
            jo.adv_derrotas ++;
            msgFinalPartida(VITORIA_B, jo);
            cin >>  retorno;
        
            c->send_msg(retorno);

            if(toupper(retorno[0]) != 'S' ){
            return false;
            }   
            c->receive_msg(retorno);
        }else if(tab.getQntde_pretas() == 0 && jo.m_pecas == PECAS_BRANCAS ){ // Branco ganha
            jo.vitorias ++;
            jo.adv_derrotas ++;
            msgFinalPartida(VITORIA_W, jo);
            cin >>  retorno;
        
            c->send_msg(retorno);
            
            if(toupper(retorno[0]) != 'S' ){
            return false;
            }   
            c->receive_msg(retorno);
        }else if(tab.getQntde_brancas() == 0 && jo.m_pecas == PECAS_BRANCAS){
            jo.derrotas ++;
            jo.adv_vitorias ++;
            msgFinalPartida(VITORIA_B, jo);
            cin >>  retorno;
        
            c->send_msg(retorno);

            if(toupper(retorno[0]) != 'S' ){
            return false;
            }   
            c->receive_msg(retorno);
        }else{
            jo.derrotas ++;
            jo.adv_vitorias ++;
            msgFinalPartida(VITORIA_W, jo);
            cin >>  retorno;
        
            c->send_msg(retorno);

            if(toupper(retorno[0]) != 'S' ){
            return false;
            }   
            c->receive_msg(retorno);
        }
        break;
    
    default:
        break;
    }

    if(toupper(retorno[0]) == 'S'){
            return true;
        }
        return false;


}



int Jogo::validaRetorno(Jogada j, Tabuleiro& tab,bool& vez){

    if(j.getFinalPartida() == EMPATE){
            if(finalPartida(EMPATE, tab)){
                tab.resetaPartida();
                vez = (jo.m_pecas == PECAS_BRANCAS)? true : false;
                return REINICIA;
            }
            msgAgradecimento();
            return PARA;
        }else if(j.getFinalPartida() == VITORIA){
            if(finalPartida(VITORIA, tab)){
                tab.resetaPartida();
                vez = (jo.m_pecas == PECAS_BRANCAS)? true : false;
                return REINICIA;
            }
            msgAgradecimento();
            return PARA;
        }

    return CONTINUA;
}