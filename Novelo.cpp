#include "Entidades.h"

using namespace std;

using namespace Entidades;

//projetil lancado pelo gato.
Novelo::Novelo(float x, float y, float direcao) : Projetil(x, y)
{
    dano = 2;

    /*direcao lancada varia dependendo
    de que lado o jogador se encontra.*/
    velocidadeX = 0.7f * direcao;

    /*lancamento para cima antes do
    efeito da gravidade ser aplicado*/
    impulsoInicial = -1.5f;

    velocidadeY = impulsoInicial;
    definirTamanho(15.f, 15.f);
    carregarTextura("assets/novelo.png");
}

Novelo::~Novelo()
{

}

/*perceba que aqui a trajetoria ja e parabolica e
nao mais horizontal devido a ausencia do metodo flutuar.*/
void Novelo::executar()
{
    if (ativo)
    {
        velocidadeY += gravidade;

        moverFigura(velocidadeX, velocidadeY);
    }
}

/*metodo salvar baseado no grupo de slides 7 da
Linguagem C++ - Arquivos e “Persistência de Objetos”.*/
void Novelo::salvar()
{
    //escreve novos dados no arquivo sem sobrescrever os ja presentes.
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

/*metodo carregar baseado no grupo de slides 7 da
Linguagem C++ - Arquivos e “Persistência de Objetos”.*/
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


