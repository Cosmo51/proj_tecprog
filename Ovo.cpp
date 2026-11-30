#include "Entidades.h"

using namespace std;

using namespace Entidades;

Ovo::Ovo(float x, float y, float direcao) : Projetil(x, y)
{
    velocidadeX = 0.5f * direcao;
    velocidadeY = 0.f;
    gravidade = 0.01f;
    definirTamanho(20.f, 20.f);
    carregarTextura("assets/ovo.png");
}

Ovo::~Ovo()
{
}

void Ovo::executar()
{
    if (ativo)
    {
        velocidadeY += gravidade;

        flutuar();

        moverFigura(velocidadeX, velocidadeY);
    }
}

void Ovo::salvar()
{
    ofstream arquivo("projeteis.txt", ios::app);

    if (arquivo.is_open())
    {
        arquivo << "Ovo" << " "
                << getPosicao().x << " "
                << getPosicao().y << " "
                << velocidadeX << " "
                << endl;

        arquivo.close();
    }
}

bool Ovo::carregar(ifstream& arquivo)
{
    float posX, posY;
    float velX;

    if (arquivo >> posX >> posY >> velX)
    {
        setPosicao(posX, posY);

        velocidadeX = velX;

        return true;
    }

    return false;
}

void Ovo::flutuar()
{
    velocidadeY = 0;
}


