#include "Personagens.h"

using namespace Personagens;

/*inicializacao das vidas do jogador 1 e 2,
sendo que o segundo so ocorre no modo de dois jogadores*/
Personagem::Personagem(float x, float y) : Entidade(x, y), num_vidas(3)
{

}

Personagem::~Personagem(){

}

//metodo nao implementado, salvar e carregar foram suficientes.
void Personagem::salvarDataBuffer(){

}
