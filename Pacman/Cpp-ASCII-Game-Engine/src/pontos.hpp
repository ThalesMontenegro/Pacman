// Pontos.hpp
#pragma once

class Pontos {
    int valor;
public:
    Pontos(int v = 0) : valor(v) {}

    // Incremento pós-fixado (pontuacao++)
    Pontos operator++(int) {
        Pontos temp = *this;
        valor++;
        return temp;
    }

    // Divisão por int, retorna int
    int operator/(int divisor) const {
        return valor / divisor;
    }

    // Comparação == entre Pontos
    bool operator==(const Pontos& other) const {
        return valor == other.valor;
    }

    // Getter para pegar o valor interno
    int getValor() const {
        return valor;
    }
};
