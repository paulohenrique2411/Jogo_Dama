#pragma once
#include <iostream>
#include <string>

#define   TAM_TABULEIRO  8
#define   PECAS_BRANCAS 'W'
#define   PECAS_PRETAS  'B'

using namespace std;

class Jogada
{
    private:  
        char    jogador;
        int     select_i;
        int     select_j;
        int     posi_inicio;
        int     posj_inicio;
        int     posi_destino;
        int     posj_destino;
        bool    captura;
        bool    seqCap;
        int     finalpartida;
        bool    dama;
        string  ultima_jogada;

    public:
        Jogada(/* args */);
        
        void addI();
        void dimI();
        void addJ();
        void dimJ();
        void setI(int i);
        void setJ(int j);
        int  getI();
        int  getJ();
        int getFinalPartida();


        bool getCaptura();
        void setCaptura(bool captura);

        bool getSeqCap();
        void setSeqCap(bool sequencia);

        void setDama(bool valor);
        bool getDama();

        void setInicio(int posicao_i);
        void setJnicio(int posicao_j);
        void setIdestino(int posicao_i);
        void setJdestino(int posicao_j);
        void setFinalPartida(int tipo);


        void alteraJogador();
        void setJogador(const char& jogador);
        char getJogador() const;

        int  getPosi_inicio()  const;
        int  getPosj_inicio()  const;
        int  getPosi_destino() const;
        int  getPosj_destino() const;

        void setUltimaJogada();
        string getUltimaJogada();
};