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


#define PORTA 8080
#define MAXCON 2

using namespace std;

class Conexao
{
private:
    int m_socket_escuta;
    map<string,int> m_jogadores;

    static constexpr string_view    PECAS_BRANCAS       = "W";
    static constexpr string_view    PECAS_PRETAS        = "B";

    int novaConexao();

    void fecharConexao(char jogador);
    void fecharConexoes();

    

    bool addConexao(const int socket_joagador);

    void iniciaServ();

public:
    Conexao(/* args */);
    ~Conexao();

    bool send_msg(char jogador, string mensagem);
    bool receive_msg(char jogador, string& mensagem);

    bool conexaoJogadores();

};


