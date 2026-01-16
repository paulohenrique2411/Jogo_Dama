#pragma once
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <poll.h>
#include <vector>
#include <unistd.h>
#include <string.h>
#include <map>
#include "Jogada.h"
#include <memory>

#define   PECAS_BRANCAS 'W'
#define   PECAS_PRETAS  'B'

#define IP "192.168.220.76"
#define PORTA 8080
#define MAXCON 2

using namespace std;

class Conexao
{
private:
    int m_socket_servidor;

public:
    Conexao(/* args */);
    ~Conexao();
    
    void iniciaConexao();

    bool send_msg( string mensagem);
    bool receive_msg( string& mensagem);
    
    bool send_jogada(Jogada j);
    bool recv_jogada(shared_ptr <Jogada> j);
};


