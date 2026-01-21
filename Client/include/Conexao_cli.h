#pragma once
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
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

#define IP "192.168.220.82"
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

    bool send_msg( const string& mensagem);
    bool receive_msg( string& mensagem);
    bool read_n_bytes( void *buffer, size_t n);
    
    bool send_jogada(Jogada j);
    bool recv_jogada(shared_ptr <Jogada> j);
};


