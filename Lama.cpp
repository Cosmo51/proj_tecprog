#include "Obstaculos.h"
#include <stdlib.h>

using namespace std;
using namespace Obstaculos;

Lama::Lama(float x, float y) : Obstaculo(x, y)
{
    definirTamanho(70.f, 8.f);
    carregarTextura("assets/lama.png");
}

Lama::~Lama(){

}

void Lama::executar()
{
    velocidadeY += gravidade;
    flutuar();

    if (pJogadorColisao != NULL)
        pJogadorColisao->diminuirVelocidade();
    pJogadorColisao = NULL;
}

/*metodo salvar adaptado do grupo de slides 7 da
Linguagem C++ - Arquivos e “Persistência de Objetos”.*/
void Lama::salvar()
{
    ofstream arquivo("obstaculos.txt", ios::app);

    if (arquivo.is_open())
    {
        arquivo << "Lama" << " "
                << getPosicao().x << " "
                << getPosicao().y << endl;

        arquivo.close();
    }
}

/*metodo carregar adaptado do grupo de slides 7 da
Linguagem C++ - Arquivos e “Persistência de Objetos”.*/
bool Lama::carregar(ifstream& arquivo)
{
    float posX, posY;

    if (arquivo >> posX >> posY)
    {
        setPosicao(posX, posY);

        return true;
    }

    return false;
}

//reduz a movimentacao do jogador enquanto houver contato com a lama.
void Lama::obstaculizar(Jogador* p)
{
    pJogadorColisao = p;
}

