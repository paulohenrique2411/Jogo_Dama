#include "Movimentacao.h"

struct termios Movimentacao::orig_termios;

Movimentacao::Movimentacao(Tabuleiro* tab, Jogada* j, Conexao* c): tab(tab), j(j), c(c)
{

}
Movimentacao::~Movimentacao(){
    desativaModoRaw();
}

void Movimentacao::desativaModoRaw(){
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

void Movimentacao::ativaModoRaw(){
    tcgetattr(STDIN_FILENO, &orig_termios);
    atexit(desativaModoRaw);

    struct termios raw = orig_termios;
    
    raw.c_lflag &= ~(ECHO | ICANON);

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void Movimentacao::selecionarPosicao(){

    ativaModoRaw();

    char     tecla = {0};
    bool     pos_selecionada = false;

    tab->limpaTela();


    if(j->getJogador() == PECAS_PRETAS){
        j->setI(TAM_TABULEIRO-1);
        j->setJ(TAM_TABULEIRO-1);
    }else{
        j->setI(0);
        j->setJ(0);
    }

    msgJogadorVez();
    tab->mostraTabuleiro(j->getJogador());
    tab->ultimaJogada(*j);
    while (true)
    {

        if(read(STDIN_FILENO, &tecla, 1) == 1){

            if(tecla == 27){    

                char seq[2];

                if(read(STDIN_FILENO, &seq[0], 1) == 0) continue;

                if(read(STDIN_FILENO, &seq[1], 1) == 0) continue;

                if (seq[0] == '[')
                {
                    switch (seq[1])
                    {
                    case SETA_CIMA:
                        if(j->getJogador() == PECAS_PRETAS){
                            j->dimI();
                        }else{
                            j->addI();
                        }
                        
                        tab->limpaTela();
                        msgJogadorVez();
                        tab->selecionaPos(*j);
                        SINALIZA
                    break;
                    case SETA_BAIXO:
                        if(j->getJogador() == PECAS_PRETAS){
                            j->addI();
                        }else{
                            j->dimI();
                        }
        
                        tab->limpaTela();
                        msgJogadorVez();
                        tab->selecionaPos(*j);
                        SINALIZA
                    break;
                    case SETA_DIREITA:
                        if(j->getJogador() == PECAS_PRETAS){
                            j->addJ();
                        }else{
                            j->dimJ();
                        }
                        
                        tab->limpaTela();
                        msgJogadorVez();
                        tab->selecionaPos(*j);
                        SINALIZA
                    break;
                    case SETA_ESQUERDA:
                        if(j->getJogador() == PECAS_PRETAS){
                            j->dimJ();
                        }else{
                            j->addJ();
                        }
                        
                        tab->limpaTela();
                        msgJogadorVez();
                        tab->selecionaPos(*j);
                        SINALIZA
                        break;
                    }
                }
                
            }else if (tecla == ENTER)
            {
                desativaModoRaw();
                
                tab->verificarDama();
                

                if(tab->validaCapturaAll(*j)) j->setCaptura(true);

                 if(!pos_selecionada && tab->validaJogada_ini(*j)){
                    j->setInicio(j->getI());
                    j->setJnicio(j->getJ());
                    pos_selecionada = true;
                    ativaModoRaw();
                    continue;
                 }else if(pos_selecionada && tab->validaJogada_des(*j)){
                    j->setIdestino(j->getI());
                    j->setJdestino(j->getJ());             
                    tab->alteraTabuleiro(*j);  

                    if(tab->verificaVitoria()){
                    j->setFinalPartida(VITORIA);
                    c->send_jogada(*j);
                    }

                    if(j->getCaptura() && tab->validaCaptura(*j)){
                        tab->limpaTela();
                        msgCaptura(j->getJogador());
                        tab->mostraTabuleiro(j->getJogador());
                        tab->ultimaJogada(*j);
                        c->send_jogada(*j);
                        pos_selecionada = false;
                        continue;
                    }else{
                        tab->limpaTela();
                        msgJogadorVez(j->getJogador());
                        tab->mostraTabuleiro(j->getJogador());
                        tab->ultimaJogada(*j);
                        pos_selecionada = false;
                        j->setCaptura(false);
                        c->send_jogada(*j);
                    }
                 }else if(j->getCaptura()){
                    tab->limpaTela();
                    msgCapturarNv();
                    tab->mostraTabuleiro(j->getJogador());
                    SINALIZA
                    pos_selecionada = false;
                    continue;
                 }else{
                    tab->limpaTela();
                    msgJogadaInv();
                    tab->mostraTabuleiro(j->getJogador());
                    SINALIZA
                    pos_selecionada = false;
                    continue;
                }


                 return;

            }else if (tecla == EMPATE){
                desativaModoRaw();

                j->setFinalPartida(EMPATE);
                c->send_jogada(*j);
                return;
            }

        }
        

    }
    
}