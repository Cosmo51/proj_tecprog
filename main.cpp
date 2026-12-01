#include "Jogo.h"
#include <stdlib.h>
#include <time.h>

//inicializa a semente utilizada na geracao aleatoria das fases.
int main()
{
    srand(static_cast<unsigned int>(time(NULL)));

    Jogo jogo;

    return 0;
}
