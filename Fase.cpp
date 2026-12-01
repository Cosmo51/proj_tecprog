#include "Fases.h"
#include <fstream>
#include <stdlib.h>

using namespace std;
using namespace Fases;

Fase::Fase() : pJogador(NULL), pJogador2(NULL)
{

}

Fase::~Fase(){

}

void Fase::executar(){

}

void Fase::criarCenario()
{
    definirFigura(0.f, 0.f, 1000.f, 750.f, sf::Color::White);

    carregarTextura(caminhoCenario);
}

void Fase::setJogador(Jogador* pJ)
{
    pJogador = pJ;
    GC.setJogador(pJ);
}

//limpa os arquivos antes de salvar as entidades, evitando duplicacoes.
void Fase::salvar()
{
    ofstream arquivoInimigos("inimigos.txt"); //ios::trunc implicito.
    ofstream arquivoObstaculos("obstaculos.txt"); //ios::trunc implicito.
    ofstream arquivoProjeteis("projeteis.txt"); //ios::trunc implicito.

    if (arquivoInimigos.is_open() &&
        arquivoObstaculos.is_open() &&
        arquivoProjeteis.is_open())
    {
        arquivoInimigos.close();
        arquivoObstaculos.close();
        arquivoProjeteis.close();

        lista_ents.salvar();
    }
}

/*instancia o obstaculo de acordo com o tipo salvo,
registra na lista de entidades e no gerenciador de colisoes.*/
bool Fase::carregarObstaculos()
{
    ifstream arquivo("obstaculos.txt");

    if(arquivo.is_open())
    {
        string tipo;

        while(arquivo >> tipo)
        {
            Obstaculo* obstaculo = NULL;

            if(tipo == "Plataforma")
                obstaculo = new Plataforma(1);
            else if(tipo == "Lama")
                obstaculo = new Lama();
            else if(tipo == "Ratoeira")
                obstaculo = new Ratoeira();

            if(obstaculo != NULL && obstaculo->carregar(arquivo))
            {
                lista_ents.incluir(obstaculo);
                GC.incluirObstaculo(obstaculo);
            }
            else
            {
                delete obstaculo;
                obstaculo = NULL;
                return false;
            }
        }

        return true;
    }

    return false;
}

/*instancia o projetil de acordo com o tipo salvo,
registra na lista de entidades e no gerenciador de colisoes.*/
bool Fase::carregarProjeteis()
{
    ifstream arquivo("projeteis.txt");

    if(arquivo.is_open())
    {
        string tipo;

        while(arquivo >> tipo)
        {
            Projetil* projetil = NULL;

            if(tipo == "Ovo")
                projetil = new Ovo();
            else if(tipo == "Novelo")
                projetil = new Novelo();

            if(projetil != NULL && projetil->carregar(arquivo))
            {
                lista_ents.incluir(projetil);
                GC.incluirProjetil(projetil);
            }
            else
            {
                delete projetil;
                projetil = NULL;
                return false;
            }
        }

        return true;
    }

    return false;
}

void Fase::setJogador2(Jogador* pJ)
{
    pJogador2 = pJ;
    GC.setJogador2(pJ);
}

//seleciona o jogador vivo com menor distancia horizontal do inimigo.
Jogador* Fase::escolherAlvo(Inimigo* inimigo)
{
    Jogador* alvo = NULL;
    float menorDistancia = 0.f;
    Jogador* jogadores[2] = {pJogador, pJogador2};

    for(int i = 0; i < 2; i++)
    {
        if(jogadores[i] != NULL && jogadores[i]->getVidas() > 0)
        {
            float distancia = jogadores[i]->getPosicao().x - inimigo->getPosicao().x;

            if(distancia < 0.f)
            {
                distancia = -distancia;
            }

            if(alvo == NULL || distancia < menorDistancia)
            {
                alvo = jogadores[i];
                menorDistancia = distancia;
            }
        }
    }

    return alvo;
}

bool Fase::chegouAoQueijo(Queijo* queijo)
{
    return GC.verificarColisaoQueijo(queijo);
}
