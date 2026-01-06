#include "Movimentacao.h"

struct termios Movimentacao::orig_termios;

Movimentacao::Movimentacao(Tabuleiro* tab, Jogada* j): tab(tab), j(j)
{

    ativaModoRaw();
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

    char     c = {0};
    bool     pos_selecionada = false;

    ativaModoRaw();


    if(j->getJogador() == PECAS_PRETAS){
        j->setI(TAM_TABULEIRO-1);
        j->setJ(TAM_TABULEIRO-1);
    }else{
        j->setI(0);
        j->setJ(0);
    }
    

    while (true)
    {

        if(read(STDIN_FILENO, &c, 1) == 1){

            if(c == 27){    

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
                        
                        tab->selecionaPos(*j);
                    
                    break;
                    case SETA_BAIXO:
                        if(j->getJogador() == PECAS_PRETAS){
                            j->addI();
                        }else{
                            j->dimI();
                        }
        
                        tab->selecionaPos(*j);
                    break;
                    case SETA_DIREITA:
                        if(j->getJogador() == PECAS_PRETAS){
                            j->addJ();
                        }else{
                            j->dimJ();
                        }
                        
                        tab->selecionaPos(*j);
                    break;
                    case SETA_ESQUERDA:
                        if(j->getJogador() == PECAS_PRETAS){
                            j->dimJ();
                        }else{
                            j->addJ();
                        }
                        tab->selecionaPos(*j);
                    break;
                    }
                }
                
            }else if (c == ENTER)
            {
                 desativaModoRaw();

                 if(!pos_selecionada && tab->validaJogada_ini(*j)){
                    j->setInicio(j->getI());
                    j->setJnicio(j->getJ());
                    pos_selecionada = true;
                    cout << "foi" << endl;
                 }else if(pos_selecionada && tab->validaJogada_des(*j)){
                    
                    j->setIdestino(j->getI());
                    j->setJdestino(j->getJ());
                    cout << "mundança feita" << endl;                    
                    tab->alteraTabuleiro(*j);  

                    if(tab->validaCaptura(*j) && j->getCaptura()){
                        cout << "captura denovo meu fio" << endl;
                        pos_selecionada = true;
                        continue;
                    }else{
                        j->setCaptura(false);
                        pos_selecionada = false;
                    }

                 }else if(j->getCaptura()){
                    cout << "Movimento inválido, Capture a peca do oponente" << endl;
                    continue;
                 }else{
                    cout << "Posicao inválida";
                    continue;
                }

                 tab->verificarDama();

                 return;

            }

        }
        

    }
    
}