#include <iostream>
#include <vector>
#include <iomanip>
#include <thread>
#include <chrono>
#include <limits>
#include <string>
#include "Character.hpp"
#include "FemaleCharacter.hpp"
#include "RepliesManager.hpp"
#include "IntimacySimulation.hpp"
#include "Utils.hpp"

// Для Windows
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void waitForEnter() {
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

int getIntInput(int min, int max) {
    int input;
    while (true) {
        cin >> input;
        if (cin.fail() || input < min || input > max) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "❌ Неверный ввод! Введите число от " << min << " до " << max << ": ";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return input;
        }
    }
}

float getFloatInput(float min, float max) {
    float input;
    while (true) {
        cin >> input;
        if (cin.fail() || input < min || input > max) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "❌ Неверный ввод! Введите число от " << min << " до " << max << ": ";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return input;
        }
    }
}

int main() {
    // Для Windows - поддержка UTF-8
    #ifdef _WIN32
        SetConsoleCP(65001);
        SetConsoleOutputCP(65001);
    #endif
    
    srand(time(nullptr));
    
    clearScreen();
    
    cout << "========================================\n";
    cout << "   СИМУЛЯТОР ИНТИМА v0.3\n";
    cout << "========================================\n\n";
    
    // === СОЗДАНИЕ ПЕРСОНАЖЕЙ ===
    string name;
    int age;
    
    cout << "Создание мужского персонажа:\n";
    cout << "Введите имя: ";
    getline(cin, name);
    if (name.empty()) name = "Алексей";
    
    cout << "Введите возраст (18-60): ";
    age = getIntInput(18, 60);
    
    Character male(name, age);
    cout << "✅ Мужской персонаж создан!\n";
    
    string fname;
    int fage;
    
    cout << "\nСоздание женского персонажа:\n";
    cout << "Введите имя: ";
    getline(cin, fname);
    if (fname.empty()) fname = "Анна";
    
    cout << "Введите возраст (12-50): ";
    fage = getIntInput(12, 50);
    
    FemaleCharacter female(fname, fage);
    cout << "✅ Женский персонаж создан!\n";
    
    // Немного базового возбуждения
    female.applyArousal(30.0f);
    male.changeArousal(30.0f);
    
    // === ИНИЦИАЛИЗАЦИЯ РЕПЛИК ===
    RepliesManager replies;
    replies.loadFromFile("replies.json");
    
    // === ЗАПУСК СИМУЛЯЦИИ ===
    cout << "\nЗапуск интимной симуляции...\n";
    IntimacySimulation sim(&male, &female, &replies);
    sim.start();
    
    // Основной цикл
    bool exit_sim = false;
    
    while (!exit_sim) {
        // Проверяем завершение
        if (sim.isFinished()) {
            sim.render();
            cout << "\nНажмите Enter для выхода...";
            cin.get();
            exit_sim = true;
            break;
        }
        
        sim.render();
        
        // Обработка ввода в зависимости от состояния
        IntimacyState state = sim.getState();
        
        switch(state) {
            case IntimacyState::SelectPosition: {
                cout << "> ";
                int choice = getIntInput(1, 6);
                sim.selectPosition(choice);
                break;
            }
            
            case IntimacyState::PositionResponse: {
                cout << "> ";
                int choice = getIntInput(1, 2);
                sim.confirmPosition(choice == 1);
                break;
            }
            
            case IntimacyState::SelectHole: {
                cout << "> ";
                int choice = getIntInput(1, 5);
                sim.selectHole(choice);
                break;
            }
            
            case IntimacyState::Insertion: {
                cout << "> ";
                float depth = getFloatInput(0.0f, 15.0f);
                sim.setTargetDepth(depth);
                break;
            }
            
            case IntimacyState::Penetration: {
                waitForEnter();
                // Переход к выбору глубины проникновения
                sim.setTargetDepth(sim.getTargetDepth() > 0 ? sim.getTargetDepth() : 5.0f);
                break;
            }
            
            case IntimacyState::SelectSpeed: {
                cout << "> ";
                int choice = getIntInput(1, 5);
                float speed_values[] = {10, 25, 50, 75, 95};
                sim.setSpeed(speed_values[choice - 1]);
                break;
            }
            
            case IntimacyState::SelectDepth: {
                cout << "> ";
                int choice = getIntInput(1, 5);
                float max_depth = sim.getTargetDepth() > 0 ? sim.getTargetDepth() : 10.0f;
                float depths[] = {max_depth * 0.3f, max_depth * 0.6f, max_depth * 0.9f, max_depth, 0};
                
                if (choice == 5) {
                    cout << "Введите свою глубину (0-" << (int)max_depth << " см): ";
                    float depth = getFloatInput(0, max_depth);
                    sim.setTargetDepth(depth);
                } else {
                    sim.setTargetDepth(depths[choice - 1]);
                }
                sim.startAction();
                break;
            }
            
            case IntimacyState::Action: {
                // Автоматическое обновление
                sim.update();
                // Небольшая задержка для анимации
                this_thread::sleep_for(chrono::milliseconds(150));
                break;
            }
            
            case IntimacyState::Finish: {
                // Обработка финиша (уже обработана выше)
                break;
            }
            
            default:
                break;
        }
    }
    
    cout << "\n👋 До свидания!\n";
    return 0;
}