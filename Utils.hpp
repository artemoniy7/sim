#pragma once
#include <string>
#include <random>
#include <chrono>

namespace Utils {
    // Генерация случайного числа с нормальным распределением
    inline float randomNormal(float mean, float stddev) {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::normal_distribution<float> dist(mean, stddev);
        return dist(gen);
    }
    
    // Генерация случайного числа в диапазоне
    inline float randomRange(float min, float max) {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_real_distribution<float> dist(min, max);
        return dist(gen);
    }
    
    // Текущее время в секундах
    inline long long currentTimeSeconds() {
        auto now = std::chrono::system_clock::now();
        auto duration = now.time_since_epoch();
        return std::chrono::duration_cast<std::chrono::seconds>(duration).count();
    }
    
    // Форматирование числа
    inline std::string formatFloat(float value) {
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "%.1f", value);
        return std::string(buffer);
    }
}