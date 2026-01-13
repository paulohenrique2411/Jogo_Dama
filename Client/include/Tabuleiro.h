#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <array>
#include <cmath>
#include "Jogada.h"
#include "Mensagem.h"
#include <cstdlib>

using namespace std;

#define     NORMAL          0
#define     INVERTIDO       1

#define     ESQUERDA_CIMA   0
#define     DIREITA_CIMA    1
#define     ESQUERDA_BAIXO  2
#define     DIREITA_BAIXO   3
#define     QNTDE_PECAS     12
#define     LIMITE_SIMPLES  2

#define BACK_BRANCO    cout << "\033[47;30m" // COR DAS PEÇAS BRANCAS
#define BACK_PRETO     cout << "\033[40;37m" // COR DAS PEÇAS PRETAS
#define COR_FUNDO  cout << "\033[48;5;236m\033[37m" // COR DO FUNDO GERAL

#define FUNDO_CINZA     cout << "\033[48;5;102m\033[37m" //COR DO TABULEIRO

#define BOLD           "\e[1m"
#define BOLD_OFF       "\e[m"

using Matriz = array<array<string, TAM_TABULEIRO>,TAM_TABULEIRO>;

class Tabuleiro
{
    public:

        static constexpr char           SELECIONADO     = 'X';
        static constexpr char           VAZIO           = 'V';
        static constexpr string_view    POS_VAZIO       = "|___|";
        static constexpr string_view    POS_BRANCAS     = "|_W_|";
        static constexpr string_view    DAMAS_BRANCAS   = "|DW_|";
        static constexpr string_view    POS_PRETAS      = "|_B_|";
        static constexpr string_view    DAMAS_PRETAS    = "|DB_|";
        static constexpr string_view    POS_SELECAO     = "|_X_|";
        static constexpr string_view    COR_BRANCA      = "\033[47m";
        static constexpr string_view    COR_PRETO       = "\033[30m";
        static constexpr string_view    COR_CIANO       = "\033[46m";
        static constexpr string_view    RESETA_COR      = "\033[0m";

        Tabuleiro();

        void criaTabuleiro();
        void mostraTabuleiro(const char& Jogador, Matriz tabuleiro);
        void mostraTabuleiro(const char& Jogador);

        void limpaTela();
        
        bool validaJogada_ini(Jogada j) const;
        bool validaJogada_des(Jogada& j);
        bool validaMovTras(Jogada j, int direcao);
        
        void verificarDama();

        bool validaLimite(int i, int j);
        bool validaLimiteBusca(int ini, int inj, int desi, int desj, int busci, int buscj);

        int validaDirecao(int pos_i, int pos_j);

        bool validaCaptura(Jogada& jo);
        bool validaCapturaAll(Jogada& jo);
        
        void alteraTabuleiro(Jogada j);
        void ultimaJogada(Jogada j);

        void selecionaPos(Jogada j);

        Matriz copiaTabuleiro();

        void alterateste(int i, int j, string peca);

        bool verificaVitoria();

        int getQntde_brancas();
        int getQntde_pretas();

        void resetaPartida();



    private:

        void imprimirLetras(int modo = NORMAL);

        Matriz m_tabuleiro;
        int qntde_pecas_pretas;
        int qntde_pecas_brancas;


        

};
