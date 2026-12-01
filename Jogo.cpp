#include "Jogo.h"
#include <iostream>
#include <fstream>

using namespace std;

Jogo::Jogo() : pJog1(20.f, 695.f, 1), pJog2(60.f, 695.f, 2), noMenu(true), faseAtual(1),
               pausado(false), modoTeste(false), modoDupla(false)
{
    fase1.setJogador(&pJog1);
    fase2.setJogador(&pJog1);

    menu.setJogo(this);

    executar();
}

Jogo::~Jogo()
{

}

//loop principal, responsavel por alternar entre o jogo e os menus.
void Jogo::executar()
{
    bool teclaPAnterior = false;

    while (GG.estaAberta())
    {
        GG.tratarEventos();

        if (!GG.estaAberta())
            break;

        // Menu principal
        if (noMenu)
        {
            GG.limpar();

            menu.executar();

            if (!GG.estaAberta())
                break;

            GG.mostrar();
        }
        else
        {
            // Controle da pausa
            bool teclaPAtual = GG.teclaPressionada(sf::Keyboard::Key::P);

            if (teclaPAtual && !teclaPAnterior)
            {
                pausar(!pausado);
            }

            teclaPAnterior = teclaPAtual;

            // Menu de pausa
            if (pausado)
            {
                GG.limpar();

                menu.executar();

                if (!GG.estaAberta())
                    break;

                GG.mostrar();
            }
            else
            {
                GG.limpar();

                if (pJog1.getVidas() > 0)
                    pJog1.executar();

                if (modoDupla && pJog2.getVidas() > 0)
                    pJog2.executar();

                if (faseAtual == 1)
                {
                    fase1.executar();
                }
                else
                {
                    fase2.executar();
                }

                if (pJog1.getVidas() <= 0 && (!modoDupla || pJog2.getVidas() <= 0))
                {
                    finalizarJogo(false);
                }
                else if (faseAtual == 1 && fase1.getVenceu())
                {
                    cout << "FASE 1 CONCLUIDA!" << endl;
                    cout << "Pontuacao: "
                         << getPontuacao() << endl;

                    faseAtual = 2;
                    pJog1.prepararNovaFase();

                    if (modoDupla)
                        pJog2.prepararNovaFase();
                }
                else if (faseAtual == 2 && fase2.getVenceu())
                {
                    finalizarJogo(true);
                }
                else
                {
                    if (pJog1.getVidas() > 0)
                        pJog1.desenhar();

                    if (modoDupla && pJog2.getVidas() > 0)
                        pJog2.desenhar();

                    menu.desenharPlacar(getPontuacao(), pJog1.getVidas(), pJog2.getVidas(), modoDupla);

                    GG.mostrar();
                }
            }
        }
    }
}

//reinicia os jogadores e as fases antes de iniciar uma nova partida.
void Jogo::iniciarJogo(int fase)
{

    pJog1.reiniciar();
    pJog2.reiniciar();

    fase1.reiniciar();
    fase2.reiniciar();

    faseAtual = fase;
    faseInicial = fase;

    pausado = false;
    noMenu = false;
}

void Jogo::sair()
{
    GG.fechar();
}

//interrompe os temporizadores dos jogadores e dos inimigos da fase atual.
void Jogo::pausar(bool pausa)
{
    pausado = pausa;

    pJog1.pausar(pausado);
    if (modoDupla)
        pJog2.pausar(pausado);

    if (faseAtual == 1)
        fase1.pausar(pausado);
    else
        fase2.pausar(pausado);

    if (pausado)
    {
        menu.setTipoMenu(2);
        cout << "JOGO PAUSADO!" << endl;
    }
    else
    {
        cout << "JOGO RETOMADO!" << endl;
    }
}

void Jogo::voltarMenu()
{
    pausado = false;
    noMenu = true;

    menu.setTipoMenu(0);
}

int Jogo::getPontuacao() const
{
    if (modoDupla)
        return pJog1.getPontos() + pJog2.getPontos();
    return pJog1.getPontos();
}

//registra a pontuacao apenas nas partidas que nao sao de teste.
void Jogo::finalizarJogo(bool venceu)
{
    pausado = false;
    noMenu = true;

    if (!modoTeste)
    {
        ranking.adicionarPontuacao(getPontuacao(), nomeJogador);
        ranking.salvar();
    }

    if (venceu)
        menu.setTipoMenu(4);
    else
        menu.setTipoMenu(3);
}

void Jogo::setNomeJogador(const string& nome)
{
    nomeJogador = nome;
}

const string& Jogo::getNomeJogador() const
{
    return nomeJogador;
}

Ranking& Jogo::getRanking()
{
    return ranking;
}

void Jogo::setModoTeste(bool teste)
{
    modoTeste = teste;
}

//salva os dados gerais da partida, dos jogadores e da fase atual.
void Jogo::salvarJogo()
{
    if (!modoTeste)
    {
        ofstream arquivo("jogo.txt");

        if (arquivo.is_open())
        {
            arquivo << faseAtual << endl;
            arquivo << nomeJogador << endl;
            arquivo << modoDupla << endl;
            arquivo.close();

            pJog1.salvar();
            if (modoDupla)
                pJog2.salvar();

            if (faseAtual == 1)
                fase1.salvar();
            else
                fase2.salvar();

            cout << "Jogo salvo!" << endl;
        }
        else
        {
            cout << "Erro ao salvar jogo!" << endl;
        }
    }
    else
    {
        cout << "Nao e possivel salvar partidas de teste!" << endl;
    }
}

//recupera a partida e o modo de jogo a partir dos arquivos salvos.
void Jogo::carregarJogo()
{
    ifstream arquivo("jogo.txt");

    int faseSalva;
    string nomeSalvo;
    bool duplaSalva;

    if (arquivo >> faseSalva &&
        getline(arquivo >> ws, nomeSalvo) &&
        arquivo >> duplaSalva &&
        pJog1.carregar() &&
        (!duplaSalva || pJog2.carregar()))
    {
        if ((faseSalva == 1 && fase1.carregar()) ||
            (faseSalva == 2 && fase2.carregar()))
        {
            faseAtual = faseSalva;
            nomeJogador = nomeSalvo;
            setModoDupla(duplaSalva);

            if (faseAtual == 1)
                fase2.reiniciar();
            else
                fase1.reiniciar();

            modoTeste = false;
            noMenu = false;

            pausar(false);

            cout << "Jogo carregado!" << endl;
        }
        else
        {
            cout << "Erro ao carregar fase!" << endl;
        }
    }
    else
    {
        cout << "Erro ao carregar jogo!" << endl;
    }
}

void Jogo::setModoDupla(bool dupla)
{
    modoDupla = dupla;
    if (modoDupla)
    {
        fase1.setJogador2(&pJog2);
        fase2.setJogador2(&pJog2);
    }
    else
    {
        fase1.setJogador2(NULL);
        fase2.setJogador2(NULL);
    }
}

//no modo teste, reinicia a fase inicialmente selecionada.
void Jogo::reiniciarJogo()
{
    if (modoTeste)
        iniciarJogo(faseInicial);
    else
        iniciarJogo(1);
}
