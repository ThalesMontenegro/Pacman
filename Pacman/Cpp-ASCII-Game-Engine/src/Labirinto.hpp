#pragma once
#include <vector>
#include <string>
#include "Fantasma.hpp"
#include "FantasmaSimples.hpp"
#include "FantasmaSeguidor.hpp"
#include "FantasmaMedroso.hpp"
#include "Patrulheiro.hpp"
#include "Pacman.hpp"
#include "Fases.hpp"
#include "../GameEngine.hpp"
#include "audio.hpp"
#include "pontos.hpp"
#include "fantasmaseguidor2.hpp"
#include <SFML/Audio.hpp>


class LabirintoGame : public GameEngine {
public:
    SoundManager soundManager;
    void Start() override;
    void Update(float dt) override;
    void Draw() override;
    ~LabirintoGame();
    Fases fases;

private:
    void carregarFase(int fase);
    void desenharTituloPequeno();
    void liberarFantasma();
    void teleportarFantasmaParaFora(int indiceFantasma);

    std::vector<std::string> mapa;
    int altura, largura;
    bool vitoria = false;
    bool fimDoJogo = false;
    bool telaInicio = true;
    int faseAtual = 0;

    Pacman jogador;

    std::vector<Fantasma*> fantasmas;
    std::vector<std::pair<int,int>> posicoesQuartel;

    int jogadorXAnterior;
    int jogadorYAnterior;

    int fantasmasLiberados = 0;

    Fantasma* criarFantasma(int indice);
    private:
    int vidas = 3;

    bool powerUpAtivo = false;
    float tempoPowerUp = 0.0f;
    const float DURACAO_POWERUP = 10.0f;

    // Controle de cooldown para movimento lento dos fantasmas
    float tempoDesdeUltimoMovimentoFantasma = 0.0f;
    const float DELAY_FANTASMA_POWERUP = 0.5f; // Fantasmas movem a cada 0.5s quando powerup ativo
    Pontos pontuacao;
    Pontos totalPontos;

    

};
