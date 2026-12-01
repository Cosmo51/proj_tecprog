#include "Menu.h"
#include "Gerenciadores.h"
#include "Jogo.h"
#include <iostream>
#include <string>
#include <stdlib.h>

using namespace std;
Menu::Menu() : pJogo(NULL),
               opcaoSelecionada(0),
               teclaCimaAnterior(false),
               teclaBaixoAnterior(false),
               teclaEnterAnterior(false),
               tipoMenu(0),
               nomeJogador(""),
               teclaBackspaceAnterior(false)
{
    if (pGG == NULL || !pGG->carregarFonte(fonte, "arial.ttf"))
    {
        cout << "Erro ao carregar a fonte!" << endl;
    }

    definirFigura(0.f, 0.f, 1000.f, 750.f, sf::Color::White);
    carregarTextura("assets/fundo_menu.png");
}

Menu::~Menu()
{

}

void Menu::executar()
{
    desenhar();

    if (pGG != NULL)
    {
        bool teclaCimaAtual = pGG->teclaPressionada(sf::Keyboard::Key::Up);
        bool teclaBaixoAtual = pGG->teclaPressionada(sf::Keyboard::Key::Down);
        bool teclaEnterAtual = pGG->teclaPressionada(sf::Keyboard::Key::Enter);
        bool teclaEscAtual = pGG->teclaPressionada(sf::Keyboard::Key::Escape);

        int quantidadeOpcoes = 0;


        //recebe os caracteres do gerenciador e limita o tamanho do nome.
        if (tipoMenu == 5)
        {
            char32_t caractere;

            while (pGG->obterCaractereDigitado(caractere))
            {

                if (caractere >= 32 && caractere <= 126 &&
                    nomeJogador.size() < 16)
                {
                    nomeJogador += static_cast<char>(caractere);
                }
            }


            bool teclaBackspaceAtual =
                pGG->teclaPressionada(sf::Keyboard::Key::Backspace);

            if (teclaBackspaceAtual && !teclaBackspaceAnterior &&
                !nomeJogador.empty())
            {
                nomeJogador.pop_back();
            }

            teclaBackspaceAnterior = teclaBackspaceAtual;
        }

        switch (tipoMenu)
        {
            case 0:
                quantidadeOpcoes = 5;
                break;

            case 1:
                quantidadeOpcoes = 3;
                break;

            case 2:
                quantidadeOpcoes = 4;
                break;

            case 3:
            case 4:
                quantidadeOpcoes = 3;
                break;

            case 7:
                quantidadeOpcoes = 3;
                break;

            case 6:
                quantidadeOpcoes = 1;
                break;
        }

        // Navegacao para cima
        if (tipoMenu != 5 && teclaCimaAtual && !teclaCimaAnterior)
        {
            opcaoSelecionada--;

            if (opcaoSelecionada < 0)
                opcaoSelecionada = quantidadeOpcoes - 1;
        }

        // Navegacao para baixo
        if (tipoMenu != 5 && teclaBaixoAtual && !teclaBaixoAnterior)
        {
            opcaoSelecionada++;

            if (opcaoSelecionada >= quantidadeOpcoes)
                opcaoSelecionada = 0;
        }

        // Voltar ao menu principal com Esc
        if (tipoMenu == 7 && teclaEscAtual)
        {
            setTipoMenu(0);
            teclaEnterAnterior = teclaEnterAtual;
        }

        else if (tipoMenu == 5 && teclaEscAtual)
        {
            setTipoMenu(0);
            nomeJogador.clear();
            teclaEnterAnterior = teclaEnterAtual;
        }
        else
        {
            // Confirmacao do nome
            if (tipoMenu == 5 && teclaEnterAtual && !teclaEnterAnterior)
            {
                /*funcao encontrada no google apos o questionamento
                a respeito de um nome formado apenas por espacos*/
                if(nomeJogador.find_first_not_of(' ') != string::npos && pJogo != NULL)
                {
                    pJogo->setModoTeste(false);
                    pJogo->setNomeJogador(nomeJogador);
                    pJogo->iniciarJogo();
                }
            }


            // Confirmacao da opcao
            if (tipoMenu != 5 &&
            teclaEnterAtual && !teclaEnterAnterior)
            {
                if (pJogo != NULL)
                {
                    switch (tipoMenu)
                    {
                        // Menu principal
                        case 0:
                            switch (opcaoSelecionada)
                            {
                                case 0:
                                    nomeJogador.clear();
                                    setTipoMenu(7);
                                    break;

                                case 1:
                                    setTipoMenu(1);
                                    break;

                                case 2:
                                    pJogo->carregarJogo();
                                    break;

                                case 3:
                                    setTipoMenu(6);
                                    break;

                                case 4:
                                    pJogo->sair();
                                    break;

                            }
                            break;

                        // Escolha do modo de jogo
                        case 7:
                            if (opcaoSelecionada == 2)
                                setTipoMenu(0);
                            else
                            {
                                pJogo->setModoDupla(opcaoSelecionada == 1);
                                nomeJogador.clear();
                                setTipoMenu(5);
                            }
                            break;

                        // Selecao de fases
                        case 1:
                            switch (opcaoSelecionada)
                            {
                                case 0:
                                    pJogo->setModoDupla(false);
                                    pJogo->setModoTeste(true);
                                    pJogo->iniciarJogo(1);
                                    break;

                                case 1:
                                    pJogo->setModoDupla(false);
                                    pJogo->setModoTeste(true);
                                    pJogo->iniciarJogo(2);
                                    break;

                                case 2:
                                    setTipoMenu(0);
                                    opcaoSelecionada = 1;
                                    break;
                            }
                            break;

                        // Menu de pausa
                        case 2:
                            switch (opcaoSelecionada)
                            {
                                case 0:
                                    pJogo->pausar(false);
                                    break;

                                case 1:
                                    pJogo->salvarJogo();
                                    break;

                                case 2:
                                    pJogo->voltarMenu();
                                    break;

                                case 3:
                                    pJogo->sair();
                                    break;
                            }
                            break;


                        // Game Over e Vitoria
                        case 3:
                        case 4:
                            switch (opcaoSelecionada)
                            {
                                case 0:
                                    pJogo->reiniciarJogo();
                                    break;

                                case 1:
                                    pJogo->voltarMenu();
                                    break;

                                case 2:
                                    pJogo->sair();
                                    break;
                            }
                            break;

                        case 6:
                            setTipoMenu(0);
                            break;
                    }
                }
            }

            if (pGG->estaAberta())
            {
                teclaCimaAnterior = teclaCimaAtual;
                teclaBaixoAnterior = teclaBaixoAtual;
                teclaEnterAnterior = teclaEnterAtual;

                // Desenha o menu principal
                if (tipoMenu == 0)
                {
                    pGG->desenharTexto(fonte, "RATINHO NA FAZENDA", 50, sf::Color::Yellow, 220.f, 100.f);

                    const string opcoes[5] = {
                        "Novo jogo",
                        "Selecionar fase",
                        "Carregar jogo",
                        "Ranking",
                        "Sair"
                    };

                    const float posicoes[][2] = {
                        {420.f, 250.f},
                        {380.f, 325.f},
                        {395.f, 400.f},
                        {435.f, 475.f},
                        {470.f, 550.f}
                    };

                    for (int i = 0; i < 5; i++)
                    {
                        sf::Color cor = sf::Color::White;
                        if (i == opcaoSelecionada)
                            cor = sf::Color::Yellow;

                        pGG->desenharTexto(fonte, opcoes[i], 35, cor,
                                           posicoes[i][0], posicoes[i][1]);
                    }
                }

                else if (tipoMenu == 7)
                {
                    pGG->desenharTexto(fonte, "MODO DE JOGO", 50, sf::Color::Yellow, 300.f, 100.f);

                    const string opcoes[3] = {"Um jogador", "Dois jogadores", "Voltar"};
                    const float posicoes[][2] = {{400.f, 250.f}, {370.f, 325.f}, {455.f, 400.f}};
                    for (int i = 0; i < 3; i++)
                    {
                        sf::Color cor = sf::Color::White;
                        if (i == opcaoSelecionada)
                            cor = sf::Color::Yellow;

                        pGG->desenharTexto(fonte, opcoes[i], 35, cor,
                                           posicoes[i][0], posicoes[i][1]);
                    }
                }

                // Desenha o menu de selecao de fases
                else if (tipoMenu == 1)
                {
                    pGG->desenharTexto(fonte, "SELECIONAR FASE", 50, sf::Color::Yellow, 270.f, 100.f);

                    const string opcoes[3] = {
                        "Primeira fase",
                        "Segunda fase",
                        "Voltar"
                    };

                    const float posicoes[][2] = {
                        {400.f, 250.f},
                        {390.f, 325.f},
                        {455.f, 400.f}
                    };

                    for (int i = 0; i < 3; i++)
                    {
                        sf::Color cor = sf::Color::White;
                        if (i == opcaoSelecionada)
                            cor = sf::Color::Yellow;

                        pGG->desenharTexto(fonte, opcoes[i], 35, cor,
                                           posicoes[i][0], posicoes[i][1]);
                    }
                }

                // Desenha o menu de pausa
                else if (tipoMenu == 2)
                {
                    pGG->desenharTexto(fonte, "JOGO PAUSADO", 50, sf::Color::Yellow, 305.f, 100.f);

                    const string opcoes[4] = {
                        "Continuar jogo",
                        "Salvar jogo",
                        "Menu principal",
                        "Sair"
                    };

                    const float posicoes[][2] = {
                        {385.f, 250.f},
                        {410.f, 325.f},
                        {380.f, 400.f},
                        {470.f, 475.f}
                    };

                    for (int i = 0; i < 4; i++)
                    {
                        sf::Color cor = sf::Color::White;
                        if (i == opcaoSelecionada)
                            cor = sf::Color::Yellow;

                        pGG->desenharTexto(fonte, opcoes[i], 35, cor,
                                           posicoes[i][0], posicoes[i][1]);
                    }
                }

                // Desenha as telas de Game Over e Vitoria
                else if (tipoMenu == 3 || tipoMenu == 4)
                {
                    if (tipoMenu == 3)
                    {
                        pGG->desenharTexto(fonte, "GAME OVER", 50, sf::Color::Red, 345.f, 100.f);
                    }
                    else
                    {
                        pGG->desenharTexto(fonte, "VITORIA!", 50, sf::Color::Green, 390.f, 100.f);
                    }


                    // Pontuacao final
                    string pontuacao;

                    if (pJogo != NULL)
                        pontuacao = "Pontuacao final: " + to_string(pJogo->getPontuacao());

                    pGG->desenharTexto(fonte, pontuacao, 30, sf::Color::White, 350.f, 200.f);

                    const string opcoes[3] = {
                        "Jogar novamente",
                        "Menu principal",
                        "Sair"
                    };

                    const float posicoes[][2] = {
                        {365.f, 325.f},
                        {380.f, 400.f},
                        {470.f, 475.f}
                    };

                    for (int i = 0; i < 3; i++)
                    {
                        sf::Color cor = sf::Color::White;
                        if (i == opcaoSelecionada)
                            cor = sf::Color::Yellow;

                        pGG->desenharTexto(fonte, opcoes[i], 35, cor,
                                           posicoes[i][0], posicoes[i][1]);
                    }
                }

                //exibe ate dez pontuacoes em ordem decrescente.
                else if (tipoMenu == 6)
                {
                    pGG->desenharTexto(fonte, "RANKING", 50, sf::Color::Yellow, 390.f, 100.f);
                    const multimap<int, string>& pontuacoes = pJogo->getRanking().getPontuacoes();

                    int posicao = 1;
                    float altura = 170.f;

                    for (multimap<int, string>::const_reverse_iterator it = pontuacoes.rbegin();
                    it != pontuacoes.rend() && posicao <= 10; it++)
                    {
                        string texto = to_string(posicao) + ". " + it->second + " - " + to_string(it->first) + " pontos";

                        pGG->desenharTexto(fonte, texto, 27, sf::Color::White, 300.f, altura);

                        altura += 40.f;
                        posicao++;
                    }

                    pGG->desenharTexto(fonte, "ENTER - Voltar", 25, sf::Color::Yellow, 400.f, 600.f);
                }

                // Tela de entrada do nome
                else if (tipoMenu == 5)
                {
                    pGG->desenharTexto(fonte, "NOVO JOGO", 50, sf::Color::Yellow, 350.f, 150.f);

                    pGG->desenharTexto(fonte, "Digite o nome do jogador ou da dupla:", 30, sf::Color::White, 240.f, 300.f);

                    pGG->desenharTexto(fonte, nomeJogador + "_", 35, sf::Color::Yellow, 350.f, 370.f);

                    pGG->desenharTexto(fonte, "ENTER - Confirmar | BACKSPACE - Apagar | ESC - Voltar", 20, sf::Color::White, 250.f, 470.f);
                }
            }
        }
    }
}

void Menu::setJogo(Jogo* pJ)
{
    pJogo = pJ;
}

void Menu::setTipoMenu(int tipo)
{
    tipoMenu = tipo;
    opcaoSelecionada = 0;
}

//exibe a pontuacao e as vidas de acordo com o modo de jogo.
void Menu::desenharPlacar(int pontos, int vidas1, int vidas2, bool dupla)
{
    if (pGG != NULL)
    {
        string texto = "Pontos: " + to_string(pontos) + " | P1: " + to_string(vidas1) + " vidas";
        if (dupla)
            texto += " | P2: " + to_string(vidas2) + " vidas";
        pGG->desenharTexto(fonte, texto, 20, sf::Color::White, 10.f, 10.f);
    }
}
