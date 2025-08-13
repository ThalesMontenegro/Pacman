#pragma once
#include <iostream>
#include <chrono>
#include <thread>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

class GameEngine {
public:
    void Run() {
        Start();
        while (true) {
            float dt = 0.1f; // simulado
            GetInput();
            Update(dt);
            Draw();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

protected:
    virtual void Start() {}
    virtual void Update(float dt) {}
    virtual void Draw() {}

    void DrawChar(int x, int y, char c) {
        std::cout << "\033[" << y << ";" << x << "H" << c << std::flush;
    }

    void Clear() {
        std::cout << "\033[2J\033[1;1H";
    }

    bool GetKey(char k) {
        return keys[k];
    }

    void GetInput() {
        for (int i = 0; i < 256; i++) keys[i] = false;
        int ch = GetCharNonBlocking();
        if (ch != -1) keys[ch] = true;
    }

private:
    bool keys[256] = {false};

    int GetCharNonBlocking() {
        struct termios oldt, newt;
        int ch;
        int oldf;
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
        fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
        ch = getchar();
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return ch != EOF ? ch : -1;
    }
};
