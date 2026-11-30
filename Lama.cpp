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

void Lama::obstaculizar(Jogador* p)
{
    pJogadorColisao = p;
}

