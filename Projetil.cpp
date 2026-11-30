#include "Entidades.h"
using namespace Entidades;

//assim que o projetil e instanciado, ele comeca ativo.
Projetil::Projetil(float x, float y) : Entidade(x, y)
{
    ativo = true;
    dano = 1;
}

Projetil::~Projetil()
{

}

bool Projetil::getAtivo() const
{
    return ativo;
}

/*se o projetil colidir com o jogador, plataforma,
ou sair dos limites da fase, e desativado.*/
void Projetil::desativar()
{
    ativo = false;
}

int Projetil::getDano() const
{
    return dano;
}

/*usado posteriormente para fazer com que o projetil
lancado pelo gato cause mais dano que o lancado pela galinha.*/
void Projetil::setDano(int quantidade)
{
    if (quantidade > 0)
        dano = quantidade;
}
