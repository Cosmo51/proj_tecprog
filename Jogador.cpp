#include "Personagens.h"
#include <iostream>
#include <fstream>

using namespace std;

using namespace Personagens;

Jogador::Jogador(float x, float y, int numero) : Personagem(x, y), numeroJogador(numero)
{

    inicializa();

    definirTamanho(35.f, 45.f);
    carregarTextura("assets/rato.png");
    if (numeroJogador == 2)
        definirCor(sf::Color(180, 130, 85));
    posicaoAnterior = getPosicao();
}

Jogador::~Jogador(){

}



void Jogador::colidir(Inimigo* pIn)
{
    if (pIn != NULL && pIn->getAtivo())
    {
        sf::FloatRect jog = getLimites();
        sf::FloatRect inim = pIn->getLimites();

        sf::Vector2f anteriorJ = getPosicaoAnterior();
        sf::Vector2f anteriorI = pIn->getPosicaoAnterior();

        float posXJogador = jog.position.x;
        float topoJ = jog.position.y;

        float esqI = inim.position.x;
        float dirI = esqI + inim.size.x;
        float topoI = inim.position.y;
        float baseI = topoI + inim.size.y;

        // Jogador cai sobre o inimigo
        if (anteriorJ.y + jog.size.y <= anteriorI.y &&
            getVelY() >= 0.f)
        {
            setPosicao(posXJogador, topoI - jog.size.y);
            impulsionar();

            pIn->desativar();
            adicionarPontos(100);

            cout << "Inimigo eliminado!" << endl;
            cout<<"Pontuacao: "<< getPontos() << endl;
        }

        // Jogador bate por baixo
        else if (anteriorJ.y >= anteriorI.y + inim.size.y && getVelY() < 0.f)
        {
            setPosicao(posXJogador, baseI);
            pararSubida();

            pIn->danificar(this);
        }

        // Colisao lateral
        else
        {
            float centroJ = posXJogador + jog.size.x / 2.f;
            float centroI = esqI + inim.size.x / 2.f;

            if (centroJ < centroI)
            {
                setPosicao(esqI - jog.size.x, topoJ);
            }
            else
            {
                setPosicao(dirI, topoJ);
            }

            pIn->danificar(this);
        }
    }
}

void Jogador::executar()
{
    mover();
    saiuDoChao();
}

void Jogador::salvar()
{
    const char* caminho = "jogador.txt";
    if (numeroJogador == 2)
        caminho = "jogador2.txt";
    ofstream arquivo(caminho);

    if (arquivo.is_open())
    {
        arquivo << getPosicao().x << " "
                << getPosicao().y << endl;

        arquivo << num_vidas << endl;
        arquivo << pontos << endl;

        arquivo << velocidadeX << " " << velocidadeY << endl;
        arquivo << noChao << endl;

        arquivo.close();
    }
    else
    {
        cout << "Erro ao salvar jogador!" << endl;
    }
}

void Jogador::inicializa()
{
    velocidadeX = 0.5f;
    velocidadeY = 0.f;
    noChao = false;
    impulsoX = 0.f;
    invulneravel = false;
    pontos = 0;
}

void Jogador::saiuDoChao(){

    noChao = false;

}

//define as teclas de acordo com o numero do jogador e aplica a gravidade.
void Jogador::mover()
{
    sf::Keyboard::Key esquerda = sf::Keyboard::Key::A;
    sf::Keyboard::Key direita = sf::Keyboard::Key::D;
    sf::Keyboard::Key salto = sf::Keyboard::Key::W;

    if (numeroJogador == 2)
    {
        esquerda = sf::Keyboard::Key::Left;
        direita = sf::Keyboard::Key::Right;
        salto = sf::Keyboard::Key::Up;
    }

    posicaoAnterior = getPosicao();

    if (invulneravel &&
        relogioDano.getElapsedTime().asSeconds() >= 0.5f)
    {
        invulneravel = false;
    }

    if (teclaPressionada(salto))
    {
        pular();
    }

    velocidadeY += gravidade;
    moverFigura(0.f, velocidadeY);

    // Durante os primeiros 0.2 segundos, aplica o knockback
    if (invulneravel &&
        relogioDano.getElapsedTime().asSeconds() < 0.2f)
    {
        moverFigura(impulsoX, 0.f);
    }
    else
    {
        if (teclaPressionada(esquerda))
        {
            moverFigura(-velocidadeX, 0.f);
        }

        if (teclaPressionada(direita))
        {
            moverFigura(velocidadeX, 0.f);
        }
    }

    // Limite esquerdo
    if (getPosicao().x < 0.f)
    {
        setPosicao(0.f, getPosicao().y);
    }

    // Limite direito
    if (getPosicao().x + getTamanho().x > 1000.f)
    {
        setPosicao(1000.f - getTamanho().x, getPosicao().y);
    }
}

void Jogador::pararQueda()
{
    velocidadeY = 0.f;
    noChao = true;
}

float Jogador::getVelY() const
{
    return velocidadeY;
}

void Jogador::pular()
{
    if(noChao)
    {
        if(velocidadeX == 0.25f)
            velocidadeY = -0.6f;
        else
            velocidadeY = -1.8f;

        noChao = false;
    }
}

sf::Vector2f Jogador::getPosicaoAnterior() const
{
    return posicaoAnterior;
}

void Jogador::pararSubida()
{
    velocidadeY = 0.f;
    noChao = false;
}

void Jogador::diminuirVelocidade()
{
    velocidadeX = 0.25f;
}

void Jogador::restaurarVelocidade()
{
    velocidadeX = 0.5f;
}

void Jogador::perderVida()
{
    operator--();
}

int Jogador::getVidas() const
{
    return num_vidas;
}

/*aplica o dano e o knockback, mantendo o jogador
invulneravel por um curto periodo de tempo.*/
void Jogador::receberDanoContato(float direcao, int dano)
{
    if (!invulneravel)
    {
        for (int i = 0; i < dano; i++)
            perderVida();

        cout << "Vidas restantes: " << getVidas() << endl;

        impulsoX = 1.5f * direcao;
        velocidadeY = -0.9f;
        noChao = false;

        invulneravel = true;
        relogioDano.restart();
    }
}

void Jogador::impulsionar()
{
    velocidadeY = -1.0f;
    noChao = false;
}

void Jogador::adicionarPontos(int quantidade)
{
    operator+=(quantidade);
}

int Jogador::getPontos() const{
    return pontos;
}

//reinicia a posicao e a movimentacao sem alterar vidas e pontos.
void Jogador::prepararNovaFase()
{
    if (numeroJogador == 1)
        setPosicao(20.f, 695.f);
    else
        setPosicao(60.f, 695.f);
    posicaoAnterior = getPosicao();

    velocidadeX = 0.5f;
    velocidadeY = 0.f;
    impulsoX = 0.f;

    noChao = false;
    invulneravel = false;
}

void Jogador::pausar(bool pausa)
{
    if (pausa)
        relogioDano.stop();
    else
        relogioDano.start();
}

void Jogador::reiniciar()
{
    inicializa();
    prepararNovaFase();

    num_vidas = 3;

    relogioDano.restart();
}

bool Jogador::carregar()
{
    const char* caminho = "jogador.txt";

    if (numeroJogador == 2)
        caminho = "jogador2.txt";

    ifstream arquivo(caminho);

    if (arquivo.is_open())
    {
        float posX, posY;
        int vidasSalvas, pontosSalvos;
        float velocidadeXSalva, velocidadeYSalva;
        bool noChaoSalvo;

        if (arquivo >> posX >> posY
                    >> vidasSalvas
                    >> pontosSalvos
                    >> velocidadeXSalva >> velocidadeYSalva
                    >> noChaoSalvo)
        {
            setPosicao(posX, posY);
            posicaoAnterior = getPosicao();

            num_vidas = vidasSalvas;
            pontos = pontosSalvos;

            velocidadeX = velocidadeXSalva;
            velocidadeY = velocidadeYSalva;

            noChao = noChaoSalvo;

            impulsoX = 0.f;
            invulneravel = false;

            relogioDano.restart();

            return true;
        }
    }

    return false;
}

//sobrecarga utilizada para perder uma vida sem deixar o valor negativo.
void Jogador::operator--()
{
    if (num_vidas > 0)
        num_vidas--;
}

//sobrecarga utilizada para acrescentar pontos ao jogador.
void Jogador::operator+=(int pontosGanhos)
{
    pontos += pontosGanhos;
}

void Jogador::colidir(Jogador* p)
{
    if (p != NULL)
    {
        // Este jogador esta sobre o outro
        if (getPosicaoAnterior().y + getTamanho().y <= p->getPosicaoAnterior().y + 0.1f)
        {
            setPosicao(getPosicao().x, p->getPosicao().y - getTamanho().y);

            pararQueda();
        }

        // O outro jogador esta sobre este
        else if (p->getPosicaoAnterior().y + p->getTamanho().y <= getPosicaoAnterior().y + 0.1f)
        {
            p->setPosicao(p->getPosicao().x, getPosicao().y - p->getTamanho().y);

            p->pararQueda();
        }

        // Colisao lateral
        else
        {
            setPosicao(getPosicaoAnterior().x, getPosicao().y);

            p->setPosicao(p->getPosicaoAnterior().x, p->getPosicao().y);
        }
    }
}

