#pragma once
#include<SFML/Graphics.hpp>
#include "Entidades.h"
#include "Personagens.h"
#include <fstream>

using namespace Entidades;
using namespace Personagens;

namespace Obstaculos
{
    class Obstaculo : public Entidade
    {

    protected:
        bool danoso;
        Jogador* pJogadorColisao;

    public:
        Obstaculo(float x = 0.f, float y = 0.f);
        ~Obstaculo();

        void salvarDataBuffer();
        virtual void executar() = 0;
        virtual void salvar() = 0;
        virtual bool carregar(std::ifstream& arquivo) = 0;
        virtual void obstaculizar(Jogador* p) = 0;
    };

    class Plataforma : public Obstaculo
    {
    private:
        int altura;
        int tipoTextura;
        void selecionarTextura(int tipo);

    public:
        Plataforma(int tipo);
        Plataforma(float x, float y, float largura, float altura, int tipo);
        ~Plataforma();

        void executar();
        void salvar();
        bool carregar(std::ifstream& arquivo);
        void obstaculizar(Jogador* p);
        void obstaculizar(Inimigo* p);
        void configurar(float x, float y, float largura, float altura);
    };

    class Ratoeira : public Obstaculo{

    private:
    short int danosidade;

    public:
    Ratoeira(float x = 190.f, float y = 380.f);
    ~Ratoeira();

    void salvarDataBuffer();
    void executar();
    void obstaculizar(Jogador* p);

    void salvar();
    bool carregar(std::ifstream& arquivo);

    };

    class Lama : public Obstaculo{

    private:
    float largura;

    public:
    Lama(float x = 250.f, float y = 382.f);
    ~Lama();

    void executar();
    void obstaculizar(Jogador* p);

    void salvar();
    bool carregar(std::ifstream& arquivo);

    };
}
