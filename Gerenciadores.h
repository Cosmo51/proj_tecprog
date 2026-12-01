#pragma once
#include<SFML/Graphics.hpp>
#include<vector>
#include<list>
#include <set>
#include <queue>
#include "Obstaculos.h"
#include "Entidades.h"
#include "Personagens.h"
#include "Listas.h"

using namespace Obstaculos;
using namespace Entidades;
using namespace Personagens;
using namespace Listas;

namespace Gerenciadores
{

class Gerenciador_Grafico
{
private:
    sf::RenderWindow janela;
    std::queue<char32_t> caracteresDigitados;

public:
    Gerenciador_Grafico();
    ~Gerenciador_Grafico();
    void desenharEnte(Ente* pE);
    bool carregarTextura(sf::RectangleShape& figura, sf::Texture& textura, const std::string& caminho);
    bool estaAberta() const;
    void tratarEventos();
    void limpar();
    void mostrar();
    bool teclaPressionada(sf::Keyboard::Key tecla) const;
    void configurarFigura(sf::RectangleShape& figura, float x, float y, float largura, float altura, sf::Color cor);
    void posicionarFigura(sf::RectangleShape& figura, float x, float y);
    void dimensionarFigura(sf::RectangleShape& figura, float largura, float altura);
    void colorirFigura(sf::RectangleShape& figura, sf::Color cor);
    void moverFigura(sf::RectangleShape& figura, float x, float y);
    sf::Vector2f obterPosicao(const sf::RectangleShape& figura) const;
    sf::Vector2f obterTamanho(const sf::RectangleShape& figura) const;
    sf::FloatRect obterLimites(const sf::RectangleShape& figura) const;
    bool carregarFonte(sf::Font& fonte, const std::string& caminho);
    void desenharTexto(const sf::Text& texto);
    void desenharTexto(const sf::Font& fonte, const std::string& conteudo, unsigned int tamanho, sf::Color cor, float x, float y);
    void fechar();
    bool obterCaractereDigitado(char32_t& caractere);
    void definirRetanguloTextura(sf::RectangleShape& figura, int largura, int altura);
};

class Gerenciador_Colisoes
{
private:
    std::vector<Inimigo*> LIs;
    std::list<Obstaculo*> LOs;
    std::set<Projetil*> LPs;
    Jogador* pJog1;
    Jogador* pJog2;

    void tratarColisoesJogsObstacs();
    void tratarColisoesJogsInimgs();
    void tratarColisoesJogsProjeteis();
    void tratarColisoesProjeteisObstacs();
    void tratarColisoesInimgsObstacs();
    void tratarColisoesInimgsInimgs();
    void tratarColisoesJogsJogs();
    const bool verificarColisao(Entidade* pe1, Entidade* pe2) const;

public:
    Gerenciador_Colisoes();
    ~Gerenciador_Colisoes();
    void setJogador(Jogador* pJ);
    void setJogador2(Jogador* pJ);
    void removerInimigosInativos(ListaEntidades& lista);
    void removerProjeteisInativos(ListaEntidades& lista);
    void incluirInimigo(Inimigo* pi);
    void incluirObstaculo(Obstaculo* po);
    void incluirProjetil(Projetil* pj);
    void executar();
    void limpar();
    bool verificarColisaoQueijo(Queijo* queijo);
};

}
