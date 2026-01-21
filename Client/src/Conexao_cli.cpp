#include "Conexao_cli.h"

Conexao::Conexao(){

    memset(&m_socket_servidor, 0, sizeof(m_socket_servidor));
    iniciaConexao();
}

Conexao::~Conexao(){
    close(m_socket_servidor);
}


void Conexao::iniciaConexao(){

    m_socket_servidor = socket(AF_INET, SOCK_STREAM, 0);

    if(m_socket_servidor == 0){
        perror("[ERROR] Erro ao criar o socket de escuta.");
        exit(EXIT_FAILURE);
    }

    sockaddr_in endereco_cliente;

    endereco_cliente.sin_family = AF_INET;
    endereco_cliente.sin_port = htons(PORTA);

    inet_pton(AF_INET, IP, &endereco_cliente.sin_addr);

    if(connect(m_socket_servidor, (struct sockaddr*)&endereco_cliente, sizeof(endereco_cliente)) < 0){
        perror("[ERROR] falha ao tentar conectar com o servidor, tente alterar o endereço de ip para corrigir.");
        return;
    }

    cout << "[INFO] Conexão com o servidor estabelecida com sucesso.\n";
}



bool Conexao::send_msg( const string &message)
{
    uint16_t len = message.size();
    uint16_t len_net = htons(len);

    ssize_t sent = send(m_socket_servidor, &len_net, sizeof(len_net), MSG_NOSIGNAL);

    if(sent == -1){
        cout << "[ERROR] Erro no send do tamanho (errno: " << strerror(errno) << endl;
        return false;
    }

    if(sent != sizeof(len_net)){
        cout << "[ERROR] Erro: send do tamanho enviou" << sent <<" de " << sizeof(len_net) << "bytes\n";
        return false;
    }

    sent = send(m_socket_servidor, message.c_str(), len, MSG_NOSIGNAL);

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
    if (setsockopt(m_socket_servidor, IPPROTO_TCP, TCP_NODELAY, &optval, optlen) == -1) {
        cout << "[Warning] Não foi possível setar TCP_NODELAY \n";
    }

    return true;
}


bool Conexao::receive_msg(string &out_message)
{
    uint16_t len_net;
    if (!read_n_bytes(&len_net, sizeof(len_net)))
    {
        return false;
    }
    uint16_t len = ntohs(len_net);
    if (len == 0 || len > 1024)
        return false;

    char buffer[1025] = {0};

        if (!read_n_bytes(buffer, len))
    {
        return false;
    }

    out_message = string(buffer, len);

    return true;
}

bool Conexao::read_n_bytes( void *buffer, size_t n)
{
    size_t total = 0;
    ssize_t bytes;
    while (total < n)
    {
        bytes = recv(m_socket_servidor, (char *)buffer + total, n - total, MSG_DONTWAIT);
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

bool Conexao::send_jogada(Jogada j ){
    string mensagem;

    mensagem += j.getJogador();
    mensagem += ";" + to_string(j.getPosi_inicio()) + ";" + to_string(j.getPosj_inicio());
    mensagem += ";" + to_string(j.getPosi_destino()) + ";" + to_string(j.getPosj_destino());
    mensagem += ";" + to_string(j.getFinalPartida()) + ";" + to_string(j.getDama());

    if(send_msg(mensagem)) return true;

    return false;
}

bool Conexao::recv_jogada(shared_ptr <Jogada> j){

    string          mensagem;
    vector<string>  dados;
    string          aux;

    receive_msg(mensagem);

    for (size_t i = 0; i < mensagem.size(); i++)
    {
        if(mensagem[i] == ';'){
            dados.push_back(aux);
            aux = {};
        }else{
            aux += mensagem[i];
        }
    }
    dados.push_back(aux);

    if(dados.size() > 6){
        j->setJogador(dados[0][0]);
        j->setInicio(dados[1][0] - '0');
        j->setJnicio(dados[2][0] - '0');
        j->setIdestino(dados[3][0] - '0');
        j->setI(dados[3][0] - '0'); 
        j->setJdestino(dados[4][0] - '0');
        j->setJ(dados[4][0] - '0');
        j->setFinalPartida(stoi(dados[5]));
        j->setDama(dados[6][0] - '0');
    }else{
        perror("[INFO] Dados da jogada não está completo\n");
        return false;
    }
    
    j->setUltimaJogada();

    return true;
}
