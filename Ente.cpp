#include "Ente.h"
#include "Gerenciadores.h"

#include <stdlib.h>
using namespace Gerenciadores;

//inicializacao dos atributos estaticos.
Gerenciador_Grafico* Ente::pGG = NULL;
int Ente::contador = 0;

Ente::Ente() : id(contador++), body(sf::Vector2f(100.f, 100.f))
{

}

Ente::~Ente()
{

}

void Ente::setGG(Gerenciador_Grafico* pG) { pGG = pG; }

//desenha os body.
void Ente::desenhar()
{
    if (pGG != NULL)
        pGG->desenharEnte(this);
}

const sf::RectangleShape& Ente::getBody() const { return body; }
int Ente::getId() const { return id; }

void Ente::setPosicao(float x, float y)
{
    if (pGG != NULL)
        pGG->posicionarFigura(body, x, y);
}

sf::Vector2f Ente::getPosicao() const
{
    if (pGG != NULL)
        return pGG->obterPosicao(body);

    return sf::Vector2f(0.f, 0.f);
}

sf::Vector2f Ente::getTamanho() const
{
    if (pGG != NULL)
        return pGG->obterTamanho(body);

    return sf::Vector2f(0.f, 0.f);
}

//amplamente usado no codigo para detectar colisoes.
sf::FloatRect Ente::getLimites() const
{
    if (pGG != NULL)
        return pGG->obterLimites(body);

    return sf::FloatRect();
}

//usado para controlar a movimentacao e efeito da gravidade efetivamente.
void Ente::moverFigura(float x, float y)
{
    if (pGG != NULL)
        pGG->moverFigura(body, x, y);
}

//configurar o body.
void Ente::definirFigura(float x, float y, float largura, float altura, sf::Color cor)
{
    if (pGG != NULL)
        pGG->configurarFigura(body, x, y, largura, altura, cor);
}

void Ente::definirTamanho(float largura, float altura)
{
    if (pGG != NULL)
        pGG->dimensionarFigura(body, largura, altura);
}

/*mais usado para ratoeira, pois mesmo com textura,
ela muda de cor para representar que foi desativada.*/
void Ente::definirCor(sf::Color cor)
{
    if (pGG != NULL)
        pGG->colorirFigura(body, cor);
}

bool Ente::teclaPressionada(sf::Keyboard::Key tecla) const
{
    if (pGG != NULL)
        return pGG->teclaPressionada(tecla);

    return false;
}

//utilizado para carregar as texturas da pasta assets.
bool Ente::carregarTextura(const std::string& caminho)
{
    if (pGG != NULL)
        return pGG->carregarTextura(body, textura, caminho);
    return false;
}
