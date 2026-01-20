#include "Mensagem.h"



void Mensagem::msgCaptura(const char& jogador){
    if(jogador == PECAS_BRANCAS){
        SINALIZA
        cout << "          Jogador das peças " <<  NOME_JOGADOR_W << " comeu uma das suas peças " << endl;
        SINALIZA
    }else{
        SINALIZA
        cout << "          Jogador das peças " <<  NOME_JOGADOR_B << " comeu uma das suas peças " << endl;
        SINALIZA
    }
}


void Mensagem::msgCapturarNv(const char& jogador){
    if(jogador == PECAS_BRANCAS){
        SINALIZA
        cout << "     Jogador das peças " <<  NOME_JOGADOR_W << " tentou jogar sem capturar as peças " << NOME_JOGADOR_B << endl;
        SINALIZA
    }else{
        SINALIZA
        cout << "     Jogador das peças " <<  NOME_JOGADOR_B << " tentou jogar sem capturar as peças " << NOME_JOGADOR_W << endl;
        SINALIZA
    }
}

void Mensagem::msgCapturarNv(){
        SINALIZA
        cout << "          Você precisa comer uma das peças do oponente"  << endl;
        SINALIZA
}

void Mensagem::msgCapturaNovamente(){
    SINALIZA
    cout << "          Você pode capturar a peça do oponente mais uma vez!" << endl;
    SINALIZA
}

void Mensagem::msgJogadorVez(const char& jogador){
    if(jogador != PECAS_BRANCAS){
        SINALIZA
        cout << "             Vez do Jogador das peças " << NOME_JOGADOR_W << " fazer a jogada " << endl;
        SINALIZA
    }else{
        SINALIZA
        cout << "             Vez do Jogador das peças " << NOME_JOGADOR_B << " fazer a jogada " << endl;
        SINALIZA
    }
}

void Mensagem::msgJogadorVez(){
        SINALIZA
        cout << "                     SUA VEZ DE FAZER A JOGADA" << endl;
        SINALIZA
}

void Mensagem::msgDama(const char& jogador){
    if(jogador == PECAS_BRANCAS){
        SINALIZA
        cout << "             O jogador das peças " << NOME_JOGADOR_W << " conseguiu virar dama " << endl;
        SINALIZA
    }else{
        SINALIZA
        cout << "             O jogador das peças " << NOME_JOGADOR_B << " conseguiu virar dama " << endl;
        SINALIZA
    }
}

void Mensagem::msgJogadaInv(const char& jogador){
    if(jogador == PECAS_BRANCAS){
        SINALIZA
        cout << "             O Jogador das peças " << NOME_JOGADOR_W << " fez uma jogada inválida " << endl;
        SINALIZA
    }else{
        SINALIZA
        cout << "             O Jogador das peças " << NOME_JOGADOR_B << " fez uma jogada inválida " << endl;
        SINALIZA
    }
}

void Mensagem::msgJogadaInv(){
        SINALIZA
        cout << "         Jogada inválida, faça um movimento valido para continuar" << endl;
        SINALIZA
}

void Mensagem::msgInicio(){
    SINALIZA
    cout << "               Bem vindo ao Jogo da Dama, feito por Paulo Henrique ;) \n";
    cout << "               Esse jogo foi criado com o intuito de estudo\n";
    cout << "              (ignore os bug's e só se divirta se der). \n";
    cout << "Regas do Jogo: \n\n     1. Não pode comer para trás, somente em casos de sequências de captura. \n";
    cout << "     2. É obrigatório comer.\n";
    cout << "     3. Não pode voltar a não ser que seja dama.\n";
    SINALIZA
    cout << "                        digite [S] para começar a jogar \n";
    cout << "                                     ou\n";
    cout << "              [N] para sair do jogo, em seguida pressione [ENTER]\n";
    SINALIZA
}

void Mensagem::msgFinalPartida(int tipo,Jogador jo){

    switch (tipo)
    {
    case EMPATE:
        SINALIZA
        cout << "                   A partida deu empate o placar está assim:\n";
        cout << "                                     " << COR_VERDE << "Você:" << RESETA << endl;
        cout << "                        Vitórias: " << jo.vitorias << " Derrotas: " << jo.derrotas << endl;
        cout << "                                     " << COR_VERMELHO << "Adversário:" << RESETA << endl;
        cout << "                        Vitórias: " << jo.adv_vitorias << " Derrotas: " << jo.adv_derrotas << endl;
        cout << "                                    Empates: " << jo.empate << endl;
        SINALIZA
        cout << "                        digite [S] para jogar novamente \n";
        cout << "                                     ou\n";
        cout << "              [N] para sair do jogo, em seguida pressione [ENTER]\n";
        SINALIZA
        break;
    case VITORIA_W:
        cout << "                  O Jogador das peças Brancas ganhou a Partida !!!\n";
        cout << "                             o placar agora está assim\n";
        cout << "                                     " << COR_VERDE << "Você:" << RESETA << endl;
        cout << "                         Vitórias: " << jo.vitorias << " Derrotas: " << jo.derrotas << endl;
        cout << "                                     " << COR_VERMELHO << "Adversário:" << RESETA << endl;
        cout << "                         Vitórias: " << jo.adv_vitorias << " Derrotas: " << jo.adv_derrotas << endl;
        cout << "                                    Empates: " << jo.empate << endl;
        SINALIZA
        cout << "                        digite [S] para jogar novamente \n";
        cout << "                                     ou\n";
        cout << "              [N] para sair do jogo, em seguida pressione [ENTER]\n";
    break;
    case VITORIA_B:
        cout << "                  O Jogador das peças Pretas ganhou a Partida !!!\n";
        cout << "                             o placar agora está assim\n";
        cout << "                                     " << COR_VERDE << "Você:" << RESETA << endl;
        cout << "                        Vitórias: " << jo.vitorias << "            Derrotas: " << jo.derrotas << endl;
        cout << "                                     " << COR_VERMELHO << "Adversário:" << RESETA << endl;
        cout << "                        Vitórias: " << jo.adv_vitorias << "        Derrotas: " << jo.adv_derrotas << endl;
        cout << "                                    Empates: " << jo.empate << endl;
        SINALIZA
        cout << "                        digite [S] para jogar novamente \n";
        cout << "                                     ou\n";
        cout << "              [N] para sair do jogo, em seguida pressione [ENTER]\n";
        break;
    default:
        break;
    }

}

void Mensagem::msgAgradecimento(){
    SINALIZA
    cout<< "                    Obrigado por Jogar, volte sempre!!! ;)\n";
    SINALIZA
}