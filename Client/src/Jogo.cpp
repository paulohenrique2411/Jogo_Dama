#include "Jogo.h"


Jogo::Jogo(shared_ptr <Conexao> c): c(c){

    jo.derrotas = {};
    jo.empate = {};
    jo.vitorias = {};
    jo.adv_derrotas = {};
    jo.adv_vitorias = {};

    inicioJogo();
}


void Jogo::inicioJogo(){

    COR_FUNDO;

    string      jogador;
    string      resposta;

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

        

    fluxoJogo();

    return;
}


void Jogo::fluxoJogo(){

shared_ptr <Jogada>     j(new Jogada);
shared_ptr <Tabuleiro>  tab(new Tabuleiro(j));
bool                minhavez;
string              mensagem;
int                 ret = {};

minhavez = (jo.m_pecas == PECAS_BRANCAS)? true : false;

j->setJogador(jo.m_pecas);

Movimentacao mov(tab, j, c);

tab->alterateste(2, 0, Tabuleiro::DAMAS_BRANCAS);
tab->alterateste(5, 3, Tabuleiro::POS_VAZIO);
tab->alterateste(4, 2, Tabuleiro::POS_PRETAS);
tab->alterateste(7, 5, Tabuleiro::POS_VAZIO);



tab->limpaTela();
msgJogadorVez(j->getJogador());
tab->mostraTabuleiro(j->getJogador());
SINALIZA

while (true)
{
    if(minhavez){
        j->setJogador(jo.m_pecas);
        mov.selecionarPosicao();
        minhavez = false;
    }else{
        if(!c->recv_jogada(j)) return;

        ret = validaRetorno(j, tab, minhavez);

        if(ret == REINICIA){
            j->setFinalPartida(0);
            tab->limpaTela();
            if(minhavez){
                msgJogadorVez();
                tab->mostraTabuleiro(jo.m_pecas);
            }else{
                msgJogadorVez(j->getJogador());
                tab->mostraTabuleiro(jo.m_pecas);
            }
            SINALIZA
            continue;
        }else if(ret == PARA){
            return;
        }

        tab->verificarDama();

        if(tab->validaCapturaAll()) j->setCaptura(true);

        if(tab->validaJogada_des()){

        tab->alteraTabuleiro();

        if(j->getCaptura() && tab->validaCapturaAll()){
                tab->limpaTela();
                msgCaptura(j->getJogador());
                tab->mostraTabuleiro(jo.m_pecas);
                tab->ultimaJogada();
                SINALIZA
                minhavez = false;
                continue;
            }else{
                j->setCaptura(false);
                tab->limpaTela();
                msgJogadorVez();
                tab->mostraTabuleiro(jo.m_pecas);
                tab->ultimaJogada();
            }
            
        }else if(j->getCaptura()){
            tab->limpaTela();
            msgCapturarNv(j->getJogador());
            tab->mostraTabuleiro(jo.m_pecas);
            SINALIZA
            continue;
        }else{
            tab->limpaTela();
            msgJogadaInv(j->getJogador());
            tab->mostraTabuleiro(jo.m_pecas);
            SINALIZA
            continue;
        }
        minhavez = true;
    }

    COR_FUNDO;

    ret = validaRetorno(j, tab, minhavez);

    COR_FUNDO;

        if(ret == REINICIA){
            j->setFinalPartida(0);
            tab->limpaTela();
            if(minhavez){
                msgJogadorVez();
                tab->mostraTabuleiro(jo.m_pecas);
            }else{
                msgJogadorVez(j->getJogador());
                tab->mostraTabuleiro(jo.m_pecas);
            }
            SINALIZA
            continue;
        }else if(ret == PARA){
            return;
        }
}




}



bool Jogo::finalPartida(int tipo, shared_ptr <Tabuleiro> tab){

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
        if(tab->getQntde_brancas() == 0 && jo.m_pecas == PECAS_PRETAS){ // Preto ganha
            jo.vitorias ++;
            jo.adv_derrotas ++;
            msgFinalPartida(VITORIA_B, jo);
            cin >>  retorno;
        
            c->send_msg(retorno);

            if(toupper(retorno[0]) != 'S' ){
            return false;
            }   
            c->receive_msg(retorno);
        }else if(tab->getQntde_pretas() == 0 && jo.m_pecas == PECAS_BRANCAS ){ // Branco ganha
            jo.vitorias ++;
            jo.adv_derrotas ++;
            msgFinalPartida(VITORIA_W, jo);
            cin >>  retorno;
        
            c->send_msg(retorno);
            
            if(toupper(retorno[0]) != 'S' ){
            return false;
            }   
            c->receive_msg(retorno);
        }else if(tab->getQntde_brancas() == 0 && jo.m_pecas == PECAS_BRANCAS){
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



int Jogo::validaRetorno(shared_ptr <Jogada> j, shared_ptr <Tabuleiro> tab,bool& vez){

    if(j->getFinalPartida() == EMPATE){
            if(finalPartida(EMPATE, tab)){
                tab->resetaPartida();
                vez = (jo.m_pecas == PECAS_BRANCAS)? true : false;
                return REINICIA;
            }
            msgAgradecimento();
            return PARA;
        }else if(j->getFinalPartida() == VITORIA){
            if(finalPartida(VITORIA, tab)){
                tab->resetaPartida();
                vez = (jo.m_pecas == PECAS_BRANCAS)? true : false;
                return REINICIA;
            }
            msgAgradecimento();
            return PARA;
        }

    return CONTINUA;
}