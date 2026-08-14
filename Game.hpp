#pragma once
#include <string>
#include <vector>
#include <chrono>
#include "Character.hpp"
#include "FemaleCharacter.hpp"
#include "RepliesManager.hpp"

// Состояния игры
enum class GameState {
    MainMenu,
    CharacterCreation,
    Simulation,
    Paused,
    Exit
};

// Время суток
enum class TimeOfDay {
    Morning,
    Day,
    Evening,
    Night
};

// Действия в симуляции
enum class Action {
    Idle,
    Talk,
    Caress,
    Kiss,
    Foreplay,
    VaginalSex,
    AnalSex,
    OralSex,
    Masturbate,
    Sleep,
    Eat,
    Work,
    Rest
};

struct GameEvent {
    std::string description;
    float arousal_change;
    float mood_change;
    float energy_change;
    bool is_sexual;
};

class Game {
private:
    GameState state = GameState::MainMenu;
    TimeOfDay time = TimeOfDay::Morning;
    int day = 1;
    int hour = 8;
    float game_speed = 1.0f;
    
    // Персонажи
    Character* male = nullptr;
    FemaleCharacter* female = nullptr;
    RepliesManager replies;
    
    // Текущее действие
    Action current_action = Action::Idle;
    float action_timer = 0.0f;
    bool is_action_active = false;
    
    // Статистика
    int total_interactions = 0;
    int total_orgasms = 0;
    float total_pleasure = 0.0f;
    
    // Таймеры
    std::chrono::system_clock::time_point last_update;
    
    // Приватные методы
    void processAction();
    void updateTime();
    void updateStats();
    void checkEvents();
    std::string getActionDescription(Action action) const;
    std::string getTimeString() const;
    
public:
    Game();
    ~Game();
    
    // Инициализация
    bool init();
    void shutdown();
    
    // Основной цикл
    void run();
    void update(float deltaTime);
    void render() const;
    
    // Управление
    void handleInput();
    void setAction(Action action);
    void togglePause();
    
    // Создание персонажей
    bool createCharacters();
    
    // Сохранение/Загрузка
    bool saveGame(const std::string& filename);
    bool loadGame(const std::string& filename);
    
    // Геттеры
    GameState getState() const { return state; }
    TimeOfDay getTimeOfDay() const { return time; }
    int getDay() const { return day; }
    int getHour() const { return hour; }
    const Character* getMale() const { return male; }
    const FemaleCharacter* getFemale() const { return female; }
};