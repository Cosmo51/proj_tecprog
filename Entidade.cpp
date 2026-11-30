#include "Entidades.h"
using namespace Entidades;

/*os valores de x e y de Entidade, sao passados
por parametro nas construtoras das respectivas
classes derivadas atraves do operador de pertencimento,
para que os ojetos sejam colocados nas posicoes corretas*/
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

/*permite que obstaculos e o queijo permanecam
no lugar correto, mesmo sob efeito da gravidade.*/
void Entidade::flutuar()
{
    velocidadeY = 0.f;
}
