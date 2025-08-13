#pragma once
// Garante que este arquivo header será incluído apenas uma vez em cada unidade de compilação,
// evitando redefinições e erros de compilação múltipla.

#include <vector>
#include <string>
// Inclui as bibliotecas padrão necessárias para usar vetores (std::vector) e strings (std::string).

// Declaração da classe abstrata base "Fantasma" que define a interface para todos os tipos de fantasmas.
class Fantasma {
public:
    virtual ~Fantasma() = default;
    // Destrutor virtual padrão.
    // Garante que o destrutor correto das classes derivadas será chamado quando um objeto
    // Fantasma for destruído via ponteiro base. Isso é essencial para evitar vazamentos de memória.

    virtual void inicializar(const std::vector<std::string>& mapa, int altura, int largura) = 0;
    // Método puro virtual que deve ser implementado nas classes derivadas.
    // Serve para inicializar o fantasma, informando o mapa do jogo e suas dimensões.
    // Parâmetros:
    // - mapa: uma matriz (vetor de strings) representando o labirinto/jogo,
    // - altura e largura: dimensões do mapa.

    virtual void perseguir(int targetX, int targetY, const std::vector<std::string>& mapa) = 0;
    // Método puro virtual que deve ser implementado nas classes derivadas.
    // Define o comportamento do fantasma quando ele tenta perseguir o jogador (ou outro alvo).
    // Parâmetros:
    // - targetX, targetY: coordenadas atuais do alvo a ser perseguido,
    // - mapa: estado atual do labirinto para evitar colisões.

    virtual int getX() const = 0;
    // Método puro virtual para retornar a coordenada X atual do fantasma.
    // Declaração const porque não modifica o estado do objeto.

    virtual int getY() const = 0;
    // Método puro virtual para retornar a coordenada Y atual do fantasma.
    // Também const.

    virtual void setPosition(int x, int y) = 0;
    // Método puro virtual para definir a posição do fantasma no mapa.
    // Usado para posicionar ou teleportar o fantasma em coordenadas específicas.

    virtual void fugir(int targetX, int targetY, const std::vector<std::string>& mapa) {
        // Método virtual com implementação padrão — pode ser sobrescrito nas classes derivadas.
        // Define o comportamento padrão para quando o fantasma deve fugir do alvo.
        // Parâmetros iguais ao método perseguir.
        // Implementação padrão vazia: ou não se move ou simplesmente tenta ir para trás do alvo.
        // Isso permite que nem todo fantasma precise implementar fugir, mas que a interface
        // tenha essa funcionalidade caso seja necessária.
    }
};
