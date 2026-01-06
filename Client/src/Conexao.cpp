#include "Conexao.h"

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

bool Conexao::send_msg(string mensagem){
    

    int ret = send(m_socket_servidor ,mensagem.c_str(), mensagem.length(),0);

    if(ret < 0){
        cout << "[ERROR] Falha ao enviar mensagem para o servidor " << endl;
        close(m_socket_servidor);
        return false;
    }
    
    return true;
}

bool Conexao::receive_msg( string& mensagem){
    recv(m_socket_servidor, &mensagem, sizeof(mensagem), 0);

    if(mensagem.empty()){
        cout << "[ERROR] falha ao receber a mensagem do servidor." << endl;
        close(m_socket_servidor);
        return false;
    }
    return true;
}

