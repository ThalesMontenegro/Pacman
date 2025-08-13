#pragma once
// Garante que o arquivo será incluído apenas uma vez para evitar redefinições.

#include "Fantasma.hpp"
// Inclui a definição da classe base Fantasma para herança.

#include <vector>
#include <string>
#include <cmath>
// Inclui bibliotecas para usar vetores, strings e funções matemáticas (abs).

// Classe que representa um fantasma "medroso", que foge se estiver muito perto do alvo.
class FantasmaMedroso : public Fantasma {
private:
    int x, y;             // Coordenadas atuais do fantasma no mapa
    int altura, largura;  // Dimensões do mapa, para validar movimentos
    int distanciaMinima;  // Distância mínima para começar a fugir (comportamento medroso)

public:
    // Construtor que inicializa as posições com zero e define a distância mínima para fugir
    FantasmaMedroso(int distanciaMinima) : x(0), y(0), altura(0), largura(0), distanciaMinima(distanciaMinima) {}

    // Inicializa o fantasma procurando a posição 'F' no mapa para posicioná-lo.
    void inicializar(const std::vector<std::string>& mapa, int altura, int largura) override {
        this->altura = altura;
        this->largura = largura;

        // Varre o mapa procurando o caractere 'F' que indica a posição inicial do fantasma
        for (int i = 0; i < altura; i++) {
            for (int j = 0; j < largura; j++) {
                if (mapa[i][j] == 'F') {
                    x = j;  // Coluna encontrada
                    y = i;  // Linha encontrada
                    return; // Para a busca após achar a posição inicial
                }
            }
        }
    }

    // Comportamento de perseguição: se estiver longe do alvo, move-se em direção a ele,
    // se estiver perto (distância menor ou igual a distanciaMinima), foge.
    void perseguir(int targetX, int targetY, const std::vector<std::string>& mapa) override {
        int dx = targetX - x;  // Diferença horizontal para o alvo
        int dy = targetY - y;  // Diferença vertical para o alvo
        int distancia = std::abs(dx) + std::abs(dy); // Distância Manhattan (soma dos deslocamentos absolutos)

        int newX = x;  // Nova posição candidata horizontal
        int newY = y;  // Nova posição candidata vertical

        if (distancia <= distanciaMinima) {
            // Se muito perto do alvo, foge:
            // Move-se no eixo onde a distância é maior para tentar aumentar distância
            if (std::abs(dx) > std::abs(dy)) {
                newX += (dx > 0) ? -1 : 1;  // Move no eixo X para longe do alvo
            } else {
                newY += (dy > 0) ? -1 : 1;  // Move no eixo Y para longe do alvo
            }
        } else {
            // Se longe, persegue o alvo:
            // Move-se no eixo onde a distância é maior para se aproximar
            if (std::abs(dx) > std::abs(dy)) {
                newX += (dx > 0) ? 1 : -1;  // Aproxima no eixo X
            } else {
                newY += (dy > 0) ? 1 : -1;  // Aproxima no eixo Y
            }
        }

        // Verifica se a nova posição está dentro dos limites do mapa
        if (newX >= 0 && newX < largura && newY >= 0 && newY < altura) {
            char c = mapa[newY][newX];
            // Verifica se o local não é parede ou obstáculo
            if (c != '#' && c != '=' && c != '|') {
                x = newX;  // Atualiza posição X
                y = newY;  // Atualiza posição Y
            }
        }
    }

    // Comportamento de fuga, foge do alvo sempre que chamado.
    void fugir(int targetX, int targetY, const std::vector<std::string>& mapa) override {
        int dx = x - targetX;  // Distância horizontal inversa (para fugir)
        int dy = y - targetY;  // Distância vertical inversa

        int newX = x;  // Nova posição candidata horizontal
        int newY = y;  // Nova posição candidata vertical

        // Move na direção que aumenta mais a distância, horizontalmente ou verticalmente
        if (std::abs(dx) > std::abs(dy)) {
            newX += (dx > 0) ? 1 : -1;
        } else {
            newY += (dy > 0) ? 1 : -1;
        }

        // Verifica se a nova posição é válida (não é parede e dentro do mapa)
        if (newX >= 0 && newX < largura && newY >= 0 && newY < altura) {
            char c = mapa[newY][newX];
            if (c != '#' && c != '=' && c != '|') {
                x = newX;  // Atualiza posição X
                y = newY;  // Atualiza posição Y
            }
        }
    }

    // Retorna a coordenada X atual do fantasma
    int getX() const override { return x; }

    // Retorna a coordenada Y atual do fantasma
    int getY() const override { return y; }

    // Define a posição do fantasma para coordenadas específicas (x, y)
    void setPosition(int x, int y) override {
        this->x = x;
        this->y = y;
    }
};
