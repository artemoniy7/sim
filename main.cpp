#include <iostream>
#include <vector>
#include <iomanip>
#include <thread>
#include <chrono>
#include "Game.hpp"
#include "Utils.hpp"

// Для Windows
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

int main() {
    // Для Windows - поддержка UTF-8
    #ifdef _WIN32
        SetConsoleCP(65001);
        SetConsoleOutputCP(65001);
    #endif
    
    srand(time(nullptr));
    
    Game game;
    
    if (!game.init()) {
        std::cerr << "❌ Ошибка инициализации игры!\n";
        return 1;
    }
    
    game.run();
    
    std::cout << "\n👋 До свидания!\n";
    return 0;
}