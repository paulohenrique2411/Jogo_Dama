#include "Conexao.h"

Conexao::Conexao(){

    memset(&m_socket_escuta, 0, sizeof(m_socket_escuta));
    iniciaServ();
}

Conexao::~Conexao(){
    fecharConexoes();
}

template <typename T>
string Conexao::s(T texto){

    stringstream ss;

    ss << texto;

    return  ss.str();
}


void Conexao::iniciaServ(){

    int ret;


    m_socket_escuta = socket(AF_INET, SOCK_STREAM, 0);

    if(m_socket_escuta == 0){
        perror("[ERROR] Erro ao criar o socket de escuta.");
        exit(EXIT_FAILURE);
    }

    sockaddr_in endereco_servidor;

    endereco_servidor.sin_family = AF_INET;
    endereco_servidor.sin_port = htons(PORTA);
    endereco_servidor.sin_addr.s_addr = INADDR_ANY;

    ret = bind(m_socket_escuta, (struct sockaddr*)&endereco_servidor, sizeof(endereco_servidor));

    if(ret < 0){
        perror("[ERROR] falha ao tentar realizar o bind.");
        exit(EXIT_FAILURE);
    }

    listen(m_socket_escuta, MAXCON);

    cout << "[INFO] Servidor Iniciado com Sucesso\n";
}

int Conexao::novaConexao(){

    sockaddr_in endereco_jogador;
    socklen_t client_size =sizeof(endereco_jogador);
    
    int socket_client = accept(m_socket_escuta, (struct sockaddr*)&endereco_jogador, &client_size);

    if(socket_client < 0){
        perror("[ERROR] Falha ao tentar aceitar a conexão do jogador");
        return {};
    }

    return socket_client;

}


bool Conexao::send_msg(string jogador, string mensagem){
    
    if(m_jogadores.find(jogador) == m_jogadores.end()) return false;

    int socket = m_jogadores[jogador];

    int ret = send(socket,mensagem.c_str(), mensagem.length(),0);

    if(ret < 0){
        cout << "[ERROR] Falha ao enviar mensagem para o socket " << socket << endl;
        fecharConexao(jogador);
        return false;
    }
    
    cout << "Mensagem enviada para o socket " << m_jogadores[jogador] << " :" << mensagem << endl;
    

    return true;
}

bool Conexao::receive_msg(string jogador, string& mensagem){

    if(m_jogadores.find(jogador) == m_jogadores.end()) return false;

    char buffer[256] = {};

    int bytes = recv(m_jogadores[jogador], buffer, sizeof(buffer) - 1, 0);

    if(bytes <= 0){
        cout << "[ERROR] falha ao receber a mensagem do jogador " << jogador << " do socket " << m_jogadores[jogador] << endl;
        fecharConexao(jogador);
        return false;
    }

    mensagem = string(buffer);

    cout << "Mensagem recebida do socket " << m_jogadores[jogador] << " :" << mensagem << endl;

    return true;
}



void Conexao::fecharConexao(string jogador){

    if(m_jogadores.count(jogador)){
        close(m_jogadores[jogador]);
        m_jogadores.erase(jogador);
    }else{
        perror("[INFO] O jogador com esse caracter não está disponivel.");
    }
}

void Conexao::fecharConexoes(){

    if(m_jogadores.size() > 0){
        for (auto [key, socket] : m_jogadores)
        {
            close(socket);
        }        
    }
    m_jogadores.clear();
}

bool Conexao::conexaoJogadores(){

    cout << "[INFO] Aguardando jogadores realizarem a conexão\n";
   while (m_jogadores.size() < 2)
   {
        int socket_jogador = novaConexao();

        
        if(!addConexao(socket_jogador)) return false;
        
   }
   send_msg(s(PECAS_BRANCAS),s(PECAS_BRANCAS));
   send_msg(s(PECAS_PRETAS), s(PECAS_PRETAS));
   return true;
}

bool Conexao::addConexao(const int socket_jogador){

    if(m_jogadores.size() + 1 < 3){
    
        if (m_jogadores.size() == 0 )
        {
            cout << socket_jogador << endl;
            m_jogadores.insert({s(PECAS_BRANCAS), socket_jogador});
            cout << "[INFO] Conexão do jogador das peças " << PECAS_BRANCAS << " realizada com sucesso.\n";
        }else{
            m_jogadores.insert({s(PECAS_PRETAS), socket_jogador});
            cout << "[INFO] Conexão do jogador das peças " << PECAS_PRETAS << " realizada com sucesso.\n";
        }

    }else{
        perror("[INFO] Houve uma tenativa de conexão porém a quantidade de jogadores possiveis foi excedida para essa partida.\n");
        return false;
    }

    return true;
}


int Conexao::obterRetorno(string mensagem){
    
    for (size_t i = 0; i < mensagem.size(); i++)
    {
        if(i == 9 && mensagem[i] == ';'){
            return mensagem[i + 1] - '0';
        }
    }

    return 0;
}