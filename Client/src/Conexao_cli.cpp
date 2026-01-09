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



bool Conexao::send_msg( string mensagem){

    int ret = send(m_socket_servidor,mensagem.c_str(), mensagem.length(),0);

    if(ret < 0){
        cout << "[ERROR] Falha ao enviar mensagem para o Servidor" << endl;
        close(m_socket_servidor);
        return false;
    }
    
    return true;
}

bool Conexao::receive_msg( string& mensagem){


    char buffer[256] = {};

    int bytes = recv(m_socket_servidor, buffer, sizeof(buffer) - 1, 0);

    if(bytes <= 0){
        cout << "[ERROR] falha ao receber a mensagem do Servidor..." << endl;
        close(m_socket_servidor);
        return false;
    }

    mensagem = string(buffer);

    return true;
}

bool Conexao::send_jogada(Jogada j ){
    string mensagem;

    mensagem += j.getJogador();
    mensagem += ";" + to_string(j.getPosi_inicio()) + ";" + to_string(j.getPosj_inicio());
    mensagem += ";" + to_string(j.getPosi_destino()) + ";" + to_string(j.getPosj_destino());
    mensagem += ";" + to_string(j.getCaptura()) + ";" + to_string(j.getFinalPartida());

    if(send_msg(mensagem)) return true;

    return false;
}

bool Conexao::recv_jogada(Jogada& j){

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
        j.setJogador(dados[0][0]);
        j.setInicio(dados[1][0] - '0');
        j.setJnicio(dados[2][0] - '0');
        j.setIdestino(dados[3][0] - '0');
        j.setI(dados[3][0] - '0'); 
        j.setJdestino(dados[4][0] - '0');
        j.setJ(dados[4][0] - '0');
        // j.setCaptura(dados[5][0] - '0'); PULA NAO TEM NECESSIDADE (SEMENTE PARA O SERVER)
        j.setFinalPartida(stoi(dados[6]));
    }else{
        perror("[INFO] Dados da jogada não está completo\n");
        return false;
    }
    

    return true;
}
