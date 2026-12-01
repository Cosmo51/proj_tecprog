#include "Personagens.h"

using namespace Personagens;

/*inicializacao do numero de vidas dos personagens,
atributo herdado pelos inimigos, mas utilizado
apenas pelos jogadores.*/
Personagem::Personagem(float x, float y) : Entidade(x, y), num_vidas(3)
{

}

Personagem::~Personagem(){

}
