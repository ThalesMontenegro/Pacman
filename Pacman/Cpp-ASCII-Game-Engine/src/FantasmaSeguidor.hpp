#pragma once
#include "Fantasma.hpp"
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cmath>

class Fantasmaquesegue : public Fantasma {
private:
    int x, y;
    int altura, largura;
    int movimentos = 0;
    bool seguindo = false;

public:
    Fantasmaquesegue() : x(0), y(0), altura(0), largura(0), movimentos(0), seguindo(false) {
        std::srand((unsigned)std::time(nullptr));
    }

    void inicializar(const std::vector<std::string>& mapa, int altura, int largura) override {
        this->altura = altura;
        this->largura = largura;
        x = largura / 2;
        y = altura / 2;
        movimentos = 0;
        seguindo = false;
    }

    bool podeAndar(int nx, int ny, const std::vector<std::string>& mapa) {
        if (nx < 0 || ny < 0 || nx >= largura || ny >= altura) return false;
        char c = mapa[ny][nx];
        return (c != '#' && c != '=' && c != '|');
    }

    void perseguir(int targetX, int targetY, const std::vector<std::string>& mapa) override {
        movimentos++;
        if (movimentos >= 40) {
            seguindo = true;
        }

        if (seguindo) {
            int dx = targetX - x;
            int dy = targetY - y;

            if (std::abs(dx) > std::abs(dy)) {
                if (dx > 0 && podeAndar(x + 1, y, mapa)) x++;
                else if (dx < 0 && podeAndar(x - 1, y, mapa)) x--;
                else if (dy > 0 && podeAndar(x, y + 1, mapa)) y++;
                else if (dy < 0 && podeAndar(x, y - 1, mapa)) y--;
            } else {
                if (dy > 0 && podeAndar(x, y + 1, mapa)) y++;
                else if (dy < 0 && podeAndar(x, y - 1, mapa)) y--;
                else if (dx > 0 && podeAndar(x + 1, y, mapa)) x++;
                else if (dx < 0 && podeAndar(x - 1, y, mapa)) x--;
            }
        } else {
            static const int dxs[4] = {0, 1, 0, -1};
            static const int dys[4] = {-1, 0, 1, 0};
            int dir = std::rand() % 4;
            int novoX = x + dxs[dir];
            int novoY = y + dys[dir];
            if (podeAndar(novoX, novoY, mapa)) {
                x = novoX;
                y = novoY;
            }
        }
    }

    int getX() const override { return x; }
    int getY() const override { return y; }
    void setPosition(int x, int y) override {
        this->x = x;
        this->y = y;
    }
    
    void fugir(int targetX, int targetY, const std::vector<std::string>& mapa) override {
    int dx = x - targetX;
    int dy = y - targetY;

    int nx = x;
    int ny = y;

    if (std::abs(dx) > std::abs(dy)) {
        if (dx > 0 && podeAndar(x + 1, y, mapa)) nx = x + 1;
        else if (dx < 0 && podeAndar(x - 1, y, mapa)) nx = x - 1;
        else if (dy > 0 && podeAndar(x, y + 1, mapa)) ny = y + 1;
        else if (dy < 0 && podeAndar(x, y - 1, mapa)) ny = y - 1;
    } else {
        if (dy > 0 && podeAndar(x, y + 1, mapa)) ny = y + 1;
        else if (dy < 0 && podeAndar(x, y - 1, mapa)) ny = y - 1;
        else if (dx > 0 && podeAndar(x + 1, y, mapa)) nx = x + 1;
        else if (dx < 0 && podeAndar(x - 1, y, mapa)) nx = x - 1;
    }

    x = nx;
    y = ny;
}

};
