class FantasmaSimples : public Fantasma {
    // Posição atual do fantasma no mapa
    int x, y;

    // Dimensões do mapa para validação de movimento
    int altura, largura;

    // Direção anterior do movimento para evitar voltar atrás imediatamente
    int dirAnteriorX = 0, dirAnteriorY = 0;

    // Método auxiliar que verifica se o fantasma pode andar na posição (nx, ny)
    bool podeAndar(int nx, int ny, const std::vector<std::string>& mapa) {
        // Verifica se está dentro dos limites do mapa
        if (nx < 0 || ny < 0 || nx >= largura || ny >= altura) return false;

        char c = mapa[ny][nx];  // Pega caractere na posição (nx, ny) do mapa

        // Retorna true se o espaço não é uma parede ou obstáculo
        return c != '#' && c != '=' && c != '|';
    }

public:
    // Construtor inicializa variáveis
    FantasmaSimples() : x(0), y(0), altura(0), largura(0) {}

    // Inicializa as dimensões do mapa
    void inicializar(const std::vector<std::string>& mapa_, int alt, int larg) override {
        altura = alt;
        largura = larg;
    }

    // Lógica simples de perseguição (movimento aleatório com restrição para não voltar atrás)
    void perseguir(int targetX, int targetY, const std::vector<std::string>& mapa) override {
        // Vetores para direções possíveis (cima, direita, baixo, esquerda)
        static const int dx[4] = {0, 1, 0, -1};
        static const int dy[4] = {-1, 0, 1, 0};

        // Tenta até 10 vezes achar um movimento válido
        for (int i = 0; i < 10; i++) {
            int dir = std::rand() % 4;          // Escolhe uma direção aleatória
            int nx = x + dx[dir];               // Calcula nova posição X
            int ny = y + dy[dir];               // Calcula nova posição Y

            // Ignora o movimento que voltaria para a posição anterior
            if (nx == x - dirAnteriorX && ny == y - dirAnteriorY) continue;

            // Se pode andar nessa nova posição, atualiza a posição e a direção anterior
            if (podeAndar(nx, ny, mapa)) {
                dirAnteriorX = nx - x;
                dirAnteriorY = ny - y;
                x = nx;
                y = ny;
                break;  // sai do loop após movimento válido
            }
        }
    }

    // Getters para posição atual
    int getX() const override { return x; }
    int getY() const override { return y; }

    // Define a posição do fantasma explicitamente
    void setPosition(int nx, int ny) override { x = nx; y = ny; }

    // Lógica para fugir do alvo, tenta aumentar distância do jogador
    void fugir(int targetX, int targetY, const std::vector<std::string>& mapa) override {
        int dx = x - targetX;  // Diferença horizontal invertida para fugir
        int dy = y - targetY;  // Diferença vertical invertida para fugir

        int nx = x;  // Nova posição candidata X
        int ny = y;  // Nova posição candidata Y

        // Tenta mover para a direção que aumenta mais a distância (priorizando maior diferença)
        if (std::abs(dx) > std::abs(dy)) {
            if (dx > 0 && podeAndar(x + 1, y, mapa)) nx = x + 1;   // Move para direita
            else if (dx < 0 && podeAndar(x - 1, y, mapa)) nx = x - 1; // Move para esquerda
            else if (dy > 0 && podeAndar(x, y + 1, mapa)) ny = y + 1; // Move para baixo
            else if (dy < 0 && podeAndar(x, y - 1, mapa)) ny = y - 1; // Move para cima
        } else {
            if (dy > 0 && podeAndar(x, y + 1, mapa)) ny = y + 1;     // Move para baixo
            else if (dy < 0 && podeAndar(x, y - 1, mapa)) ny = y - 1; // Move para cima
            else if (dx > 0 && podeAndar(x + 1, y, mapa)) nx = x + 1; // Move para direita
            else if (dx < 0 && podeAndar(x - 1, y, mapa)) nx = x - 1; // Move para esquerda
        }

        // Atualiza a posição do fantasma após tentar fugir
        x = nx;
        y = ny;
    }
};
