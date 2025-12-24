#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <poll.h>
#include <vector>
#include <unistd.h>
#include <string.h>
#include <map>
#include "Tabuleiro.h"

#define PORTA 8080
#define MAXCON 2

using namespace std;

class Conexao
{
private:
    int m_socket_escuta;
    map<char,int> m_jogadores;

    bool novaConexao(char peca);
    void fecharConexao(char jogador);

    bool send_msg(char jogador, string mensagem);
    bool receive_msg(char jogador, string& mensagem);


    void iniciaServ();

public:
    Conexao(/* args */);
    ~Conexao();



    bool conexaoJogadores();

};


