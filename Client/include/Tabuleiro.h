#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <array>
#include <cmath>
#include "Jogada.h"
#include "Mensagem.h"
#include <cstdlib>
#include <memory>

using namespace std;

#define     NORMAL          true
#define     INVERTIDO       false

#define     ESQUERDA_CIMA   0
#define     DIREITA_CIMA    1
#define     ESQUERDA_BAIXO  2
#define     DIREITA_BAIXO   3
#define     QNTDE_PECAS     12
#define     LIMITE_SIMPLES  2

#define     M_CAPTURA    0
#define     M_CAPTURA_NV 1
#define     M_NOVAMENTE  2
#define     JOGADOR      3

#define BACK_BRANCO    cout << "\033[47;30m" // COR DAS PEÇAS BRANCAS
#define BACK_PRETO     cout << "\033[40;37m" // COR DAS PEÇAS PRETAS
#define COR_FUNDO      cout << "\033[48;5;236m\033[37m" // COR DO FUNDO GERAL

#define FUNDO_CINZA     cout << "\033[48;5;236m\033[37m" //COR DO TABULEIRO

#define BOLD           "\e[1m"
#define BOLD_OFF       "\e[m"

using Matriz = array<array<string, TAM_TABULEIRO>,TAM_TABULEIRO>;

class Tabuleiro : public Mensagem
{
    public:

        static constexpr char           SELECIONADO     = 'X';
        static constexpr char           VAZIO           = 'V';
        static const string    POS_VAZIO;
        static const string    POS_BRANCAS;
        static const string    DAMAS_BRANCAS;
        static const string    POS_PRETAS;
        static const string    DAMAS_PRETAS;
        static const string    POS_SELECAO;
        static const string    COR_BRANCA;
        static const string    COR_PRETO;
        static const string    COR_CIANO;
        static const string    RESETA_COR;

        Tabuleiro(shared_ptr <Jogada> jo);

        void mostraTabuleiro(const char& Jogador, Matriz tabuleiro) const;
        void mostraTabuleiro() const;
        
        bool validaJogada_ini();
        bool validaJogada_des();
        
        void verificarDama();


        bool validaCapturaJogada() const;
        bool validaCapturaAll() const;

        void alteraTabuleiro();
        void ultimaJogada() const;

        void selecionaPos() const;

        Matriz copiaTabuleiro() const;

        void alterateste(int i, int j, string peca);

        bool verificaVitoria();

        int getQntde_brancas();
        int getQntde_pretas();

        void resetaPartida();

        void mostraSelecao();

        void mostraJogada(int opcao, bool vez = true);


    private:

        bool validaMovSimples();
        bool validaMovDama();

        bool validaCapturaSimples(int i, int j) const;
        bool validaCapturaDama(int i, int j) const;

        int validaDirecao(int pos_i, int pos_j) const;

        bool validaMovTras(int direcao) const;

        bool validaLimite(int i, int j) const;
        bool validaLimiteBusca(int busci, int buscj) const;

        void limpaTela();

        void criaTabuleiro();

        bool ehOponente(int i, int j) const;

        bool ehVazio(int i, int j) const;

        void imprimirLetras(bool modo) const;

        void imprimirPecas(int i, int j, const Matriz& tabuleiro) const;

        Matriz m_tabuleiro;
        int qntde_pecas_pretas;
        int qntde_pecas_brancas;
        char player_principal;
        shared_ptr <Jogada> jo;


        

};
