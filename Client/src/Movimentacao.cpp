#include "Movimentacao.h"

struct termios Movimentacao::orig_termios;

Movimentacao::Movimentacao(shared_ptr <Tabuleiro> tab, shared_ptr <Jogada> j,shared_ptr <Conexao> c): tab(tab), j(j), c(c)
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

    struct termios raw = orig_termios;
    
    raw.c_lflag &= ~(ECHO | ICANON);

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void Movimentacao::selecionarPosicao(){


    char     tecla = {0};
    bool     pos_selecionada = false;
    bool     modo;

    modo = (j->getJogador() == PECAS_PRETAS)? NORMAL : INVERTIDO;

    j->setCaptura(false);

    if(modo){
        j->setI(TAM_TABULEIRO-1);
        j->setJ(TAM_TABULEIRO-4);
    }else{
        j->setI(0);
        j->setJ(3);
    }

    tab->mostraJogada(JOGADOR);

    while (true)
    {
        ativaModoRaw();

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
                        if(modo){
                            j->dimI();
                        }else{
                            j->addI();
                        }
                    break;
                    case SETA_BAIXO:
                        if(modo){
                            j->addI();
                        }else{
                            j->dimI();
                        }
        
                    break;
                    case SETA_DIREITA:
                        if(modo){
                            j->addJ();
                        }else{
                            j->dimJ();
                        }
                    break;
                    case SETA_ESQUERDA:
                        if(modo){
                            j->dimJ();
                        }else{
                            j->addJ();
                        }
                        break;
                    }
                }

                tab->mostraSelecao();
                
            }else if (tecla == ENTER)
            {
                desativaModoRaw();
            
                if(tab->validaCapturaAll()) j->setCaptura(true);

                 if(!pos_selecionada && tab->validaJogada_ini()){
                    j->setInicio(j->getI());
                    j->setJnicio(j->getJ());
                    pos_selecionada = true;
                    continue;
                 }else if(pos_selecionada && tab->validaJogada_des()){
                    j->setIdestino(j->getI());
                    j->setJdestino(j->getJ());             
                    tab->alteraTabuleiro();    

                    pos_selecionada = false;

                    if(tab->verificaVitoria()){
                    j->setFinalPartida(VITORIA);
                    c->send_jogada(*j);
                    return;
                    }

                    if(j->getCaptura()) j->setSeqCap(true);

                    if(j->getCaptura() && tab->validaCapturaJogada()){
                        tab->mostraJogada(M_CAPTURA);
                        j->setUltimaJogada();
                        c->send_jogada(*j);
                        j->setInicio(j->getI());
                        j->setJnicio(j->getJ());
                        pos_selecionada = true;
                        continue;
                    }else{
                        tab->mostraJogada(JOGADOR, false);
                        j->setUltimaJogada();
                        j->setCaptura(false);
                        c->send_jogada(*j);
                    }
                 }else if(j->getCaptura()){
                    tab->mostraJogada(M_CAPTURA_NV);
                    pos_selecionada = false;
                    c->send_jogada(*j);
                    continue;
                 }else{
                    tab->mostraJogada(M_NOVAMENTE);
                    pos_selecionada = false;
                    c->send_jogada(*j);
                    continue;
                }


                 break;

            }else if (tecla == EMPATE){

                desativaModoRaw();

                j->setFinalPartida(EMPATE);
                c->send_jogada(*j);
                
                break;
            }
            desativaModoRaw();

        }
        

    }
    
}