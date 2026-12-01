#include "Obstaculos.h"
#include <iostream>
#include <stdlib.h>

using namespace std;
using namespace Obstaculos;

Ratoeira::Ratoeira(float x, float y) : Obstaculo(x, y)
{
    danoso = true;
    danosidade = 1;

    definirTamanho(30.f, 10.f);
    carregarTextura("assets/ratoeira.png");
}


Ratoeira::~Ratoeira(){

}

void Ratoeira::salvarDataBuffer(){

}

void Ratoeira::executar()
{
    velocidadeY += gravidade;
    flutuar();

    //define a danosidade de acordo com o estado da ratoeira.
    if (danoso)
    {
        danosidade = 1;
    }
    else
    {
        danosidade = 0;
    }

    if (pJogadorColisao != NULL && danosidade > 0)
    {
        pJogadorColisao->perderVida();
        cout << "Vidas restantes: " << pJogadorColisao->getVidas() << endl;
        danoso = false;
        danosidade = 0;
        definirCor(sf::Color(100, 100, 100));
    }
    pJogadorColisao = NULL;
}

//a ratoeira causa dano apenas enquanto estiver armada.
void Ratoeira::obstaculizar(Jogador* p)
{
    pJogadorColisao = p;
}

/*metodo salvar adaptado do grupo de slides 7 da
Linguagem C++ - Arquivos e “Persistência de Objetos”.*/
void Ratoeira::salvar()
{
    ofstream arquivo("obstaculos.txt", ios::app);

    if (arquivo.is_open())
    {
        arquivo << "Ratoeira" << " "
                << getPosicao().x << " "
                << getPosicao().y << " "
                << danoso << endl;

        arquivo.close();
    }
}

/*metodo carregar adaptado do grupo de slides 7 da
Linguagem C++ - Arquivos e “Persistência de Objetos”.*/
bool Ratoeira::carregar(ifstream& arquivo)
{
    float posX, posY;
    bool danosoSalvo;

    if (arquivo >> posX >> posY >> danosoSalvo)
    {
        setPosicao(posX, posY);
        danoso = danosoSalvo;

        if (danoso)
        {
            danosidade = 1;
        }
        else
        {
            danosidade = 0;
        }

        if (!danoso)
            definirCor(sf::Color(100, 100, 100));

        return true;
    }

    return false;
}

