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


bool Conexao::send_msg(int sockfd, const string &message)
{
    uint16_t len = message.size();
    uint16_t len_net = htons(len);

    ssize_t sent = send(sockfd, &len_net, sizeof(len_net), MSG_NOSIGNAL);

    if(sent == -1){
        cout << "[ERROR] Erro no send do tamanho (errno: " << strerror(errno) << endl;
        return false;
    }

    if(sent != sizeof(len_net)){
        cout << "[ERROR] Erro: send do tamanho enviou" << sent <<" de " << sizeof(len_net) << "bytes\n";
        return false;
    }

    sent = send(sockfd, message.c_str(), len, MSG_NOSIGNAL);

    cout << "[INFO] Mensagem enviada do socket: " << sockfd << " - " << message << endl;

    if(sent == -1){
        cout << "[ERROR] Erro no send da mensagem (errno:" << strerror(errno) << endl;
        return false;
    }

    if (sent != (ssize_t)len)
    {
        cout << "[ERROR] Erro: send da mensagem enviou " << sent << " de " << len << "bytes\n";
        return false;
    }

    int optval = 1;
    socklen_t optlen = sizeof(optval);
    if (setsockopt(sockfd, IPPROTO_TCP, TCP_NODELAY, &optval, optlen) == -1) {
        cout << "[Warning] Não foi possível setar TCP_NODELAY \n";
    }

    return true;
}


bool Conexao::receive_msg(int sockfd, string &out_message)
{
    uint16_t len_net;
    if (!read_n_bytes(sockfd, &len_net, sizeof(len_net)))
    {
        return false;
    }
    uint16_t len = ntohs(len_net);
    if (len == 0 || len > 1024)
        return false;

    char buffer[1025] = {0};

        if (!read_n_bytes(sockfd, buffer, len))
    {
        return false;
    }

    out_message = string(buffer, len);

    cout << "[INFO] Mensagem recebida do socket: " << sockfd << " - " << out_message << endl;

    return true;
}

bool Conexao::read_n_bytes(int sockfd, void *buffer, size_t n)
{
    size_t total = 0;
    ssize_t bytes;
    while (total < n)
    {
        bytes = recv(sockfd, (char *)buffer + total, n - total, MSG_DONTWAIT);
        if (bytes == 0)
        {
            return false;
        }
        else if(bytes < 0)
        {
            if(errno == EAGAIN || errno == EWOULDBLOCK)
            {
                continue;
            }
            else if(errno == EINTR)
            {
                return false;
            }
        }
        total += bytes;
    }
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
                string mensagem;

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