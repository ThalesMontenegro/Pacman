#include "Labirinto.hpp"

// Inicializa o jogo, prepara variáveis e sons
void LabirintoGame::Start() {
    telaInicio = true;          // Começa na tela de início
    faseAtual = 0;              // Começa na primeira fase
    jogadorXAnterior = -1;      // Posições anteriores inválidas para forçar update
    jogadorYAnterior = -1;
    
    // Limpa os fantasmas existentes (libera memória)
    for (auto f : fantasmas) delete f;
    fantasmas.clear();

    std::srand((unsigned)std::time(nullptr)); // Inicializa gerador aleatório

    // Carrega sons para eventos do jogo
    soundManager.loadSound("inicio", "inicio.wav");
    soundManager.loadSound("andando", "andando.wav");
    soundManager.loadSound("morte", "morte.wav");
    soundManager.loadSound("powerup", "powerup.wav");
}

// Destrutor para liberar memória dos fantasmas quando o objeto for destruído
LabirintoGame::~LabirintoGame() {
    for (auto f : fantasmas) delete f;
}

// Cria fantasmas de tipos diferentes baseado no índice (polimorfismo)
Fantasma* LabirintoGame::criarFantasma(int indice) {
    switch (indice) {
        case 0: return new FantasmaSimples();                   // Fantasma básico
        case 1: return new FantasmaSeguidor();                  // Fantasma que persegue
        case 2: return new FantasmaMedroso(3);                   // Fantasma que foge perto
        case 3: {                                                // Fantasma patrulheiro com waypoints
            std::vector<std::pair<int,int>> waypoints = {
                {8, 5}, {28, 5}, {28, 13}, {8, 13}
            };
            return new FantasmaPatrulheiro(waypoints);
        }
        default:
            return new FantasmaSimples();  // padrão: fantasma simples
    }
}

// Carrega uma fase do jogo, posiciona jogador e fantasmas, conta pontos
void LabirintoGame::carregarFase(int fase) {
    vitoria = false;
    fimDoJogo = false;
    pontuacao = 0;
    totalPontos = 0;
    fantasmasLiberados = 0; // Fantasmas começam presos

    // Limpa fantasmas e posições do quartel anteriores
    for (auto f : fantasmas) delete f;
    fantasmas.clear();
    posicoesQuartel.clear();

    mapa = fases.getMapa(fase);              // Obtém mapa da fase
    altura = (int)mapa.size();
    largura = (int)mapa[0].size();

    // Conta pontos e posiciona jogador no mapa
    for (int y = 0; y < altura; ++y) {
        for (int x = 0; x < largura; ++x) {
            if (mapa[y][x] == '.') totalPontos++;    // Conta pontos disponíveis
            else if (mapa[y][x] == 'C') {            // Posição inicial do jogador
                jogador.setPosition(x, y);
                mapa[y][x] = ' ';                     // Limpa a posição no mapa
            }
        }
    }

    // Define a área do quartel dos fantasmas (onde começam presos)
    int quartelX = largura / 2;
    int quartelY = altura / 2;

    // Quatro posições no centro para os fantasmas
    posicoesQuartel.push_back({quartelX - 1, quartelY});
    posicoesQuartel.push_back({quartelX, quartelY});
    posicoesQuartel.push_back({quartelX + 1, quartelY});
    posicoesQuartel.push_back({quartelX, quartelY - 1});

    // Cria os fantasmas e posiciona dentro do quartel
    for (size_t i = 0; i < posicoesQuartel.size(); ++i) {
        Fantasma* f = criarFantasma(i);
        f->inicializar(mapa, altura, largura);
        f->setPosition(posicoesQuartel[i].first, posicoesQuartel[i].second);
        fantasmas.push_back(f);
    }
}

// Teleporta fantasma de índice para posição fora do quartel, liberando-o para andar
void LabirintoGame::teleportarFantasmaParaFora(int indiceFantasma) {
    int saidaX = largura / 2;
    int saidaY = (altura / 2) - 2; // posição logo acima do quartel

    if (fantasmas[indiceFantasma]) {
        fantasmas[indiceFantasma]->setPosition(saidaX, saidaY);
    }
}

// Libera fantasmas progressivamente conforme pontuação do jogador
void LabirintoGame::liberarFantasma() {
    int limite = pontuacao / 5;  // A cada 5 pontos libera 1 fantasma
    if (limite > fantasmasLiberados && fantasmasLiberados < (int)fantasmas.size()) {
        teleportarFantasmaParaFora(fantasmasLiberados);
        fantasmasLiberados++;
    }
}

// Atualiza o estado do jogo a cada frame, controla entrada e movimentos
void LabirintoGame::Update(float dt) {
    // Tela inicial: espera entrada para iniciar
    if (telaInicio) {
        static bool somTocado = false;
        if (!somTocado) {
            soundManager.playSound("inicio");
            somTocado = true;
        }
        if (GetKey('\n') || GetKey(' ')) {
            telaInicio = false;
            carregarFase(faseAtual);
            jogadorXAnterior = jogador.getX();
            jogadorYAnterior = jogador.getY();
            somTocado = false; // prepara para próxima tela inicial
        }
        return;
    }

    // Fim de jogo ou vitória: aguarda reinício
    if (fimDoJogo || vitoria) {
        if (GetKey('\n') || GetKey(' ')) {
            fimDoJogo = false;
            vitoria = false;
            vidas = 3;  // reseta vidas para novo jogo
            faseAtual = 0;
            carregarFase(faseAtual);
            jogadorXAnterior = jogador.getX();
            jogadorYAnterior = jogador.getY();
        }
        return;
    }

    // Atualiza tempo e estado do power-up
    if (powerUpAtivo) {
        tempoPowerUp -= dt;
        if (tempoPowerUp <= 0.0f) {
            powerUpAtivo = false;
            tempoPowerUp = 0.0f;
        }
    }

    // Leitura de teclado para movimentação do jogador
    int dx = 0, dy = 0;
    if (GetKey('W')||GetKey('w')) dy = -1;
    if (GetKey('S')||GetKey('s')) dy = 1;
    if (GetKey('A')||GetKey('a')) dx = -1;
    if (GetKey('D')||GetKey('d')) dx = 1;

    int novoX = jogador.getX() + dx;
    int novoY = jogador.getY() + dy;

    char destino = mapa[novoY][novoX];

    // Se o destino não for parede, atualiza posição do jogador
    if (destino != '|' && destino != '=') {
        jogador.setPosition(novoX, novoY);

        // Caso jogador colete ponto
        if (mapa[novoY][novoX] == '.') {
            pontuacao++;
            mapa[novoY][novoX] = ' ';  // Remove ponto do mapa

            // Se coletou todos os pontos, avança fase ou termina jogo
            if (pontuacao == totalPontos) {
                vitoria = true;
                faseAtual++;
                if (faseAtual < fases.getTotalFases()) {
                    carregarFase(faseAtual);
                } else {
                    fimDoJogo = true;
                }
            }

            liberarFantasma();  // Libera fantasmas conforme pontuação
        }
        // Caso jogador pegue power-up
        else if (mapa[novoY][novoX] == 'o') {
            powerUpAtivo = true;
            tempoPowerUp = DURACAO_POWERUP;
            mapa[novoY][novoX] = ' ';
            soundManager.playSound("powerup");  // Som power-up ativado
        }
    }

    // Verifica se jogador realmente se moveu para tocar som de andar
    bool pacmanMoveu = (jogador.getX() != jogadorXAnterior || jogador.getY() != jogadorYAnterior);

    if (pacmanMoveu) {
        soundManager.playSound("andando");
        jogadorXAnterior = jogador.getX();
        jogadorYAnterior = jogador.getY();
    }

    // Controla atraso no movimento dos fantasmas quando power-up ativo (mais lento)
    if (powerUpAtivo) {
        tempoDesdeUltimoMovimentoFantasma += dt;
        if (tempoDesdeUltimoMovimentoFantasma < DELAY_FANTASMA_POWERUP) {
            return; // Espera próximo update para mover fantasmas
        }
        tempoDesdeUltimoMovimentoFantasma = 0.0f;
    }

    // Move fantasmas somente se Pacman se mexeu
    if (pacmanMoveu) {
        for (int i = 0; i < fantasmasLiberados && i < (int)fantasmas.size(); i++) {
            if (powerUpAtivo) {
                // Fantasmas fogem do jogador
                fantasmas[i]->fugir(jogador.getX(), jogador.getY(), mapa);
            } else {
                // Fantasmas perseguem o jogador
                fantasmas[i]->perseguir(jogador.getX(), jogador.getY(), mapa);
            }

            // Verifica colisão entre fantasma e jogador
            if (fantasmas[i]->getX() == jogador.getX() && fantasmas[i]->getY() == jogador.getY()) {
                if (powerUpAtivo) {
                    // Fantasma é "comido" e retorna ao quartel
                    teleportarFantasmaParaFora(i);
                } else {
                    // Jogador perde vida
                    vidas--;
                    soundManager.playSound("morte");
                    if (vidas <= 0) {
                        fimDoJogo = true;
                        vitoria = false;
                    } else {
                        carregarFase(faseAtual);
                    }
                    break;  // Sai do loop após morrer
                }
            }
        }
    }
}

// Desenha toda a tela do jogo (mapa, jogador, fantasmas, HUD)
void LabirintoGame::Draw() {
    Clear(); // Limpa a tela

    const int offsetX = 1; // Pequeno deslocamento para desenho ficar no centro
    const int offsetY = 1;

    // Tela inicial mostra título e instruções
    if (telaInicio) {
        desenharTituloPequeno();
        return;
    }

    // Desenha o mapa caracter a caracter
    for (int y = 0; y < altura; ++y) {
        for (int x = 0; x < largura; ++x) {
            DrawChar(x + offsetX, y + offsetY, mapa[y][x]);
        }
    }

    // Desenha o jogador representado pelo caractere '@'
    DrawChar(jogador.getX() + offsetX, jogador.getY() + offsetY, '@');

    // Desenha fantasmas liberados com caracteres específicos
    for (int i = 0; i < fantasmasLiberados && i < (int)fantasmas.size(); i++) {
        char ch = 'F';
        switch (i) {
            case 0: ch = 'P'; break;
            case 1: ch = 'R'; break;
            case 2: ch = 'C'; break;
            case 3: ch = 'L'; break;
            default: ch = 'V'; break;
        }
        DrawChar(fantasmas[i]->getX() + offsetX, fantasmas[i]->getY() + offsetY, ch);
    }

    // Exibe a pontuação no rodapé
    std::string texto = "Pontos: " + std::to_string(pontuacao.getValor()) + "/" + std::to_string(totalPontos.getValor());
    for (size_t i = 0; i < texto.size(); ++i)
        DrawChar(i + offsetX, altura + 1 + offsetY, texto[i]);

    // Exibe número de vidas como ícones "<3"
    std::string vidasStr = "Vidas: ";
    for (int i = 0; i < vidas; i++) vidasStr += "<3";
    for (size_t i = 0; i < vidasStr.size(); ++i)
        DrawChar(i + offsetX, altura + 2 + offsetY, vidasStr[i]);

    // Indica se power-up está ativo no rodapé centralizado
    if (powerUpAtivo) {
        std::string pmsg = "POWER-UP ATIVO!";
        int px = (largura - (int)pmsg.size()) / 2 + offsetX;
        int py = altura + 3 + offsetY;
        for (size_t i = 0; i < pmsg.size(); ++i)
            DrawChar(px + i, py, pmsg[i]);
    }

    // Mostra mensagem de fim de jogo ou vitória no rodapé centralizado
    if (fimDoJogo || vitoria) {
        std::string msg = vitoria ? "FIM DO JOGO! VOCE VENCEU!" : "GAME OVER! O FANTASMA TE PEGOU!";
        int msgX = (largura - (int)msg.size()) / 2 + offsetX;
        int msgY = altura + 4 + offsetY;
        for (size_t i = 0; i < msg.size(); ++i)
            DrawChar(msgX + i, msgY, msg[i]);
    }
}

// Desenha a tela de título com arte ASCII e instruções
void LabirintoGame::desenharTituloPequeno() {
    std::vector<std::string> titulo = {
        R"(_______  _______  _______   _______  _______  __      )",
        R"(  ____ ) (  ___  )(  ____ ) (       )(  ___  )( (    /|)",
        R"(| (    )|| (   ) || (       | () () || (   ) ||  \  ( |)",
        R"(| (____)|| (___) || | _____ | || || || (___) ||   \ | |)",
        R"(|  ____) |  ___  || |(_____)| |(_)| ||  ___  || (\ \) |)",
        R"(| (      | (   ) || |       | |   | || (   ) || | \   |)",
        R"(| )      | )   ( || (____/) | )   ( || )   ( || )  \  |)",
        R"(|/       |/       (_______/ |/       |/       |/    )_))"
    };

    const int larguraTela = 80; // largura fixa para centralizar título

    int startY = 5;  // posição vertical para começar o título
    int startX = (larguraTela - (int)titulo[0].size()) / 2; // centraliza horizontalmente

    // Desenha linha a linha a arte ASCII do título
    for (size_t i = 0; i < titulo.size(); ++i) {
        for (size_t j = 0; j < titulo[i].size(); ++j) {
            DrawChar(startX + (int)j, startY + (int)i, titulo[i][j]);
        }
    }
}
    // Instruções para o usuário começar o
