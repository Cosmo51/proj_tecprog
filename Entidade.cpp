#include "Entidades.h"
using namespace Entidades;

/*os valores de x e y de Entidade sao passados
por parametro pelas construtoras das classes derivadas,
atraves da lista de inicializacao, para que os
objetos sejam colocados nas posicoes corretas.*/
Entidade::Entidade(float x, float y) :
Ente(), x(x), y(y), velocidadeX(0.f), velocidadeY(0.f), gravidade(0.01f)
{
    setPosicao(x, y);
}

Entidade::~Entidade()
{

}

//metodo nao implementado, salvar e carregar foram suficientes.
void Entidade::salvarDataBuffer()
{

}

/*permite que obstaculos, queijo e o ovo permanecam
no lugar correto, mesmo sob efeito da gravidade.*/
void Entidade::flutuar()
{
    velocidadeY = 0.f;
}
