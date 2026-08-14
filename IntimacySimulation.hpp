#pragma once
#include <string>
#include <vector>
#include "Character.hpp"
#include "FemaleCharacter.hpp"
#include "RepliesManager.hpp"

// Состояния симуляции
enum class IntimacyState {
    SelectPosition,     // Выбор позы
    PositionResponse,   // Ответ на позу
    SelectHole,         // Выбор отверстия/зоны
    Insertion,          // Ввод глубины
    Penetration,        // Проникновение
    SelectSpeed,        // Выбор скорости
    SelectDepth,        // Выбор глубины проникновения
    Action,             // Непосредственно действие
    Finish              // Итог
};

// Позы
enum class Position {
    Missionary,         // Миссионерская
    Doggy,              // Догги-стайл
    Cowgirl,            // Наездница
    Spoon,              // Ложки
    Standing,           // Стоя
    SixtyNine           // 69
};

// Отверстия/зоны для проникновения
enum class PenetrationZone {
    Vaginal,
    Anal,
    Oral,
    Clitoral,
    Perineal
};

// Результат проникновения
struct PenetrationResult {
    float max_depth_cm = 0.0f;         // Максимальная достигнутая глубина
    float penetration_depth_cm = 0.0f; // Текущая глубина
    float speed = 0.0f;                // Скорость (0-100)
    float pleasure = 0.0f;             // Удовольствие (0-100)
    float pain = 0.0f;                 // Боль (0-100)
    bool is_orgasm = false;            // Был ли оргазм
    std::string reaction;              // Реакция
    std::string zone_name;             // Название зоны
    bool is_complete = false;          // Завершено ли действие
};

class IntimacySimulation {
private:
    Character* male;
    FemaleCharacter* female;
    RepliesManager* replies;
    
    // Состояние
    IntimacyState state = IntimacyState::SelectPosition;
    Position current_position = Position::Missionary;
    PenetrationZone current_zone = PenetrationZone::Vaginal;
    
    // Параметры проникновения
    float target_depth_cm = 0.0f;      // Целевая глубина (вводит игрок)
    float current_depth_cm = 0.0f;     // Текущая глубина (растёт во время действия)
    float penetration_speed = 50.0f;   // Скорость (0-100)
    float action_progress = 0.0f;      // Прогресс действия (0-1)
    bool is_action_active = false;
    
    // Результат
    PenetrationResult final_result;
    
    // Вспомогательные методы
    std::string getPositionName(Position pos) const;
    std::string getZoneName(PenetrationZone zone) const;
    bool isZoneAvailable(PenetrationZone zone) const;
    float getMaxDepthForZone(PenetrationZone zone) const;
    float getPleasureMultiplier(PenetrationZone zone, float depth) const;
    float getPainMultiplier(PenetrationZone zone, float depth) const;
    std::string getReaction(float pleasure, float pain, PenetrationZone zone) const;
    void calculateFinalResult();

public:
    IntimacySimulation(Character* male_, FemaleCharacter* female_, RepliesManager* replies_);
    
    // Основные методы
    void start(); // <-- ДОБАВЛЯЕМ
    bool update(); // Возвращает true, если симуляция завершена
    void render() const;
    
    // Управление (вызываются из main)
    void selectPosition(int posIndex);
    void confirmPosition(bool accept); // true - согласиться, false - отказаться
    void selectHole(int holeIndex);
    void setTargetDepth(float depth);
    void setSpeed(float speed);
    void startAction();
    
    // Геттеры
    IntimacyState getState() const { return state; }
    const PenetrationResult& getResult() const { return final_result; }
    float getCurrentDepth() const { return current_depth_cm; }
    float getTargetDepth() const { return target_depth_cm; }
    
    // Проверка завершения
    bool isFinished() const { return state == IntimacyState::Finish; }
};