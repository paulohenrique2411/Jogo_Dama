#include "Conexao.h"

Conexao::Conexao(){

    memset(&m_socket_escuta, 0, sizeof(m_socket_escuta));
    iniciaServ();
}

Conexao::~Conexao(){
    fecharConexoes();
}

void Conexao::iniciaServ(){

    m_socket_escuta = socket(AF_INET, SOCK_STREAM, 0);

    if(m_socket_escuta == 0){
        perror("[ERROR] Erro ao criar o socket de escuta.");
        exit(EXIT_FAILURE);
    }

    sockaddr_in endereco_servidor;

    endereco_servidor.sin_family = AF_INET;
    endereco_servidor.sin_port = htons(PORTA);
    endereco_servidor.sin_addr.s_addr = INADDR_ANY;

    if(bind(m_socket_escuta, (struct sockaddr*)&endereco_servidor, sizeof(endereco_servidor)) < 0){
        perror("[ERROR] falha ao tentar realizar o bind.");
        exit(EXIT_FAILURE);
    }

    listen(m_socket_escuta, MAXCON);

    cout << "[INFO] Servidor Iniciado com Sucesso\n";
}

int Conexao::novaConexao(){

    sockaddr_in     endereco_jogador;
    socklen_t       client_size = sizeof(endereco_jogador);
    int             socket_client = accept(m_socket_escuta, (struct sockaddr*)&endereco_jogador, &client_size);

    if(socket_client < 0){
        perror("[ERROR] Falha ao tentar aceitar a conexão do jogador");
        return {};
    }

    return socket_client;
}


bool Conexao::send_msg(int socket, string mensagem){    

    if(send(socket,mensagem.c_str(), mensagem.length(),0) < 0){
        cout << "[ERROR] Falha ao enviar mensagem para o socket " << socket << endl;
        fecharConexoes();
        return false;
    }
    
    cout << "Mensagem enviada para o socket " << socket << " :" << mensagem << endl;
    
    return true;
}

bool Conexao::receive_msg(int socket, string& mensagem){

    char buffer[256] = {};

    int bytes = recv(socket, buffer, sizeof(buffer) - 1, 0);

    if(bytes <= 0){
        cout << "[ERROR] falha ao receber a mensagem do jogador do socket " << socket << endl;
        fecharConexoes();
        return false;
    }

    mensagem = string(buffer);

    cout << "Mensagem recebida do socket " << socket << " :" << mensagem << endl;

    return true;
}

void Conexao::fecharConexoes(){

    if(m_jogadores.size() > 0){
        for (auto socket : m_jogadores)
        {
            close(socket);
        }        
    }
    m_jogadores.clear();
}

void Conexao::conexaoJogadores(){

   cout << "[INFO] Aguardando jogadores realizarem a conexão\n";
   
   while (m_jogadores.size() < 2)
   {
        int socket_jogador = novaConexao();

        if(m_jogadores.size() == 0){
            send_msg(socket_jogador,string(PECAS_BRANCAS));
            m_jogadores.push_back(socket_jogador);
            cout << "[INFO] Conexão do jogador das peças " << PECAS_BRANCAS << " realizada com sucesso.\n";
        }else{
            send_msg(socket_jogador,string(PECAS_PRETAS));
            m_jogadores.push_back(socket_jogador);
            cout << "[INFO] Conexão do jogador das peças " << PECAS_PRETAS << " realizada com sucesso.\n";
        }
        
   }

}


void Conexao::loopJogo(){

    conexaoJogadores();

    fd_set fd;
    FD_ZERO(&fd);
    FD_SET(m_socket_escuta, &fd);
    FD_SET(m_jogadores[0], &fd);
    FD_SET(m_jogadores[1], &fd);
    int fd_max = m_jogadores[1];


    while (true)
    {
        string mensagem;

        fd_set fd_temp = fd;

        int atividade = select(fd_max + 1, &fd_temp, NULL, NULL, NULL);

        if(atividade < 0){
            cout << "Erro no select" << endl;
            break;
        }

        for (int i = m_jogadores.size() - 1; i >= 0; i--)
        {
            int socket = m_jogadores[i];
            cout << "Verificando atividade no socket " << socket << endl; 

            if(FD_ISSET(socket, &fd_temp)){
                cout << "verificando mensagem recebida " << endl;

                if(!receive_msg(socket, mensagem)){
                    reconexao(fd);
                    continue;
                }

                if(mensagem.empty()){
                    reconexao(fd);
                    continue;
                }

                if(!enviaMsg(socket, mensagem)){
                    reconexao(fd);
                    continue;
                }
            }
            
        }

        cout << "Verificação de atividade realizada, reiniciando loop\n" << endl;
        
    }
    
}


bool Conexao::enviaMsg(int socket, string mensagem){
    for(auto valor : m_jogadores){
        if(socket != valor && send_msg(valor, mensagem)){
            return true;
        }
    }
    return false;
}


void Conexao::reconexao(fd_set& fd){

    FD_CLR(m_jogadores[BRANCAS], &fd);
    FD_CLR(m_jogadores[PRETAS], &fd);
    
    fecharConexoes();

    conexaoJogadores();

    FD_SET(m_jogadores[BRANCAS], &fd);
    FD_SET(m_jogadores[PRETAS], &fd);
}