#pragma once
// Garante que este arquivo de cabeçalho seja incluído apenas uma vez.

#include "Fantasma.hpp"
// Inclui a classe base Fantasma2 para herdar dela.

#include <vector>
#include <string>
#include <cstdlib>  // para std::rand, std::srand
#include <ctime>    // para std::time (seed aleatória)
#include <cmath>    // para std::abs (valor absoluto)

class FantasmaSeguidor : public Fantasma {
private:
    int x, y;             // Posição atual do fantasma no mapa
    int altura, largura;  // Dimensões do mapa para validação de movimento
    int movimentos;       // Contador de movimentos para começar a perseguir o jogador
    bool seguindo;        // Flag que indica se o fantasma está perseguindo o jogador

public:
    // Construtor inicializa variáveis e seta semente aleatória para rand()
    FantasmaSeguidor() : x(0), y(0), altura(0), largura(0), movimentos(0), seguindo(false) {
        std::srand((unsigned)std::time(nullptr));
    }

    // Inicializa o fantasma: seta dimensões do mapa, posição inicial no centro, reseta contador e flag
    void inicializar(const std::vector<std::string>& mapa, int altura, int largura) override {
        this->altura = altura;
        this->largura = largura;
        x = largura / 2;  // Posição horizontal inicial no centro do mapa
        y = altura / 2;   // Posição vertical inicial no centro do mapa
        movimentos = 0;   // Zera o contador de movimentos
        seguindo = false; // Fantasma começa sem perseguir
    }

    // Função auxiliar que verifica se o fantasma pode andar na posição (nx, ny) no mapa
    bool podeAndar(int nx, int ny, const std::vector<std::string>& mapa) {
        // Verifica se está dentro dos limites do mapa
        if (nx < 0 || ny < 0 || nx >= largura || ny >= altura) return false;

        char c = mapa[ny][nx]; // Pega caractere do mapa naquela posição

        // Retorna true se não for parede (simbolos proibidos)
        return (c != '#' && c != '=' && c != '|');
    }

    // Lógica de perseguição do fantasma
    void perseguir(int targetX, int targetY, const std::vector<std::string>& mapa) override {
        movimentos++;  // Incrementa contador de movimentos a cada chamada

        // Após 40 movimentos, o fantasma começa a perseguir o jogador
        if (movimentos >= 40) {
            seguindo = true;
        }

        if (seguindo) {
            // Calcula diferenças de posição entre jogador e fantasma
            int dx = targetX - x;
            int dy = targetY - y;

            // Fantasma tenta se mover na direção do jogador priorizando o eixo com maior distância
            if (std::abs(dx) > std::abs(dy)) {
                if (dx > 0 && podeAndar(x + 1, y, mapa)) x++;        // Move para direita
                else if (dx < 0 && podeAndar(x - 1, y, mapa)) x--;   // Move para esquerda
                else if (dy > 0 && podeAndar(x, y + 1, mapa)) y++;   // Move para baixo
                else if (dy < 0 && podeAndar(x, y - 1, mapa)) y--;   // Move para cima
            } else {
                if (dy > 0 && podeAndar(x, y + 1, mapa)) y++;        // Move para baixo
                else if (dy < 0 && podeAndar(x, y - 1, mapa)) y--;   // Move para cima
                else if (dx > 0 && podeAndar(x + 1, y, mapa)) x++;   // Move para direita
                else if (dx < 0 && podeAndar(x - 1, y, mapa)) x--;   // Move para esquerda
            }
        } else {
            // Antes de começar a perseguir, movimenta-se aleatoriamente
            static const int dxs[4] = {0, 1, 0, -1};
            static const int dys[4] = {-1, 0, 1, 0};
            int dir = std::rand() % 4;       // Escolhe uma direção aleatória (0 a 3)
            int novoX = x + dxs[dir];        // Calcula nova posição X candidata
            int novoY = y + dys[dir];        // Calcula nova posição Y candidata

            // Se o movimento é válido, atualiza a posição
            if (podeAndar(novoX, novoY, mapa)) {
                x = novoX;
                y = novoY;
            }
        }
    }

    // Comportamento de fuga do fantasma em relação ao jogador
    void fugir(int targetX, int targetY, const std::vector<std::string>& mapa) override {
        int dx = x - targetX;  // Distância horizontal invertida (para fugir)
        int dy = y - targetY;  // Distância vertical invertida

        int nx = x;  // Nova posição candidata X
        int ny = y;  // Nova posição candidata Y

        // O fantasma tenta aumentar a distância no eixo onde a diferença é maior
        if (std::abs(dx) > std::abs(dy)) {
            if (dx > 0 && podeAndar(x + 1, y, mapa)) nx = x + 1;  // Move para direita
            else if (dx < 0 && podeAndar(x - 1, y, mapa)) nx = x - 1; // Move para esquerda
            else if (dy > 0 && podeAndar(x, y + 1, mapa)) ny = y + 1; // Move para baixo
            else if (dy < 0 && podeAndar(x, y - 1, mapa)) ny = y - 1; // Move para cima
        } else {
            if (dy > 0 && podeAndar(x, y + 1, mapa)) ny = y + 1;    // Move para baixo
            else if (dy < 0 && podeAndar(x, y - 1, mapa)) ny = y - 1; // Move para cima
            else if (dx > 0 && podeAndar(x + 1, y, mapa)) nx = x + 1; // Move para direita
            else if (dx < 0 && podeAndar(x - 1, y, mapa)) nx = x - 1; // Move para esquerda
        }

        // Atualiza a posição do fantasma
        x = nx;
        y = ny;
    }

    // Retorna posição X atual
    int getX() const override { return x; }

    // Retorna posição Y atual
    int getY() const override { return y; }

    // Define posição do fantasma explicitamente
    void setPosition(int nx, int ny) override {
        x = nx;
        y = ny;
    }
};
