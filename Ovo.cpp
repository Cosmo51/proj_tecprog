#include "Entidades.h"

using namespace std;

using namespace Entidades;

//projetil lancado pela galinha.
Ovo::Ovo(float x, float y, float direcao) : Projetil(x, y)
{
    impulsoHorizontal = 0.5f;
    velocidadeX = impulsoHorizontal * direcao;
    velocidadeY = 0.f;
    definirTamanho(20.f, 20.f);
    carregarTextura("assets/ovo.png");
}

Ovo::~Ovo()
{

}

//metodo flutuar permite o lancamento horizontal.
void Ovo::executar()
{
    if (ativo)
    {
        velocidadeY += gravidade;

        flutuar();

        moverFigura(velocidadeX, velocidadeY);
    }
}

/*metodo salvar adaptado do grupo de slides 7 da
Linguagem C++ - Arquivos e “Persistência de Objetos”.*/
void Ovo::salvar()
{
    //escreve novos dados no arquivo sem sobrescrever os ja presentes.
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

/*metodo carregar adaptado do grupo de slides 7 da
Linguagem C++ - Arquivos e “Persistência de Objetos”.*/
bool Ovo::carregar(ifstream& arquivo)
{
    float posX, posY;
    float velocidadeXSalva;

    if (arquivo >> posX >> posY >> velocidadeXSalva)
    {
        setPosicao(posX, posY);

        velocidadeX = velocidadeXSalva;

        return true;
    }

    return false;
}

