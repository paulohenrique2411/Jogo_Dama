#include "Jogada.h"

Jogada::Jogada(){

    select_i     =  {};
    select_j     =  {};
    posi_inicio  =  {};
    posj_inicio  =  {};
    posi_destino =  {};
    posj_destino =  {};
    finalpartida =  {};
}

bool Jogada::getCaptura(){
    return captura;
}

void Jogada::setCaptura(bool captura){
    this->captura = captura;
}

void Jogada::addI(){
  if(select_i + 1 < TAM_TABULEIRO)  select_i++;
}

void Jogada::dimI(){
  if(select_i - 1 > -1 ) select_i--;
}

void Jogada::addJ(){
  if(select_j + 1 < TAM_TABULEIRO) select_j++;
}

void Jogada::dimJ(){
  if(select_j - 1 > -1 )  select_j--;
}

void Jogada::setI(int i){
    select_i = i;
}

void Jogada::setJ(int j){
    select_j = j;
}

int Jogada::getI(){
    return select_i;
}

int Jogada::getJ(){
    return select_j;
}


void Jogada::setInicio(int posicao_i){
    if (posicao_i > -1 && posicao_i < TAM_TABULEIRO)
    {
        posi_inicio = posicao_i;
    }
}

void Jogada::setJnicio(int posicao_j){
     if (posicao_j > -1 && posicao_j < TAM_TABULEIRO)
    {
        posj_inicio = posicao_j;
    }
}

void Jogada::setIdestino(int posicao_i){
    if (posicao_i > -1 && posicao_i < TAM_TABULEIRO)
    {
        posi_destino = posicao_i;
    }
}

void Jogada::setJdestino(int posicao_j){
     if (posicao_j > -1 && posicao_j < TAM_TABULEIRO)
    {
        posj_destino = posicao_j;
    }
}




void Jogada::alteraJogador(){

    (jogador == PECAS_BRANCAS)? jogador = PECAS_PRETAS :  jogador = PECAS_BRANCAS;
    
}

void Jogada::setJogador(const char& jogador){
    this->jogador = jogador;
}

char Jogada::getJogador() const{
    return jogador;
}

int  Jogada::getPosi_inicio() const{
    return posi_inicio;
}

int  Jogada::getPosj_inicio() const{
    return posj_inicio;
}

int  Jogada::getPosi_destino() const{
    return posi_destino;
}

int  Jogada::getPosj_destino() const{
    return posj_destino;
}

void Jogada::setFinalPartida(int tipo){
    finalpartida = tipo;
}

int Jogada::getFinalPartida(){
    return finalpartida;
}

void Jogada::setDama(bool valor){
    dama = valor;
}

bool Jogada::getDama(){
    return dama;
}

void Jogada::setUltimaJogada(){

    char letras[TAM_TABULEIRO] = {'A','B','C','D','E','F','G','H'};

    ultima_jogada = letras[posj_inicio];
    ultima_jogada += to_string(posi_inicio) + " -> "; 
    ultima_jogada += letras[posj_destino];
    ultima_jogada += to_string(posi_destino);
}

string Jogada::getUltimaJogada(){
    return ultima_jogada;
}


bool Jogada::getSeqCap(){
    return seqCap;
}

void Jogada::setSeqCap(bool sequencia){
    seqCap = sequencia;
}