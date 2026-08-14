#pragma once
#include <string>
#include <map>
#include <vector>
#include <random>
#include "Enums.hpp"
#include "Constants.hpp"

// Структура для хранения реплик зоны
struct ZoneReplies {
    std::vector<std::string> undeveloped;
    std::vector<std::string> normal;
    std::vector<std::string> loves;
};

// Класс-менеджер реплик
class RepliesManager {
private:
    // Карта: возрастная группа -> карта зон -> реплики
    std::map<AgeGroup, std::map<FemaleZone, ZoneReplies>> replies;
    mutable std::mt19937 gen; // mutable позволяет изменять в const методах
    std::random_device rd;

public:
    RepliesManager() : gen(rd()) {}

    // Загрузка из JSON-файла
    bool loadFromFile(const std::string& filename);
    
    // Получение случайной реплики для зоны
    std::string getReply(
        AgeGroup ageGroup,
        FemaleZone zone,
        const std::string& state // "undeveloped", "normal", "loves"
    ) const;
    
    // Проверка наличия реплик для зоны
    bool hasReplies(AgeGroup ageGroup, FemaleZone zone) const;
};