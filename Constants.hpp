#pragma once
#include <string>
#include <map>
#include "Enums.hpp"

namespace Constants {
    // === МИНИМАЛЬНЫЕ/МАКСИМАЛЬНЫЕ ЗНАЧЕНИЯ ===
    constexpr float MIN_HEALTH = 0.0f;
    constexpr float MAX_HEALTH = 100.0f;
    constexpr float MIN_ENERGY = 0.0f;
    constexpr float MAX_ENERGY = 100.0f;
    constexpr float MIN_MOOD = 0.0f;
    constexpr float MAX_MOOD = 100.0f;
    constexpr float MIN_HYGIENE = 0.0f;
    constexpr float MAX_HYGIENE = 100.0f;
    constexpr float MIN_LIBIDO = 0.0f;
    constexpr float MAX_LIBIDO = 100.0f;
    constexpr float MIN_AROUSAL = 0.0f;
    constexpr float MAX_AROUSAL = 100.0f;
    
    // === РАЗМЕРЫ (В СМ) ===
    constexpr float MIN_PENIS_LENGTH = 8.0f;
    constexpr float MAX_PENIS_LENGTH = 22.0f;
    constexpr float AVG_PENIS_LENGTH = 14.0f;
    
    constexpr float MIN_PENIS_GIRTH = 9.0f;
    constexpr float MAX_PENIS_GIRTH = 16.0f;
    constexpr float AVG_PENIS_GIRTH = 12.0f;
    
    // === ЖЕНСКИЕ ПАРАМЕТРЫ ===
    constexpr float MIN_VAGINAL_DEPTH = 6.5f;
    constexpr float MAX_VAGINAL_DEPTH = 14.0f;
    constexpr float AVG_VAGINAL_DEPTH = 10.5f;
    
    constexpr float MIN_BREAST_VOLUME = 50.0f;
    constexpr float MAX_BREAST_VOLUME = 1500.0f;
    
    constexpr int CYCLE_LENGTH = 28;
}