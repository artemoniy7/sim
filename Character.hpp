#pragma once
#include <string>
#include <vector>
#include "Enums.hpp"
#include "Constants.hpp"

struct BasicStats {
    float health = 100.0f;
    float energy = 100.0f;
    int money = 500;
    float hygiene = 80.0f;
    float mood = 70.0f;
};

struct IntimateStats {
    // Физические размеры
    float penis_length = 14.5f;
    float penis_girth = 12.0f;
    float testicles_size = 4.0f;
    
    // Физиологические
    float libido = 70.0f;
    float arousal = 0.0f;
    float refractory_period = 20.0f;
    
    ErectionType erection = ErectionType::Flaccid;
    StaminaLevel stamina = StaminaLevel::Medium;
    int experience = 0;
    int orgasm_count = 0;
};

class Character {
private:
    std::string name;
    int age;
    BasicStats basic;
    IntimateStats intimate;
    
    void generateIntimateParams();

public:
    Character() = default;
    Character(const std::string& n, int a);
    
    // Геттеры
    const std::string& getName() const { return name; }
    int getAge() const { return age; }
    const BasicStats& getBasic() const { return basic; }
    const IntimateStats& getIntimate() const { return intimate; }
    
    // Сеттеры с проверкой
    void setHealth(float value);
    void setEnergy(float value);
    void setMood(float value);
    void setHygiene(float value);
    
    // Методы изменения состояния
    void changeArousal(float delta);
    void changeLibido(float delta);
    void applyStaminaCost(float cost);
    void triggerOrgasm();
    void updateErectionState();
    
    // Статистика
    std::string getStatsString() const;
};