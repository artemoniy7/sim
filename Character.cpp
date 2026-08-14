#include "Character.hpp"
#include "Utils.hpp"
#include <iostream>
#include <random>
#include <algorithm>

Character::Character(const std::string& n, int a) 
    : name(n), age(a) {
    generateIntimateParams();
}

void Character::generateIntimateParams() {
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // Длина
    std::normal_distribution<float> length_dist(14.5f, 2.0f);
    intimate.penis_length = std::clamp(
        length_dist(gen), 
        Constants::MIN_PENIS_LENGTH, 
        Constants::MAX_PENIS_LENGTH
    );
    
    // Обхват
    std::normal_distribution<float> girth_dist(12.0f, 1.5f);
    intimate.penis_girth = std::clamp(
        girth_dist(gen),
        Constants::MIN_PENIS_GIRTH,
        Constants::MAX_PENIS_GIRTH
    );
    
    // Размер яичек
    std::uniform_real_distribution<float> test_dist(3.0f, 6.0f);
    intimate.testicles_size = test_dist(gen);
    
    // Либидо зависит от возраста
    if (age < 25) {
        intimate.libido = 70.0f + (rand() % 30);
    } else if (age < 40) {
        intimate.libido = 50.0f + (rand() % 40);
    } else {
        intimate.libido = 30.0f + (rand() % 40);
    }
    intimate.libido = std::clamp(intimate.libido, 0.0f, 100.0f);
}

void Character::setHealth(float value) {
    basic.health = std::clamp(value, 0.0f, 100.0f);
}

void Character::setEnergy(float value) {
    basic.energy = std::clamp(value, 0.0f, 100.0f);
}

void Character::setMood(float value) {
    basic.mood = std::clamp(value, 0.0f, 100.0f);
}

void Character::setHygiene(float value) {
    basic.hygiene = std::clamp(value, 0.0f, 100.0f);
}

void Character::changeArousal(float delta) {
    intimate.arousal = std::clamp(intimate.arousal + delta, 0.0f, 100.0f);
    updateErectionState();
}

void Character::changeLibido(float delta) {
    intimate.libido = std::clamp(intimate.libido + delta, 0.0f, 100.0f);
}

void Character::applyStaminaCost(float cost) {
    basic.energy = std::clamp(basic.energy - cost, 0.0f, 100.0f);
}

void Character::triggerOrgasm() {
    intimate.orgasm_count++;
    intimate.arousal = 20.0f;
    intimate.refractory_period = 10.0f + (rand() % 20);
    intimate.erection = ErectionType::Flaccid;
    applyStaminaCost(15.0f);
}

void Character::updateErectionState() {
    if (basic.health < 30.0f) {
        intimate.erection = ErectionType::Flaccid;
        return;
    }
    
    if (intimate.arousal < 10.0f) {
        intimate.erection = ErectionType::Flaccid;
    } else if (intimate.arousal < 40.0f) {
        intimate.erection = ErectionType::Semi;
    } else if (intimate.arousal < 85.0f) {
        intimate.erection = ErectionType::Full;
    } else {
        intimate.erection = ErectionType::Painful;
    }
}

std::string Character::getStatsString() const {
    std::string result = "=== " + name + " ===\n";
    result += "Возраст: " + std::to_string(age) + "\n";
    result += "Здоровье: " + std::to_string((int)basic.health) + "\n";
    result += "Энергия: " + std::to_string((int)basic.energy) + "\n";
    result += "Настроение: " + std::to_string((int)basic.mood) + "\n";
    result += "Гигиена: " + std::to_string((int)basic.hygiene) + "\n";
    result += "Либидо: " + std::to_string((int)intimate.libido) + "\n";
    result += "Возбуждение: " + std::to_string((int)intimate.arousal) + "\n";
    result += "Длина: " + Utils::formatFloat(intimate.penis_length) + " см\n";
    result += "Обхват: " + Utils::formatFloat(intimate.penis_girth) + " см\n";
    result += "Эрекция: " + std::to_string((int)intimate.erection) + "\n";
    result += "Оргазмов: " + std::to_string(intimate.orgasm_count) + "\n";
    return result;
}