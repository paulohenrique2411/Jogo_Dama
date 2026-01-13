#include "Tabuleiro.h"

Tabuleiro::Tabuleiro(){
    qntde_pecas_brancas = QNTDE_PECAS;
    qntde_pecas_pretas = QNTDE_PECAS;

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

void Tabuleiro::mostraTabuleiro(const char& jogador, Matriz tabuleiro){

    if(jogador == PECAS_PRETAS){

        imprimirLetras();
    
        for(int i = 0; i  < TAM_TABULEIRO; i++){
            cout << "           " << i << " "; 

            for(int j = 0; j < TAM_TABULEIRO; j++){

                if(tabuleiro[i][j] == POS_BRANCAS || tabuleiro[i][j] == DAMAS_BRANCAS)
                {
                    BACK_BRANCO << tabuleiro[i][j];

                }else if(tabuleiro[i][j] == POS_PRETAS || tabuleiro[i][j] == DAMAS_PRETAS)
                {
                    BACK_PRETO << BOLD << tabuleiro[i][j] << BOLD_OFF;
                
                }else{
                    FUNDO_CINZA << tabuleiro[i][j];
                }
                
            }

            COR_FUNDO;

            cout << " " << i << "  \n"; 
        }

        imprimirLetras();
    }else{

        imprimirLetras(INVERTIDO);

        for(int i = TAM_TABULEIRO - 1; i >= 0 ; i--){
            cout << "            " << i << " "; 

            for (int j = TAM_TABULEIRO - 1; j >= 0; j--)
            {
                if(tabuleiro[i][j] == POS_BRANCAS || tabuleiro[i][j] == DAMAS_BRANCAS)
                {
                    BACK_BRANCO << tabuleiro[i][j];

                }else if(tabuleiro[i][j] == POS_PRETAS || tabuleiro[i][j] == DAMAS_PRETAS)
                {
                    BACK_PRETO << BOLD << tabuleiro[i][j] << BOLD_OFF;
                
                }else{
                    FUNDO_CINZA << tabuleiro[i][j];
                }
            }

            COR_FUNDO;

            cout << " " << i << "  \n"; 
       }

       imprimirLetras(INVERTIDO);
    }
}



void Tabuleiro::mostraTabuleiro(const char& jogador){

    if(jogador == PECAS_PRETAS){

        imprimirLetras();
    
        for(int i = 0; i  < TAM_TABULEIRO; i++){
            cout << "            " << i << " "; 

            for(int j = 0; j < TAM_TABULEIRO; j++){

                if(m_tabuleiro[i][j] == POS_BRANCAS || m_tabuleiro[i][j] == DAMAS_BRANCAS)
                {
                    cout << COR_PRETO << COR_BRANCA << m_tabuleiro[i][j];

                }else if(m_tabuleiro[i][j] == POS_PRETAS || m_tabuleiro[i][j] == DAMAS_PRETAS)
                {
                    BACK_PRETO << BOLD << m_tabuleiro[i][j] << BOLD_OFF;
                
                }else{
                    FUNDO_CINZA << m_tabuleiro[i][j];
                }
                
            }

            COR_FUNDO;

            cout << " " << i << "  \n";  
        }

        imprimirLetras();
    }else{

        imprimirLetras(INVERTIDO);

        for(int i = TAM_TABULEIRO - 1; i >= 0 ; i--){
            cout << "            " << i << " "; 

            for (int j = TAM_TABULEIRO - 1; j >= 0; j--)
            {
                if(m_tabuleiro[i][j] == POS_BRANCAS || m_tabuleiro[i][j] == DAMAS_BRANCAS)
                {
                    cout << COR_PRETO << COR_BRANCA << m_tabuleiro[i][j];

                }else if(m_tabuleiro[i][j] == POS_PRETAS || m_tabuleiro[i][j] == DAMAS_PRETAS)
                {
                    BACK_PRETO << m_tabuleiro[i][j];
                
                }else{
                    FUNDO_CINZA << BOLD << m_tabuleiro[i][j] << BOLD_OFF;
                }
            }

            COR_FUNDO;

            cout << " " << i << "  \n"; 
       }

       imprimirLetras(INVERTIDO);
    }

}

void Tabuleiro::imprimirLetras(int modo){

    char letras[TAM_TABULEIRO] = {'A','B','C','D','E','F','G','H'};

    if(INVERTIDO == modo){
        cout << "          ";
        for (int i = TAM_TABULEIRO; i > -1 ; i--)
        {
            cout << "  " << letras[i] << "  ";
        }
        cout << endl;

    }else{
        cout << "              ";
        for (int i = 0; i < TAM_TABULEIRO; i++)
        {
            cout << "  " << letras[i] << "  ";
        }
        cout << endl;
    }

}


void Tabuleiro::limpaTela(){
    system("clear");
}

bool Tabuleiro::validaJogada_ini(Jogada j) const
{
  if (j.getJogador() == PECAS_BRANCAS && (POS_BRANCAS == m_tabuleiro[j.getI()][j.getJ()] || DAMAS_BRANCAS == m_tabuleiro[j.getI()][j.getJ()]) )
  {
    return true;
  }
  else if(j.getJogador() == PECAS_PRETAS && (POS_PRETAS == m_tabuleiro[j.getI()][j.getJ()] || DAMAS_PRETAS == m_tabuleiro[j.getI()][j.getJ()]))
  {
    return true;
  }

  
    return false;
}

bool Tabuleiro::validaJogada_des(Jogada& j)
{

    int     direcoes[4][2] = {{-1,-1},{-1,1},{1,-1},{1,1}};
    int     posi_inicio    = j.getPosi_inicio();
    int     posj_inicio    = j.getPosj_inicio();
    int     distancia_i    = -(posi_inicio - j.getI());
    int     distancia_j    = -(posj_inicio - j.getJ());

    if(abs(distancia_i)  != abs(distancia_j)){
        j.setCaptura(false);
        return false;
    }

    int     distancia      = (abs(distancia_i) + abs(distancia_j)) / 2;
    int     direcao        = {};
    int     direcao_i      = {};
    int     direcao_j      = {};
    int     busca_i        = {};
    int     busca_j        = {};
    vector<pair<int,int>>  pos_para_captura;

    direcao = validaDirecao(distancia_i, distancia_j);

    if(m_tabuleiro[posi_inicio][posj_inicio] == POS_BRANCAS){

        if(distancia >= -1 && distancia <= 1 && m_tabuleiro[j.getI()][j.getJ()] == POS_VAZIO && !j.getCaptura() && validaMovTras(j, direcao)){
            j.setCaptura(false);
            return true;
        }else if(distancia >= -2 && distancia <= 2 && m_tabuleiro[j.getI()][j.getJ()] == POS_VAZIO){

            direcao_i = direcoes[direcao][0];
            direcao_j = direcoes[direcao][1];

            if ((m_tabuleiro[posi_inicio + direcao_i][posj_inicio + direcao_j] == POS_PRETAS ||
                m_tabuleiro[posi_inicio + direcao_i][posj_inicio + direcao_j] == DAMAS_PRETAS) && validaMovTras(j, direcao))
            {
                m_tabuleiro[posi_inicio + direcao_i][posj_inicio + direcao_j] = POS_VAZIO;
                qntde_pecas_pretas--;
                j.setCaptura(true);
                return true;
            }
            
        }

    }
    else if(m_tabuleiro[posi_inicio][posj_inicio] == DAMAS_BRANCAS){

        if(distancia >= -1 && distancia <= 1 && m_tabuleiro[j.getI()][j.getJ()] == POS_VAZIO && !j.getCaptura() && validaMovTras(j, direcao)){
            j.setCaptura(false);
            return true;
        }else if(validaLimite(distancia, distancia) && m_tabuleiro[j.getI()][j.getJ()] == POS_VAZIO){

            direcao_i = direcoes[direcao][0];
            direcao_j = direcoes[direcao][1];

            for (int i = 1; i < TAM_TABULEIRO; i++)
            {
        
                busca_i = posi_inicio + (i * direcao_i);
                busca_j = posj_inicio + (i * direcao_j);
        
                if ((m_tabuleiro[busca_i][busca_j] == POS_PRETAS || m_tabuleiro[busca_i][busca_j] == DAMAS_PRETAS) && 
                     m_tabuleiro[(busca_i + direcao_i)][(busca_j + direcao_j)] == POS_VAZIO &&
                     validaLimiteBusca(posi_inicio, posj_inicio, j.getI(), j.getJ(), busca_i, busca_j))
                {
                    pos_para_captura.push_back({busca_i, busca_j});
                    j.setCaptura(true);
                }else if((m_tabuleiro[busca_i][busca_j] == POS_BRANCAS || m_tabuleiro[busca_i][busca_j] == DAMAS_BRANCAS) &&
                    validaLimiteBusca(posi_inicio, posj_inicio, j.getI(), j.getJ(), busca_i, busca_j)){
                    return false;
                }

            }

            if(j.getCaptura() && pos_para_captura.size() == 0){
                return false;
            }

            if(pos_para_captura.size() > 0){
                for (auto [i,j] : pos_para_captura)
                {
                    m_tabuleiro[i][j] = POS_VAZIO;
                    qntde_pecas_pretas--;
                }
            
            }

            return true;
        }

    }else if(m_tabuleiro[posi_inicio][posj_inicio] == POS_PRETAS){

        if(distancia >= -1 && distancia <= 1 && m_tabuleiro[j.getI()][j.getJ()] == POS_VAZIO && !j.getCaptura() && validaMovTras(j, direcao)){
            j.setCaptura(false);
            return true;
        }else if(distancia >= -2 && distancia <= 2 && m_tabuleiro[j.getI()][j.getJ()] == POS_VAZIO){

            direcao_i = direcoes[direcao][0];
            direcao_j = direcoes[direcao][1];

            if ((m_tabuleiro[posi_inicio + direcao_i][posj_inicio + direcao_j] == POS_BRANCAS ||
                m_tabuleiro[posi_inicio + direcao_i][posj_inicio + direcao_j] == DAMAS_BRANCAS) && validaMovTras(j, direcao))
            {
                m_tabuleiro[posi_inicio + direcao_i][posj_inicio + direcao_j] = POS_VAZIO;
                qntde_pecas_brancas--;
                j.setCaptura(true);
                return true;
            }
            
        }

    }else if(m_tabuleiro[posi_inicio][posj_inicio] == DAMAS_PRETAS){

        if(distancia >= -1 && distancia <= 1 && m_tabuleiro[j.getI()][j.getJ()] == POS_VAZIO && !j.getCaptura() && validaMovTras(j, direcao)){
            j.setCaptura(false);
            return true;
        }else if(validaLimite(distancia, distancia) && m_tabuleiro[j.getI()][j.getJ()] == POS_VAZIO){

            direcao_i = direcoes[direcao][0];
            direcao_j = direcoes[direcao][1];

            for (int i = 1; i < TAM_TABULEIRO; i++)
            {
                busca_i = posi_inicio + (i * direcao_i);
                busca_j = posj_inicio + (i * direcao_j);
        
                if ((m_tabuleiro[busca_i][busca_j] == POS_BRANCAS || m_tabuleiro[busca_i][busca_j] == DAMAS_BRANCAS) &&
                    m_tabuleiro[(busca_i + direcao_i)][(busca_j + direcao_j)] == POS_VAZIO &&
                    validaLimiteBusca(posi_inicio, posj_inicio, j.getI(), j.getJ(), busca_i, busca_j))
                {
                    pos_para_captura.push_back({busca_i, busca_j});
                    j.setCaptura(true);
                }else if((m_tabuleiro[busca_i][busca_j] == POS_PRETAS || m_tabuleiro[busca_i][busca_j] == DAMAS_PRETAS) &&
                    validaLimiteBusca(posi_inicio, posj_inicio, j.getI(), j.getJ(), busca_i, busca_j)){
                    return false;
                }

            }

            if(j.getCaptura() && pos_para_captura.size() == 0){
                return false;
            }

            if(pos_para_captura.size() > 0){
                for (auto [i,j] : pos_para_captura)
                {
                    m_tabuleiro[i][j] = POS_VAZIO;
                    qntde_pecas_brancas--;
                }
            
                
            }

            return true;

        }

    }
    return false;
}

int Tabuleiro::validaDirecao(int pos_i, int pos_j){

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

bool Tabuleiro::validaMovTras(Jogada j, int direcao){

    if(j.getJogador() == PECAS_BRANCAS && (direcao == ESQUERDA_CIMA || direcao == DIREITA_CIMA) && j.getCaptura()){
        return true;
    }else if( j.getJogador() == PECAS_PRETAS && (direcao == ESQUERDA_BAIXO || direcao == DIREITA_BAIXO) && j.getCaptura()){
        return true;
    }else if(j.getJogador() == PECAS_BRANCAS && (direcao == ESQUERDA_BAIXO || direcao == DIREITA_BAIXO)){
        return true;
    }else if(j.getJogador() == PECAS_PRETAS && (direcao == ESQUERDA_CIMA || direcao == DIREITA_CIMA)){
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

bool Tabuleiro::validaLimite(int i, int j){

    if(i > -1 && i < TAM_TABULEIRO && j > -1 && j < TAM_TABULEIRO){
        return true;
    }

    return false;
}

bool Tabuleiro::validaLimiteBusca(int ini, int inj, int desi, int desj, int busci, int buscj){

if (ini < desi && inj < desj)
{
    if(busci < desi && buscj < desj && busci > ini && buscj > inj) return true;
    
}else if(ini < desi && inj > desj){

    if(busci < desi && buscj > desj && busci > ini && buscj < inj) return true;

}else if(ini > desi &&  inj < desj){

    if(busci > desi && buscj < desj && busci < ini && buscj > inj) return true;

}else if(ini > desi && inj > desj){

    if(busci > desi && buscj > desj && busci < ini && buscj < inj) return true;

}


return false;
}

bool Tabuleiro::validaCaptura(Jogada& jo){

    int     direcoes[4][2] = {{-1,-1},{-1,1},{1,-1},{1,1}};
    int     dir_i, dir_j;
    int     posi_destino = jo.getPosi_destino();
    int     posj_destino = jo.getPosj_destino();

    if(jo.getJogador() == PECAS_BRANCAS){

        if(m_tabuleiro[posi_destino][posj_destino] == POS_BRANCAS){
            for (int i = 0; i < 4; i++)
            {
                dir_i = direcoes[i][0];
                dir_j = direcoes[i][1];

                if(validaLimite(dir_i * LIMITE_SIMPLES + posi_destino , dir_j * LIMITE_SIMPLES + posj_destino)){

                    if((m_tabuleiro[(dir_i + posi_destino)][(dir_j + posj_destino)] == POS_PRETAS ||
                        m_tabuleiro[(dir_i + posi_destino)][(dir_j + posj_destino)] == DAMAS_PRETAS) && 
                        m_tabuleiro[(dir_i * LIMITE_SIMPLES + posi_destino)][(dir_j * LIMITE_SIMPLES + posj_destino)] == POS_VAZIO ){
                            return true;
                    }
                }   
            }
        }else if(m_tabuleiro[posi_destino][posj_destino] == DAMAS_BRANCAS){

            for (int i = 0; i < 4; i++)
            {
                dir_i = direcoes[i][0];
                dir_j = direcoes[i][1];

                for (int limite = 1; limite < TAM_TABULEIRO; limite++)
                {
                    if(validaLimite((dir_i * limite) + dir_i + posi_destino , (dir_j * limite) + dir_j + posj_destino)){

                        if((m_tabuleiro[((dir_i * limite) + posi_destino)][((dir_j * limite) + posj_destino)] == POS_PRETAS ||
                            m_tabuleiro[(dir_i * limite + posi_destino)][(dir_j * limite + posj_destino)] == DAMAS_PRETAS) && 
                            m_tabuleiro[((dir_i * limite) + dir_i + posi_destino)][((dir_j * limite) + dir_j + posj_destino)] == POS_VAZIO ){
                                return true;
                        }else{
                            break;
                        }
                    }
                }
                   
            }

        }
    
    }else if(jo.getJogador() == PECAS_PRETAS){

        if(m_tabuleiro[posi_destino][posj_destino] == POS_PRETAS){
            for (int i = 0; i < 4; i++)
            {
                dir_i = direcoes[i][0];
                dir_j = direcoes[i][1];

                    if( validaLimite(dir_i * LIMITE_SIMPLES + posi_destino , dir_j * LIMITE_SIMPLES + posj_destino) ){

                            if((m_tabuleiro[(dir_i + posi_destino)][(dir_j + posj_destino)] == POS_BRANCAS ||
                                m_tabuleiro[(dir_i + posi_destino)][(dir_j + posj_destino)] == DAMAS_BRANCAS) && 
                                m_tabuleiro[(dir_i * LIMITE_SIMPLES + posi_destino)][(dir_j * LIMITE_SIMPLES + posj_destino)] == POS_VAZIO ){
                                    return true;
                            }
                        }   
            }
        }else if(m_tabuleiro[posi_destino][posj_destino] == DAMAS_PRETAS){

            for (int i = 0; i < 4; i++)
            {
                dir_i = direcoes[i][0];
                dir_j = direcoes[i][1];

                for (int limite = 1; limite < TAM_TABULEIRO; limite++)
                {
                    if(validaLimite((dir_i * limite) + dir_i + posi_destino , (dir_j * limite) + dir_j + posj_destino)){

                        if((m_tabuleiro[((dir_i * limite) + posi_destino)][((dir_j * limite) + posj_destino)] == POS_BRANCAS ||
                            m_tabuleiro[(dir_i * limite + posi_destino)][(dir_j * limite + posj_destino)] == DAMAS_BRANCAS) && 
                            m_tabuleiro[((dir_i * limite) + dir_i + posi_destino)][((dir_j * limite) + dir_j + posj_destino)] == POS_VAZIO ){
                                return true;
                        }else{
                            break;
                        }
                    }
                }
                   
            }

        }
    
    }
    

    return false;

}

bool Tabuleiro::validaCapturaAll(Jogada& jo){

    int     direcoes[4][2] = {{-1,-1},{-1,1},{1,-1},{1,1}};
    int     dir_i, dir_j;

    if(jo.getJogador() == PECAS_BRANCAS){

        for (int i = 0; i < TAM_TABULEIRO; i++)
        {
            for (int j = 0; j < TAM_TABULEIRO; j++)
            {
        

        if(m_tabuleiro[i][j] == POS_BRANCAS){
            for (int di = 0; di < 4; di++)
            {
                dir_i = direcoes[di][0];
                dir_j = direcoes[di][1];

                if(validaLimite( i + dir_i * LIMITE_SIMPLES , j + dir_j * LIMITE_SIMPLES) && di != ESQUERDA_CIMA && di != DIREITA_CIMA){

                    if((m_tabuleiro[(dir_i + i)][(dir_j + j)] == POS_PRETAS  || m_tabuleiro[(dir_i + i)][(dir_j + j)] == DAMAS_PRETAS) && 
                        m_tabuleiro[(dir_i * LIMITE_SIMPLES + i)][(dir_j * LIMITE_SIMPLES + j)] == POS_VAZIO ){
                            return true;
                    }
                }   
            }
        }else if(m_tabuleiro[i][j] == DAMAS_BRANCAS){

            for (int di = 0; di < 4; di++)
            {
                dir_i = direcoes[di][0];
                dir_j = direcoes[di][1];

                for (int limite = 1; limite < TAM_TABULEIRO; limite++)
                {
                    if(validaLimite((dir_i * limite) + dir_i + i , (dir_j * limite) + dir_j + j)){

                        if((m_tabuleiro[((dir_i * limite) + i)][((dir_j * limite) + j)] == POS_PRETAS || m_tabuleiro[((dir_i * limite) + i)][((dir_j * limite) + j)] == DAMAS_PRETAS) && 
                            m_tabuleiro[((dir_i * limite) + dir_i + i)][((dir_j * limite) + dir_j + j)] == POS_VAZIO ){
                                return true;
                        }
                    }else{
                        break;
                    }
                }
                   
            }

        }

         }
            
        }
    
    }else if(jo.getJogador() == PECAS_PRETAS){

        for (int i = 0; i < TAM_TABULEIRO; i++)
        {
            for (int j = 0; j < TAM_TABULEIRO; j++)
            {
                
            
        

        if(m_tabuleiro[i][j] == POS_PRETAS){

        for (int di = 0; di < 4; di++)
        {
            dir_i = direcoes[di][0];
            dir_j = direcoes[di][1];

                if( validaLimite(dir_i * LIMITE_SIMPLES + i , dir_j * LIMITE_SIMPLES + j) && di != ESQUERDA_BAIXO && di != DIREITA_BAIXO){

                        if((m_tabuleiro[(dir_i + i)][(dir_j + j)] == POS_BRANCAS || m_tabuleiro[(dir_i + i)][(dir_j + j)] == DAMAS_BRANCAS) && 
                            m_tabuleiro[(dir_i * LIMITE_SIMPLES + i)][(dir_j * LIMITE_SIMPLES + j)] == POS_VAZIO ){
                                return true;
                        }
                    }   
        }
        }else if(m_tabuleiro[i][j] == DAMAS_PRETAS){

            for (int di = 0; di < 4; di++)
            {
                dir_i = direcoes[di][0];
                dir_j = direcoes[di][1];

                for (int limite = 1; limite < TAM_TABULEIRO; limite++)
                {
                    if(validaLimite((dir_i * limite) + dir_i + i , (dir_j * limite) + dir_j + j)){

                        if((m_tabuleiro[((dir_i * limite) + i)][((dir_j * limite) + j)] == POS_BRANCAS || m_tabuleiro[(dir_i * limite + i)][(dir_j * limite + j)] == DAMAS_BRANCAS) && 
                            m_tabuleiro[((dir_i * limite) + dir_i + i)][((dir_j * limite) + dir_j + j)] == POS_VAZIO ){
                                return true;
                        }
                    }else{
                        break;
                    }
                }
                   
            }

        }
        
        }
            
        }
    
    }

    return false;

}


void Tabuleiro::alteraTabuleiro(Jogada j){

    if(j.getJogador() == PECAS_BRANCAS){
        if(m_tabuleiro[j.getPosi_inicio()][j.getPosj_inicio()] == POS_BRANCAS){
            m_tabuleiro[j.getPosi_inicio()][j.getPosj_inicio()] = POS_VAZIO;
            m_tabuleiro[j.getPosi_destino()][j.getPosj_destino()] = POS_BRANCAS;

        }else if(m_tabuleiro[j.getPosi_inicio()][j.getPosj_inicio()] == DAMAS_BRANCAS){
            m_tabuleiro[j.getPosi_inicio()][j.getPosj_inicio()] = POS_VAZIO;
            m_tabuleiro[j.getPosi_destino()][j.getPosj_destino()] = DAMAS_BRANCAS;

        }
    
    }else if(j.getJogador() == PECAS_PRETAS)
    {
        if(m_tabuleiro[j.getPosi_inicio()][j.getPosj_inicio()] == POS_PRETAS){
            m_tabuleiro[j.getPosi_inicio()][j.getPosj_inicio()] = POS_VAZIO;
            m_tabuleiro[j.getPosi_destino()][j.getPosj_destino()] = POS_PRETAS;

        }else if(m_tabuleiro[j.getPosi_inicio()][j.getPosj_inicio()] == DAMAS_PRETAS){
            m_tabuleiro[j.getPosi_inicio()][j.getPosj_inicio()] = POS_VAZIO;
            m_tabuleiro[j.getPosi_destino()][j.getPosj_destino()] = DAMAS_PRETAS;

        }
        
    }
    
}

void Tabuleiro::ultimaJogada(Jogada j){

    char letras[TAM_TABULEIRO] = {'A','B','C','D','E','F','G','H'};

    SINALIZA
    cout << "                ultima jogada:  " << letras[j.getPosj_inicio()] << j.getPosi_inicio() << " -> " << letras[j.getPosj_destino()] << j.getPosi_destino() << endl;
    SINALIZA

}

Matriz Tabuleiro::copiaTabuleiro(){

    Matriz copia_tabuleiro;

    for(int i = 0; i  < TAM_TABULEIRO; i++){
        for(int j = 0; j < TAM_TABULEIRO; j++){
            copia_tabuleiro[i][j] = m_tabuleiro[i][j]; 
        }
    }

    return copia_tabuleiro;

}

void Tabuleiro::selecionaPos(Jogada j){

    Matriz copia_tabuleiro = copiaTabuleiro();
    copia_tabuleiro[j.getI()][j.getJ()] = POS_SELECAO;
    mostraTabuleiro(j.getJogador(), copia_tabuleiro);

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