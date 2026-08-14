#pragma once
#include <string>
#include <map>
#include <vector>
#include "Enums.hpp"
#include "Constants.hpp"

// === ПАРАМЕТРЫ ЗОНЫ ===
struct ZoneParameters {
    float depth_start_cm = 0.0f;
    float depth_end_cm = 0.0f;
    float base_sensitivity = 50.0f;
    float current_sensitivity = 50.0f;
    float elasticity = 70.0f;
    float muscle_tone = 60.0f;
    float lubrication_need = 30.0f;
    bool is_penetrable = true;
    bool is_stretched = false;
    float current_diameter_cm = 2.5f;
    float max_diameter_cm = 5.0f;
    float pleasure_multiplier = 1.0f;
    float pain_threshold = 60.0f;
    float fatigue_rate = 0.5f;
    std::string sensation_desc;
};

// === ЖЕНСКИЕ ИНТИМНЫЕ СТАТЫ ===
struct FemaleIntimateStats {
    // Грудь
    BreastSize breast_size = BreastSize::Medium;
    float breast_volume = 500.0f;
    float nipple_length = 0.8f;
    float nipple_diameter = 0.6f;
    NippleState nipple_state = NippleState::Soft;
    float areola_diameter = 3.5f;
    
    // Наружные органы
    LabiaType labia_type = LabiaType::Medium;
    float labia_majora_length = 7.5f;
    float labia_minora_length = 4.0f;
    float clitoris_length = 1.2f;
    float clitoris_diameter = 0.4f;
    ClitorisState clitoris_state = ClitorisState::Retracted;
    
    // Влагалище
    float vaginal_depth = 10.5f;
    float vaginal_elasticity = 80.0f;
    float vaginal_tightness = 75.0f;
    VaginalLubrication lubrication = VaginalLubrication::SlightlyWet;
    float lubrication_amount = 2.0f;
    float vaginal_temp = 36.8f;
    
    // Шейка матки
    CervixPosition cervix_position = CervixPosition::Medium;
    float cervix_softness = 50.0f;
    float cervix_opening = 2.0f;
    
    // Цикл
    MenstrualPhase menstrual_phase = MenstrualPhase::Follicular;
    int cycle_day = 1;
    float estrogen_level = 50.0f;
    float progesterone_level = 20.0f;
    int fertility_chance = 5;
    bool is_pregnant = false;
    int pregnancy_week = 0;
    
    // Реакции
    float arousal = 0.0f;
    float libido = 70.0f;
    int orgasm_count = 0;
    float refractory_period = 5.0f;
    bool is_squirt_ready = false;
    
    // Опыт
    int sexual_partners_total = 0;
    int births_count = 0;
    float pelvic_floor_strength = 70.0f;
};

// === РЕЗУЛЬТАТ СТИМУЛЯЦИИ ===
struct StimulationResult {
    float pleasure = 0.0f;
    float pain = 0.0f;
    float arousal_delta = 0.0f;
    float lubrication_produced = 0.0f;
    bool is_orgasmic = false;
    std::string sensation;
    std::string vocalization;
};

// === ВОЗРАСТНЫЕ МОДИФИКАТОРЫ ===
struct AgeModifiers {
    float sensitivity_multiplier;
    float elasticity_multiplier;
    float tone_multiplier;
    float lubrication_multiplier;
    float arousal_speed_multiplier;
    float recovery_multiplier;
};

// === ВОЗРАСТНЫЕ ОГРАНИЧЕНИЯ ===
struct AgeRestrictions {
    bool can_penetrate_vaginal;
    bool can_penetrate_anal;
    bool can_penetrate_cervix;
    bool can_get_pregnant;
    bool needs_lubrication_extra;
    int max_penetration_depth_cm;
    std::string warning_message;
};

class FemaleCharacter {
private:
    std::string name;
    int age;
    FemaleIntimateStats intimacy;
    std::map<FemaleZone, ZoneParameters> zones;
    
    void initializeZones();
    void generateFemaleParams();
    FemaleZone getNextZone(FemaleZone current) const;
    float getCurrentLubrication(FemaleZone zone) const;
    std::string getVocalizationForZone(float pleasure, float pain, FemaleZone zone) const;
    float getCycleSensitivityModifier(FemaleZone zone) const;
    void triggerSquirt();
    void handleSpecialZoneLogic(FemaleZone zone, StimulationResult& result, float penetration_depth);

public:
    FemaleCharacter() = default;
    FemaleCharacter(const std::string& n, int a);
    
    // Геттеры
    const std::string& getName() const { return name; }
    int getAge() const { return age; }
    const FemaleIntimateStats& getIntimate() const { return intimacy; }
    const ZoneParameters& getZoneParams(FemaleZone zone) const;
    
    // Возрастные системы
    AgeModifiers getAgeModifiers() const;
    AgeRestrictions getAgeRestrictions() const;
    AgeGroup getAgeGroup() const { return ::getAgeGroup(age); }
    
    // Методы обновления
    void updateMenstrualCycle();
    void applyArousal(float delta);
    void triggerOrgasm();
    
    // ГЛАВНЫЙ МЕТОД СТИМУЛЯЦИИ
    StimulationResult stimulateZone(
        FemaleZone zone,
        float penetration_depth,
        float diameter,
        float speed,
        float duration,
        float lubrication_used
    );
    
    // Комбо-стимуляция
    StimulationResult stimulateMultiple(
        const std::vector<FemaleZone>& zones_list,
        float penetration_depth,
        float diameter,
        float speed,
        float duration,
        float lubrication_used
    );
    
    // Статистика
    std::string getStatsString() const;
    std::string getZonesInfo() const;
};