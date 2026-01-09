#pragma once
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <poll.h>
#include <vector>
#include <unistd.h>
#include <string.h>
#include <sstream>
#include <string>
#include <map>

#define    PECAS_BRANCAS       "W"
#define    PECAS_PRETAS        "B"

#define PORTA 8080
#define MAXCON 2

using namespace std;

class Conexao
{
private:
    int m_socket_escuta;
    map<string,int> m_jogadores;

    int novaConexao();

    void fecharConexao(string jogador);
    void fecharConexoes();

    

    bool addConexao(const int socket_joagador);


    void iniciaServ();

    template <typename T>
    string s(T texto);

public:
    Conexao(/* args */);
    ~Conexao();

    bool send_msg(string jogador, string mensagem);
    bool receive_msg(string jogador, string& mensagem);

    int obterRetorno(string mensagem);


    bool conexaoJogadores();

};


