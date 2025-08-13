#pragma once
#include "Fantasma.hpp"
#include <vector>
#include <string>
#include <limits>
#include <cstdlib> // para abs

// Classe que representa um fantasma que patrulha pontos pré-definidos (waypoints)
class FantasmaPatrulheiro : public Fantasma {
private:
    // Lista de pontos (x,y) que o fantasma deve patrulhar
    std::vector<std::pair<int,int>> waypoints;

    // Índice do waypoint atual que o fantasma está seguindo
    int waypointIndex = 0;

    // Posição atual do fantasma
    int x = 0, y = 0;

    // Dimensões do mapa para limites e validação de movimento
    int altura = 0, largura = 0;

    // Cópia local do mapa para verificação de obstáculos
    std::vector<std::string> mapa;

    // Função que verifica se o fantasma pode andar para a posição (nx, ny)
    bool podeAndar(int nx, int ny) {
        // Verifica se está dentro dos limites do mapa
        if (nx < 0 || nx >= largura) return false;
        if (ny < 0 || ny >= altura) return false;

        // Verifica o caractere do mapa nessa posição
        char c = mapa[ny][nx];

        // Retorna false se encontrar uma parede representada por '=' ou '|'
        return (c != '=' && c != '|');
    }

public:
    // Construtor recebe a lista de waypoints para patrulhar
    FantasmaPatrulheiro(const std::vector<std::pair<int,int>>& pontos)
        : waypoints(pontos) {}

    // Inicializa o fantasma com mapa e tamanho, e posiciona no primeiro waypoint
    void inicializar(const std::vector<std::string>& mapa_, int altura_, int largura_) override {
        mapa = mapa_;           // copia o mapa localmente
        altura = altura_;       // define altura do mapa
        largura = largura_;     // define largura do mapa
        waypointIndex = 0;      // começa no primeiro waypoint

        // Se houver waypoints, posiciona fantasma no primeiro
        if (!waypoints.empty()) {
            x = waypoints[0].first;
            y = waypoints[0].second;
        }
    }

    // Função para perseguir o jogador, com previsão simplificada do próximo movimento
    void perseguir(int targetX, int targetY, const std::vector<std::string>& mapa_) override {
        // Se não tiver waypoints, não faz nada
        if (waypoints.empty()) return;

        // Variáveis para posição prevista do jogador
        int previstoX = targetX;
        int previstoY = targetY;

        // Variáveis estáticas para guardar última posição do jogador
        static int ultimoTargetX = targetX;
        static int ultimoTargetY = targetY;

        // Calcula diferença do movimento do jogador desde a última chamada
        int deltaX = targetX - ultimoTargetX;
        int deltaY = targetY - ultimoTargetY;

        // Previsão simples do próximo movimento do jogador:
        // Se mover mais em X, prevê um passo na direção X; senão na direção Y
        if (std::abs(deltaX) > std::abs(deltaY)) {
            previstoX = targetX + (deltaX > 0 ? 1 : -1);
            previstoY = targetY;
        } else if (std::abs(deltaY) > 0) {
            previstoY = targetY + (deltaY > 0 ? 1 : -1);
            previstoX = targetX;
        }

        // Atualiza última posição para próxima chamada
        ultimoTargetX = targetX;
        ultimoTargetY = targetY;

        // Busca o waypoint mais próximo da posição prevista do jogador
        int melhorIndex = 0;
        int melhorDist = std::numeric_limits<int>::max();

        for (size_t i = 0; i < waypoints.size(); ++i) {
            int wx = waypoints[i].first;
            int wy = waypoints[i].second;
            // Distância Manhattan do waypoint para a posição prevista
            int dist = std::abs(wx - previstoX) + std::abs(wy - previstoY);
            if (dist < melhorDist) {
                melhorDist = dist;
                melhorIndex = (int)i;
            }
        }

        // Destino será o waypoint escolhido
        auto [destX, destY] = waypoints[melhorIndex];

        // Calcula direção do movimento em X e Y para alcançar o waypoint
        int dx = 0, dy = 0;
        if (destX > x) dx = 1;
        else if (destX < x) dx = -1;

        if (destY > y) dy = 1;
        else if (destY < y) dy = -1;

        // Tenta andar em X primeiro; se não puder, tenta Y
        if (dx != 0 && podeAndar(x + dx, y)) {
            x += dx;
        }
        else if (dy != 0 && podeAndar(x, y + dy)) {
            y += dy;
        }
        else {
            // Se não andou, inverte a ordem para tentar Y primeiro e depois X
            if (dy != 0 && podeAndar(x, y + dy)) {
                y += dy;
            }
            else if (dx != 0 && podeAndar(x + dx, y)) {
                x += dx;
            }
            // Se não conseguir andar em nenhuma direção, fica parado
        }

        // Atualiza o índice do waypoint para o escolhido nesta movimentação
        waypointIndex = melhorIndex;
    }

    // Retorna a coordenada X atual do fantasma
    int getX() const override { return x; }

    // Retorna a coordenada Y atual do fantasma
    int getY() const override { return y; }

    // Define a posição do fantasma
    void setPosition(int nx, int ny) override { x = nx; y = ny; }

    // Movimento para fugir do jogador, movendo-se para o waypoint mais distante
    void fugir(int targetX, int targetY, const std::vector<std::string>& mapa) override {
        if (waypoints.empty()) return;

        // Seleciona waypoint mais distante do jogador para fugir
        int melhorIndex = 0;
        int melhorDist = -1; // valor inicial baixo para maximizar

        for (size_t i = 0; i < waypoints.size(); ++i) {
            int wx = waypoints[i].first;
            int wy = waypoints[i].second;
            int dist = abs(wx - targetX) + abs(wy - targetY); // distância Manhattan
            if (dist > melhorDist) {
                melhorDist = dist;
                melhorIndex = (int)i;
            }
        }

        // Destino será o waypoint mais distante
        auto [destX, destY] = waypoints[melhorIndex];

        // Direção para mover em X e Y em direção ao waypoint
        int dx = 0, dy = 0;
        if (destX > x) dx = 1;
        else if (destX < x) dx = -1;

        if (destY > y) dy = 1;
        else if (destY < y) dy = -1;

        // Tenta mover em X primeiro, depois Y
        if (dx != 0 && podeAndar(x + dx, y)) {
            x += dx;
        }
        else if (dy != 0 && podeAndar(x, y + dy)) {
            y += dy;
        }
        else {
            // Se não conseguir, inverte ordem para tentar Y primeiro, depois X
            if (dy != 0 && podeAndar(x, y + dy)) {
                y += dy;
            }
            else if (dx != 0 && podeAndar(x + dx, y)) {
                x += dx;
            }
            // Caso contrário, permanece parado
        }

        // Atualiza índice do waypoint para o escolhido na movimentação
        waypointIndex = melhorIndex;
    }
};
