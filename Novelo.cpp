#include "Entidades.h"

using namespace std;

using namespace Entidades;

Novelo::Novelo(float x, float y, float direcao) : Projetil(x, y)
{
    dano = 2;
    velocidadeX = 0.7f * direcao;
    impulsoInicial = -1.5f;
    velocidadeY = impulsoInicial;
    definirTamanho(15.f, 15.f);
    carregarTextura("assets/novelo.png");
}

Novelo::~Novelo()
{
}

void Novelo::executar()
{
    if (ativo)
    {
        velocidadeY += gravidade;

        moverFigura(velocidadeX, velocidadeY);
    }
}

void Novelo::salvar()
{
    ofstream arquivo("projeteis.txt", ios::app);

    if (arquivo.is_open())
    {
        arquivo << "Novelo" << " "
                << getPosicao().x << " "
                << getPosicao().y << " "
                << velocidadeX << " "
                << velocidadeY << endl;

        arquivo.close();
    }
}

bool Novelo::carregar(ifstream& arquivo)
{
    float posX, posY;
    float velocidadeXSalva, velocidadeYSalva;

    if (arquivo >> posX >> posY >> velocidadeXSalva >> velocidadeYSalva)
    {
        setPosicao(posX, posY);

        velocidadeX = velocidadeXSalva;
        velocidadeY = velocidadeYSalva;

        return true;
    }

    return false;
}


