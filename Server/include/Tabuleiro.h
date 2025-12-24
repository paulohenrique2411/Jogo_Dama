#include <string>
#include <vector>

#define PECAS_BRANCAS 'W'
#define PECAS_PRETAS  'B'

using namespace std;

struct Jogador
{
    int     m_qntd_pecas;
    int     vitorias;
    int     derrotas;
    char    m_pecas;
};



class Tabuleiro
{
    private:
        vector<string> m_tabuleiro;    


    void criaTabuleiro();

    public:
    Tabuleiro(/* args */);
    ~Tabuleiro();
};
