#include "Conexao.h"

Conexao::Conexao(){

    memset(&m_socket_escuta, 0, sizeof(m_socket_escuta));
    iniciaServ();
}



void Conexao::iniciaServ(){

    int ret;


    m_socket_escuta = socket(AF_INET, SOCK_STREAM, 0);

    if(m_socket_escuta == 0){
        perror("Erro ao criar o socket de escuta.");
        exit(EXIT_FAILURE);
    }

    sockaddr_in endereco_servidor;

    endereco_servidor.sin_family = AF_INET;
    endereco_servidor.sin_port = htons(PORTA);
    endereco_servidor.sin_addr.s_addr = INADDR_ANY;

    ret = bind(m_socket_escuta, (struct sockaddr*)&endereco_servidor, sizeof(endereco_servidor));

    if(ret < 0){
        perror("falha ao tentar realizar o bind.");
        exit(EXIT_FAILURE);
    }

    listen(m_socket_escuta, MAXCON);

}

bool Conexao::novaConexao(char peca){

    sockaddr_in endereco_cliente;
    socklen_t client_size =sizeof(endereco_cliente);
    
    int socket_client = accept(m_socket_escuta, (struct sockaddr*)&endereco_cliente, &client_size);

    if(socket_client < 0){
        perror("Falha ao tentar aceitar a conexão do cliente");
        return false;
    }

    cout << "Conexão do jogador das peças " << peca << " realizada com sucesso.";

    return true;
    // if(m_jogadores.size() + 1 < 3){

    // }else{
    //     perror("A quantidade de jogadores possiveis foi excedida para essa partida.");
    //     return false;
    // }

}


bool Conexao::send_msg(char jogador, string mensagem){
    
    int socket = m_jogadores[jogador];

    int ret = send(socket,mensagem.c_str(), mensagem.length(),0);

    if(ret < 0){
        cout << "Falha ao enviar mensagem para o socket " << socket << endl;
        fecharConexao(jogador);
        return false;
    }
    
    return true;
}

bool Conexao::receive_msg(char jogador, string& mensagem){
    recv(m_jogadores[jogador], &mensagem, sizeof(mensagem), 0);

    if(mensagem.empty()){
        cout << "falha ao receber a mensagem do jogador " << jogador << " do socket " << m_jogadores[jogador] << endl;
        fecharConexao(jogador);
        return false;
    }
    return true;
}



void Conexao::fecharConexao(char jogador){

    if(m_jogadores.count(jogador)){
        close(m_jogadores[jogador]);
        m_jogadores.erase(jogador);
    }else{
        perror("O jogador com esse caracter não está disponivel.");
    }
}

bool Conexao::conexaoJogadores(){

    vector<struct pollfd> fds;

    struct pollfd pfd;
    pfd.fd = m_socket_escuta;
    pfd.events = POLLIN;

    fds.push_back(pfd);

    while(m_jogadores.size() < 1){


        int poll_count = poll(fds.data(), fds.size(), -1);

        if(poll_count < 0){
            perror("erro ao tentar realizar o evento de polling.");
            return false;
        }

        if(fds[0].revents & POLLIN){

            struct sockaddr_in endereco_cliente;
            socklen_t cliente_len = sizeof(endereco_cliente);
            int socket_cliente
        }


    } 
}