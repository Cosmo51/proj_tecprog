#include "Entidades.h"
using namespace Entidades;

Entidade::Entidade(float x, float y) :
Ente(), x(x), y(y), velocidadeX(0.f), velocidadeY(0.f), gravidade(0.01f)
{
    setPosicao(x, y);
}

Entidade::~Entidade()
{

}

void Entidade::salvarDataBuffer()
{

}





void Entidade::flutuar()
{
    velocidadeY = 0.f;
}
