#include "Tabuleiro.h"


const string    Tabuleiro::POS_VAZIO       = "|___|";
const string    Tabuleiro::POS_BRANCAS     = "|_W_|";
const string    Tabuleiro::DAMAS_BRANCAS   = "|DW_|";
const string    Tabuleiro::POS_PRETAS      = "|_B_|";
const string    Tabuleiro::DAMAS_PRETAS    = "|DB_|";
const string    Tabuleiro::POS_SELECAO     = "|_X_|";
const string    Tabuleiro::COR_BRANCA      = "\033[47m";
const string    Tabuleiro::COR_PRETO       = "\033[30m";
const string    Tabuleiro::COR_CIANO       = "\033[46m";
const string    Tabuleiro::RESETA_COR      = "\033[0m";

Tabuleiro::Tabuleiro(shared_ptr <Jogada> jo): jo(jo){
    qntde_pecas_brancas = QNTDE_PECAS;
    qntde_pecas_pretas = QNTDE_PECAS;

    player_principal = jo->getJogador();
    criaTabuleiro();
}

void Tabuleiro::criaTabuleiro(){
 
    for(int i = 0; i < TAM_TABULEIRO; i++){
        for (int j = 0; j < TAM_TABULEIRO; j++)
        {
            if ((j % 2) == 0 && (i == 0 || i == 2))
            {
                m_tabuleiro[i][j] = POS_BRANCAS;

            }else if( i == 1 && (j % 2) == 1)
            {

                m_tabuleiro[i][j] = POS_BRANCAS;

            }
            else if((j % 2) == 1 && (i == 5 || i == 7))
            {

                m_tabuleiro[i][j] = POS_PRETAS;

            }else if( i == 6 && (j % 2) == 0){

                m_tabuleiro[i][j] = POS_PRETAS;

            }else{

                m_tabuleiro[i][j] = POS_VAZIO;

            }
            
        }
    }
    
}

void Tabuleiro::mostraTabuleiro(const char& jogador, Matriz tabuleiro) const{

   int tipo = (jogador == PECAS_BRANCAS)? INVERTIDO: NORMAL;

   int inicio = (tipo)? 0 : TAM_TABULEIRO - 1;
   int fim    = (tipo)? TAM_TABULEIRO: -1;
   int passo  = (tipo)? 1 : -1;

   imprimirLetras(tipo);

   for (int i = inicio; i != fim; i += passo)
   {
        cout << "           " << i << " "; 
        for(int j = inicio; j != fim; j += passo){
            imprimirPecas(i, j, tabuleiro);
        }
        
        COR_FUNDO;

        cout << " " << i << "  \n"; 
   }

   imprimirLetras(tipo);
    
}

void Tabuleiro::imprimirPecas(int i, int j, const Matriz& tabuleiro) const{

    string valor = tabuleiro[i][j]; 

        if(valor == POS_BRANCAS || valor == DAMAS_BRANCAS)
        {
            BACK_BRANCO << valor;

        }else if(valor == POS_PRETAS || valor == DAMAS_PRETAS)
        {
            BACK_PRETO << BOLD << valor << BOLD_OFF;
        
        }else{
            FUNDO_CINZA << valor;
        }

}



void Tabuleiro::mostraTabuleiro() const{

    int tipo = (player_principal== PECAS_BRANCAS)? INVERTIDO: NORMAL;

   int inicio = (tipo)? 0 : TAM_TABULEIRO - 1;
   int fim    = (tipo)? TAM_TABULEIRO: -1;
   int passo  = (tipo)? 1 : -1;

   imprimirLetras(tipo);

   for (int i = inicio; i != fim; i += passo)
   {
        cout << "           " << i << " "; 
        for(int j = inicio; j != fim; j += passo){
            imprimirPecas(i, j, m_tabuleiro);
        }
        
        COR_FUNDO;

        cout << " " << i << "  \n"; 
   }

   imprimirLetras(tipo);

}

void Tabuleiro::imprimirLetras(bool modo) const {

    char letras[TAM_TABULEIRO] = {'A','B','C','D','E','F','G','H'};
    int inicio;
    int fim;
    int passo;

    inicio = (modo)? 0: TAM_TABULEIRO;
    fim    = (modo)? TAM_TABULEIRO: -1;
    passo  = (modo)? 1: -1;

    (modo)? cout << "             ": cout << "         ";
    for (int i = inicio; i != fim; i+= passo)
    {
        cout << "  " << letras[i] << "  ";
    }
    cout << endl;

}


void Tabuleiro::limpaTela(){
    system("clear");
}

bool Tabuleiro::validaJogada_ini()
{
    string peca_normal     = (jo->getJogador() == PECAS_BRANCAS)? POS_BRANCAS: POS_PRETAS;
    string peca_dama       = (jo->getJogador() == PECAS_BRANCAS)? DAMAS_BRANCAS: DAMAS_PRETAS;
 
    if(peca_normal == m_tabuleiro[jo->getI()][jo->getJ()]){
        jo->setDama(false);
        return true;
    }else if(peca_dama == m_tabuleiro[jo->getI()][jo->getJ()]){
        jo->setDama(true);
        return true;
    }

    return false;
}

bool Tabuleiro::validaJogada_des()
{

    if( !jo->getDama() && validaMovSimples()){
        return true;
    }
    else if( jo->getDama() && validaMovDama()){
        return true;
    }

    return false;
}

bool Tabuleiro::ehOponente(int i, int j) const{
    if(!validaLimite(i, j))return false;

    string peca = m_tabuleiro[i][j];
    if (peca == POS_VAZIO)return false;

    if (jo->getJogador() == PECAS_BRANCAS)
    {
        return (peca == POS_PRETAS || peca == DAMAS_PRETAS);
    }
    
  return (peca == POS_BRANCAS || peca == DAMAS_BRANCAS);
}

bool Tabuleiro::ehVazio(int i, int j) const{
    if(!validaLimite(i, j))return false;
    return m_tabuleiro[i][j] == POS_VAZIO;
}

bool Tabuleiro::validaMovSimples(){

    int i_origem  = jo->getPosi_inicio();
    int j_origem  = jo->getPosj_inicio();
    int i_destino = jo->getI();
    int j_destino = jo->getJ();

    // delta (diferença entre o destino e a origem)
    int delta_i = i_destino - i_origem;
    int delta_j = j_destino - j_origem;

    if(abs(delta_i) != abs(delta_j)) return false;

    if(!ehVazio(i_destino, j_destino)) return false;

    int distancia = abs(delta_i);

    int direcao_enum = validaDirecao(delta_i, delta_j);

    if(distancia == 1){
        if(jo->getCaptura()) return false;

        return validaMovTras(direcao_enum);
    }else if(distancia == 2){

        if(!validaMovTras(direcao_enum)) return false;

        int i_meio = i_origem + (delta_i / 2);
        int j_meio = j_origem + (delta_j / 2);

        if(ehOponente(i_meio, j_meio)){

            m_tabuleiro[i_meio][j_meio] = POS_VAZIO;

            (jo->getJogador() == PECAS_BRANCAS)? qntde_pecas_pretas-- : qntde_pecas_brancas--;

            jo->setCaptura(true);

            return true;
        }

    }

    return false;
}

bool Tabuleiro::validaMovDama(){

    int  direcoes[4][2] = {{-1,-1},{-1,1},{1,-1},{1,1}};
    int  i_origem  = jo->getPosi_inicio();
    int  j_origem  = jo->getPosj_inicio();
    int  i_destino = jo->getI();
    int  j_destino = jo->getJ();

    int  delta_i = i_destino - i_origem;
    int  delta_j = j_destino - j_origem;

    if(abs(delta_i) != abs(delta_j)) return false;

    if(!ehVazio(i_destino, j_destino)) return false;

    int  direcao_enum = validaDirecao(delta_i, delta_j);

    int  di = direcoes[direcao_enum][0];
    int  dj = direcoes[direcao_enum][1];

    vector<pair<int,int>> pos_para_captura;

    for(int k = 1; k < TAM_TABULEIRO; k++){

        int linha  = i_origem + (k * di);
        int coluna = j_origem + (k * dj);

        if (!validaLimiteBusca(linha, coluna)) break;
        
        if (ehOponente(linha, coluna) && ehVazio(linha + di, coluna + dj))
        {
            pos_para_captura.push_back({linha, coluna});
            
        }else if(!ehOponente(linha, coluna) && !ehVazio(linha, coluna)){
            return false;
        }
        
    }

    if(jo->getCaptura() && pos_para_captura.size() == 0){
        return false;
    }

    if(pos_para_captura.size() > 0){
        for (auto [i,j] : pos_para_captura)
        {
            m_tabuleiro[i][j] = POS_VAZIO;
            (jo->getJogador() == PECAS_BRANCAS)? qntde_pecas_pretas--: qntde_pecas_brancas--;
        }
        jo->setCaptura(true);
    }

    

    return true;

}

int Tabuleiro::validaDirecao(int pos_i, int pos_j) const{

    if(pos_i < 0 && pos_j < 0)
    {
        return ESQUERDA_CIMA;
    }else if(pos_i < 0 && pos_j > 0)
    {
        return DIREITA_CIMA;
    }else if(pos_i > 0 && pos_j < 0)
    {
        return ESQUERDA_BAIXO;
    }else
    {
        return DIREITA_BAIXO;
    }

}

bool Tabuleiro::validaMovTras(int direcao) const{

    if(jo->getJogador() == PECAS_BRANCAS && (direcao == ESQUERDA_CIMA || direcao == DIREITA_CIMA) && jo->getSeqCap()){
        return true;
    }else if( jo->getJogador() == PECAS_PRETAS && (direcao == ESQUERDA_BAIXO || direcao == DIREITA_BAIXO) && jo->getSeqCap()){
        return true;
    }else if(jo->getJogador() == PECAS_BRANCAS && (direcao == ESQUERDA_BAIXO || direcao == DIREITA_BAIXO)){
        return true;
    }else if(jo->getJogador() == PECAS_PRETAS && (direcao == ESQUERDA_CIMA || direcao == DIREITA_CIMA)){
        return true;
    }

    return false;
}

void Tabuleiro::verificarDama(){
    for (size_t i = 0; i < TAM_TABULEIRO; i++)
    {
        if(m_tabuleiro[0][i] == POS_PRETAS){
            m_tabuleiro[0][i] = DAMAS_PRETAS;
        }else if(m_tabuleiro[TAM_TABULEIRO - 1][i] == POS_BRANCAS){
            m_tabuleiro[TAM_TABULEIRO - 1][i] = DAMAS_BRANCAS;
        }
    }
    
}

bool Tabuleiro::validaLimite(int i, int j) const {

    if(i > -1 && i < TAM_TABULEIRO && j > -1 && j < TAM_TABULEIRO){
        return true;
    }

    return false;
}

bool Tabuleiro::validaLimiteBusca(int busci, int buscj) const{ // Valida se a busca está sendo realizada dentro do limite do movimento

    int     i_ini    = jo->getPosi_inicio();
    int     j_ini    = jo->getPosj_inicio();
    int     i_des   = jo->getI();
    int     j_des   = jo->getJ();


    if (i_ini < i_des && j_ini < j_des)
    {
        if(busci < i_des 
            && buscj < j_des 
            && busci > i_ini 
            && buscj > j_ini) return true;
        
    }else if(i_ini < i_des && j_ini > j_des){

        if(busci < i_des 
            && buscj > j_des 
            && busci > i_ini 
            && buscj < j_ini) return true;


    }else if(i_ini > i_des &&  j_ini < j_des){

        if(busci > i_des 
            && buscj < j_des 
            && busci < i_ini 
            && buscj > j_ini) return true;

    }else if(i_ini > i_des && j_ini > j_des){

        if(busci > i_des 
            && buscj > j_des 
            && busci < i_ini 
            && buscj < j_ini) return true;

    }


return false;
}

bool Tabuleiro::validaCapturaJogada() const{

    int i = jo->getI();
    int j = jo->getJ();

    if(m_tabuleiro[i][j] == POS_BRANCAS || m_tabuleiro[i][j] == POS_PRETAS){
        return validaCapturaSimples(i,j);
    }else if(m_tabuleiro[i][j] == DAMAS_BRANCAS || m_tabuleiro[i][j] == DAMAS_PRETAS){
        return validaCapturaDama(i,j);
    }

    return false;
}

bool Tabuleiro::validaCapturaAll() const{
    
    string  jogador_atual, dama_atual;
    (jo->getJogador() == PECAS_BRANCAS)? jogador_atual = POS_BRANCAS: jogador_atual = POS_PRETAS;
    (jo->getJogador() == PECAS_BRANCAS)? dama_atual = DAMAS_BRANCAS: dama_atual = DAMAS_PRETAS;

    for (int i = 0; i < TAM_TABULEIRO; i++)
        {
            for (int j = 0; j < TAM_TABULEIRO; j++)
            {
    
                if(m_tabuleiro[i][j] == jogador_atual && validaCapturaSimples(i, j)){
                    return true;
                }else if(m_tabuleiro[i][j] ==  dama_atual && validaCapturaDama(i , j)){
                    return true;
                }

            }
        }


    return false;

}

bool Tabuleiro::validaCapturaSimples(int i,int j) const{

    int         direcoes[4][2] = {{-1,-1},{-1,1},{1,-1},{1,1}};

    for (auto di : direcoes)
    {
        int direcao = validaDirecao(di[0], di[1]);
        
        if(!validaMovTras(direcao)) continue;

        int dir_i = di[0];
        int dir_j = di[1];

        if(validaLimite( i + dir_i * LIMITE_SIMPLES , j + dir_j * LIMITE_SIMPLES)){

            if( ehOponente(dir_i + i , dir_j + j) && ehVazio((dir_i * LIMITE_SIMPLES) + i, (dir_j * LIMITE_SIMPLES) + j)){
                    return true;
            }
        }
    }
    
            
    return false;
}

bool Tabuleiro::validaCapturaDama(int i , int j) const{

    int         direcoes[4][2] = {{-1,-1},{-1,1},{1,-1},{1,1}};

    for(const auto& dir : direcoes){
        int di = dir[0];
        int dj = dir[1];

        bool inimigoEncontrado = false;

        for (int k = 1; k < TAM_TABULEIRO; k++)
        {
            int linha = i + (di * k);
            int coluna = j + (dj * k);

            if (!validaLimite(linha, coluna)) break;

            if(!inimigoEncontrado){
                if (ehOponente(linha, coluna))
                {
                    inimigoEncontrado = true;
                }else if(!ehVazio(linha, coluna)){
                    break;
                }
            }else{

                if(ehVazio(linha, coluna)){
                    return true;
                }else{
                    break;
                }
            }
        }
    }

    return false;
}


void Tabuleiro::alteraTabuleiro(){
    
    string peca_normal, peca_dama ;
    (jo->getJogador() == PECAS_BRANCAS)? peca_normal = POS_BRANCAS: peca_normal = POS_PRETAS;
    (jo->getJogador() == PECAS_BRANCAS)? peca_dama = DAMAS_BRANCAS: peca_dama = DAMAS_PRETAS;


    if(m_tabuleiro[jo->getPosi_inicio()][jo->getPosj_inicio()] == peca_normal){
        m_tabuleiro[jo->getPosi_inicio()][jo->getPosj_inicio()] = POS_VAZIO;
        m_tabuleiro[jo->getPosi_destino()][jo->getPosj_destino()] = peca_normal;
    }else if(m_tabuleiro[jo->getPosi_inicio()][jo->getPosj_inicio()] == peca_dama){
        m_tabuleiro[jo->getPosi_inicio()][jo->getPosj_inicio()] = POS_VAZIO;
        m_tabuleiro[jo->getPosi_destino()][jo->getPosj_destino()] = peca_dama;
    }

    verificarDama();
    
}

void Tabuleiro::ultimaJogada() const{

    SINALIZA
    cout << "                ultima jogada:  " << jo->getUltimaJogada() << endl;
    SINALIZA

}

Matriz Tabuleiro::copiaTabuleiro() const{

    Matriz copia_tabuleiro;

    for(int i = 0; i  < TAM_TABULEIRO; i++){
        for(int j = 0; j < TAM_TABULEIRO; j++){
            copia_tabuleiro[i][j] = m_tabuleiro[i][j]; 
        }
    }

    return copia_tabuleiro;

}

void Tabuleiro::selecionaPos() const{

    Matriz copia_tabuleiro = copiaTabuleiro();
    copia_tabuleiro[jo->getI()][jo->getJ()] = POS_SELECAO;
    mostraTabuleiro(jo->getJogador(), copia_tabuleiro);

}

void Tabuleiro::alterateste(int i, int j, string peca){

    m_tabuleiro[i][j] = peca;
}


int Tabuleiro::getQntde_brancas(){
    return qntde_pecas_brancas;
}
int Tabuleiro::getQntde_pretas(){
    return qntde_pecas_pretas;
}

bool Tabuleiro::verificaVitoria(){
    if(qntde_pecas_brancas == 0 || qntde_pecas_pretas == 0){
        return true;
    }
    return false;
}

void Tabuleiro::resetaPartida(){
    qntde_pecas_brancas = QNTDE_PECAS;
    qntde_pecas_pretas = QNTDE_PECAS;

    criaTabuleiro();
}


void Tabuleiro::mostraSelecao(){
    limpaTela();
    msgJogadorVez();
    selecionaPos();
    SINALIZA
}

void Tabuleiro::mostraJogada(int opcao, bool vez){
    limpaTela();
    
    switch (opcao)
    {
    case M_CAPTURA: (vez)? msgCapturaNovamente() : msgCaptura(jo->getJogador());                           break;
    
    case JOGADOR:  (vez)?  msgJogadorVez(): msgJogadorVez(jo->getJogador());   break;
    
    case M_CAPTURA_NV: (vez)? msgCapturarNv() : msgCapturarNv(jo->getJogador());                        break;
    
    case M_NOVAMENTE:  (vez)? msgJogadaInv() : msgJogadaInv(jo->getJogador());                          break;
    default:
        break;
    }

    mostraTabuleiro();
    ultimaJogada();
}