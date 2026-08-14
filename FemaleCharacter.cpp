#include "FemaleCharacter.hpp"
#include <iostream>
#include <random>
#include <algorithm>
#include "Utils.hpp"

// === КОНСТРУКТОР ===
FemaleCharacter::FemaleCharacter(const std::string& n, int a) 
    : name(n), age(a) {
    generateFemaleParams();
    initializeZones();
    updateMenstrualCycle();
}

// === ИНИЦИАЛИЗАЦИЯ ЗОН ===
void FemaleCharacter::initializeZones() {
    AgeGroup group = getAgeGroup();
    
    // Расчёт глубины влагалища в зависимости от возраста
    float depth_entrance, depth_middle, depth_deep, depth_fornix;
    
    switch(group) {
        case AgeGroup::Child:
            depth_entrance = 2.0f; depth_middle = 4.5f; 
            depth_deep = 7.0f; depth_fornix = 8.5f;
            break;
        case AgeGroup::Teen:
            depth_entrance = 2.2f; depth_middle = 5.0f;
            depth_deep = 8.0f; depth_fornix = 9.5f;
            break;
        case AgeGroup::YoungAdult:
            depth_entrance = 2.5f; depth_middle = 5.5f;
            depth_deep = 9.0f; depth_fornix = 10.5f;
            break;
        case AgeGroup::Adult:
            depth_entrance = 2.5f; depth_middle = 6.0f;
            depth_deep = 9.5f; depth_fornix = 11.0f;
            break;
        case AgeGroup::Mature:
            depth_entrance = 2.5f; depth_middle = 6.0f;
            depth_deep = 10.0f; depth_fornix = 11.5f;
            break;
        case AgeGroup::Senior:
            depth_entrance = 2.0f; depth_middle = 5.5f;
            depth_deep = 9.0f; depth_fornix = 10.5f;
            break;
        default:
            depth_entrance = 2.5f; depth_middle = 5.5f;
            depth_deep = 9.0f; depth_fornix = 10.5f;
            break;
    }
    
    // === ВЛАГАЛИЩЕ ===
    zones[FemaleZone::VaginalEntrance] = {
        0.0f, depth_entrance, 80.0f, 80.0f, 60.0f, 80.0f, 30.0f,
        true, false, 2.5f, 5.5f, 1.5f, 50.0f, 0.3f,
        "Вход во влагалище (эластичные кольца)"
    };
    
    zones[FemaleZone::VaginalMiddle] = {
        depth_entrance, depth_middle, 60.0f, 60.0f, 70.0f, 70.0f, 40.0f,
        true, false, 3.0f, 6.0f, 1.2f, 55.0f, 0.4f,
        "Средняя часть (гладкая, с мышечными кольцами)"
    };
    
    zones[FemaleZone::VaginalDeep] = {
        depth_middle, depth_deep, 50.0f, 50.0f, 50.0f, 50.0f, 50.0f,
        true, false, 2.8f, 5.0f, 0.9f, 60.0f, 0.5f,
        "Глубокая часть (чувствительная к глубине)"
    };
    
    zones[FemaleZone::VaginalFornix] = {
        depth_deep, depth_fornix, 70.0f, 70.0f, 40.0f, 40.0f, 60.0f,
        true, false, 3.5f, 7.0f, 1.4f, 40.0f, 0.3f,
        "Свод влагалища (эластичное расширение)"
    };
    
    // === ШЕЙКА И МАТКА ===
    zones[FemaleZone::Cervix] = {
        depth_fornix - 0.5f, depth_fornix + 0.5f, 40.0f, 40.0f, 20.0f, 60.0f, 80.0f,
        false, false, 1.5f, 2.5f, 0.5f, 30.0f, 1.0f,
        "Шейка матки (требует сильного возбуждения)"
    };
    
    zones[FemaleZone::Uterus] = {
        depth_fornix + 0.5f, depth_fornix + 5.0f, 20.0f, 20.0f, 10.0f, 20.0f, 90.0f,
        false, false, 4.0f, 10.0f, 0.2f, 20.0f, 0.8f,
        "Полость матки (ТОЛЬКО при беременности)"
    };
    
    // === G-СПОТ ===
    zones[FemaleZone::GSpot] = {
        3.0f, 5.0f, 90.0f, 90.0f, 30.0f, 20.0f, 20.0f,
        true, false, 1.0f, 1.5f, 2.0f, 40.0f, 0.6f,
        "G-точка (шероховатая зона на передней стенке)"
    };
    
    // === УРЕТРА ===
    zones[FemaleZone::UrethralOpening] = {
        0.5f, 1.5f, 85.0f, 85.0f, 10.0f, 30.0f, 10.0f,
        false, false, 0.6f, 1.0f, 1.8f, 50.0f, 0.2f,
        "Наружное отверстие уретры"
    };
    
    zones[FemaleZone::UrethralInternal] = {
        1.5f, 4.0f, 60.0f, 60.0f, 30.0f, 50.0f, 20.0f,
        false, false, 0.8f, 1.2f, 0.8f, 60.0f, 0.4f,
        "Внутренняя уретра (скинова железа)"
    };
    
    // === АНАЛЬНЫЕ ЗОНЫ (с возрастной корректировкой) ===
    float anal_elasticity, anal_tone;
    switch(group) {
        case AgeGroup::Child:
            anal_elasticity = 40.0f; anal_tone = 95.0f; break;
        case AgeGroup::Teen:
            anal_elasticity = 50.0f; anal_tone = 90.0f; break;
        case AgeGroup::YoungAdult:
            anal_elasticity = 60.0f; anal_tone = 85.0f; break;
        case AgeGroup::Adult:
            anal_elasticity = 65.0f; anal_tone = 75.0f; break;
        case AgeGroup::Mature:
            anal_elasticity = 60.0f; anal_tone = 65.0f; break;
        case AgeGroup::Senior:
            anal_elasticity = 50.0f; anal_tone = 55.0f; break;
        default:
            anal_elasticity = 60.0f; anal_tone = 80.0f; break;
    }
    
    zones[FemaleZone::AnalSphincter] = {
        0.0f, 1.5f, 85.0f, 85.0f, anal_elasticity - 10.0f, anal_tone, 50.0f,
        true, false, 2.0f, 6.0f, 0.8f, 25.0f, 0.6f,
        "Наружный сфинктер ануса"
    };
    
    zones[FemaleZone::AnalCanal] = {
        1.5f, 4.0f, 70.0f, 70.0f, anal_elasticity, anal_tone * 0.8f, 40.0f,
        true, false, 2.5f, 6.5f, 0.9f, 30.0f, 0.5f,
        "Анальный канал"
    };
    
    zones[FemaleZone::AnalAmpulla] = {
        4.0f, 8.0f, 50.0f, 50.0f, anal_elasticity + 10.0f, anal_tone * 0.6f, 30.0f,
        true, false, 3.5f, 8.0f, 0.7f, 40.0f, 0.4f,
        "Ампула прямой кишки"
    };
    
    zones[FemaleZone::AnalRectum] = {
        8.0f, 12.0f, 40.0f, 40.0f, anal_elasticity + 15.0f, anal_tone * 0.5f, 20.0f,
        true, false, 4.0f, 9.0f, 0.6f, 50.0f, 0.3f,
        "Прямая кишка"
    };
    
    zones[FemaleZone::AnalSigmoid] = {
        12.0f, 18.0f, 30.0f, 30.0f, anal_elasticity + 20.0f, anal_tone * 0.4f, 10.0f,
        true, false, 4.5f, 10.0f, 0.4f, 60.0f, 0.2f,
        "Сигмовидная кишка"
    };
    
    zones[FemaleZone::AnalSplenicFlexure] = {
        18.0f, 25.0f, 20.0f, 20.0f, anal_elasticity + 10.0f, anal_tone * 0.3f, 5.0f,
        true, false, 5.0f, 12.0f, 0.2f, 80.0f, 0.1f,
        "Селезёночный изгиб"
    };
    
    // === НОВЫЕ ЭРОГЕННЫЕ ЗОНЫ ===
    zones[FemaleZone::PerinealBody] = {
        0.0f, 0.5f, 75.0f, 75.0f, 30.0f, 60.0f, 20.0f,
        true, false, 1.0f, 2.0f, 1.2f, 40.0f, 0.3f,
        "Промежность"
    };
    
    zones[FemaleZone::VestibularBulbs] = {
        0.5f, 2.0f, 80.0f, 80.0f, 50.0f, 40.0f, 30.0f,
        true, false, 3.0f, 5.0f, 1.6f, 35.0f, 0.4f,
        "Луковицы преддверия"
    };
    
    zones[FemaleZone::PosteriorFornix] = {
        depth_deep - 0.5f, depth_fornix, 75.0f, 75.0f, 50.0f, 30.0f, 50.0f,
        true, false, 4.0f, 8.0f, 1.5f, 35.0f, 0.3f,
        "Задний свод"
    };
    
    zones[FemaleZone::AnteriorFornix] = {
        depth_deep - 1.0f, depth_fornix - 0.5f, 85.0f, 85.0f, 40.0f, 30.0f, 40.0f,
        true, false, 3.0f, 6.0f, 1.8f, 30.0f, 0.3f,
        "Передний свод (A-точка)"
    };
    
    zones[FemaleZone::RectouterinePouch] = {
        depth_fornix, depth_fornix + 2.0f, 50.0f, 50.0f, 30.0f, 20.0f, 60.0f,
        false, false, 3.0f, 5.0f, 0.6f, 50.0f, 0.2f,
        "Дугласово пространство"
    };
    
    // === ТОЧКИ НА ТЕЛЕ ===
    zones[FemaleZone::Ears] = {
        0.0f, 0.0f, 60.0f, 60.0f, 10.0f, 0.0f, 0.0f,
        true, false, 0.0f, 0.0f, 1.0f, 40.0f, 0.5f,
        "Мочки ушей"
    };
    
    zones[FemaleZone::Neck] = {
        0.0f, 0.0f, 65.0f, 65.0f, 20.0f, 0.0f, 0.0f,
        true, false, 0.0f, 0.0f, 1.1f, 35.0f, 0.4f,
        "Шея"
    };
    
    zones[FemaleZone::Breasts] = {
        0.0f, 0.0f, 70.0f, 70.0f, 30.0f, 10.0f, 0.0f,
        true, false, 0.0f, 0.0f, 1.3f, 30.0f, 0.5f,
        "Грудь"
    };
    
    zones[FemaleZone::Nipples] = {
        0.0f, 0.0f, 85.0f, 85.0f, 20.0f, 5.0f, 0.0f,
        true, false, 0.0f, 0.0f, 1.6f, 25.0f, 0.4f,
        "Соски"
    };
    
    zones[FemaleZone::InnerThighs] = {
        0.0f, 0.0f, 55.0f, 55.0f, 20.0f, 10.0f, 0.0f,
        true, false, 0.0f, 0.0f, 0.8f, 40.0f, 0.3f,
        "Внутренняя сторона бёдер"
    };
    
    zones[FemaleZone::LowerBack] = {
        0.0f, 0.0f, 50.0f, 50.0f, 10.0f, 0.0f, 0.0f,
        true, false, 0.0f, 0.0f, 0.7f, 45.0f, 0.4f,
        "Поясница"
    };
    
    zones[FemaleZone::Navel] = {
        0.0f, 0.0f, 45.0f, 45.0f, 10.0f, 0.0f, 0.0f,
        true, false, 0.0f, 0.0f, 0.6f, 50.0f, 0.3f,
        "Пупок"
    };
    
    zones[FemaleZone::Tailbone] = {
        0.0f, 0.0f, 40.0f, 40.0f, 10.0f, 0.0f, 0.0f,
        true, false, 0.0f, 0.0f, 0.5f, 55.0f, 0.3f,
        "Копчик"
    };
    
    // Применяем возрастные модификаторы чувствительности
    auto modifiers = getAgeModifiers();
    for (auto& [zone, params] : zones) {
        params.base_sensitivity *= modifiers.sensitivity_multiplier;
        params.current_sensitivity *= modifiers.sensitivity_multiplier;
    }
}

// === ГЕНЕРАЦИЯ ПАРАМЕТРОВ ===
void FemaleCharacter::generateFemaleParams() {
    std::random_device rd;
    std::mt19937 gen(rd());
    AgeGroup group = getAgeGroup();
    
    // === 1. ГРУДЬ ===
    switch(group) {
        case AgeGroup::Child:
            intimacy.breast_size = BreastSize::Flat;
            intimacy.breast_volume = 50 + (rand() % 80);
            intimacy.nipple_length = 0.3f + (rand() % 20) / 100.0f;
            intimacy.nipple_diameter = 0.3f + (rand() % 20) / 100.0f;
            intimacy.areola_diameter = 2.0f + (rand() % 20) / 10.0f;
            break;
        case AgeGroup::Teen:
            intimacy.breast_size = BreastSize::Small;
            intimacy.breast_volume = 150 + (rand() % 150);
            intimacy.nipple_length = 0.5f + (rand() % 30) / 100.0f;
            intimacy.nipple_diameter = 0.4f + (rand() % 20) / 100.0f;
            intimacy.areola_diameter = 3.0f + (rand() % 30) / 10.0f;
            break;
        case AgeGroup::YoungAdult:
            intimacy.breast_size = BreastSize::Medium;
            intimacy.breast_volume = 300 + (rand() % 250);
            intimacy.nipple_length = 0.7f + (rand() % 40) / 100.0f;
            intimacy.nipple_diameter = 0.5f + (rand() % 30) / 100.0f;
            intimacy.areola_diameter = 3.5f + (rand() % 30) / 10.0f;
            break;
        case AgeGroup::Adult:
            intimacy.breast_size = BreastSize::Large;
            intimacy.breast_volume = 450 + (rand() % 350);
            intimacy.nipple_length = 0.8f + (rand() % 40) / 100.0f;
            intimacy.nipple_diameter = 0.6f + (rand() % 30) / 100.0f;
            intimacy.areola_diameter = 4.0f + (rand() % 30) / 10.0f;
            break;
        case AgeGroup::Mature:
            intimacy.breast_size = BreastSize::Large;
            intimacy.breast_volume = 400 + (rand() % 300);
            intimacy.nipple_length = 0.9f + (rand() % 40) / 100.0f;
            intimacy.nipple_diameter = 0.7f + (rand() % 30) / 100.0f;
            intimacy.areola_diameter = 4.5f + (rand() % 30) / 10.0f;
            break;
        case AgeGroup::Senior:
            intimacy.breast_size = BreastSize::Medium;
            intimacy.breast_volume = 250 + (rand() % 200);
            intimacy.nipple_length = 0.8f + (rand() % 40) / 100.0f;
            intimacy.nipple_diameter = 0.7f + (rand() % 30) / 100.0f;
            intimacy.areola_diameter = 4.0f + (rand() % 30) / 10.0f;
            break;
    }
    
    // === 2. ПОЛОВЫЕ ГУБЫ ===
    switch(group) {
        case AgeGroup::Child:
            intimacy.labia_type = LabiaType::Small;
            intimacy.labia_majora_length = 4.0f + (rand() % 20) / 10.0f;
            intimacy.labia_minora_length = 1.5f + (rand() % 20) / 10.0f;
            break;
        case AgeGroup::Teen:
            intimacy.labia_type = LabiaType::Small;
            intimacy.labia_majora_length = 5.0f + (rand() % 30) / 10.0f;
            intimacy.labia_minora_length = 2.0f + (rand() % 30) / 10.0f;
            break;
        case AgeGroup::YoungAdult:
            intimacy.labia_type = LabiaType::Medium;
            intimacy.labia_majora_length = 6.0f + (rand() % 30) / 10.0f;
            intimacy.labia_minora_length = 2.5f + (rand() % 40) / 10.0f;
            break;
        case AgeGroup::Adult:
            intimacy.labia_type = LabiaType::Medium;
            intimacy.labia_majora_length = 6.5f + (rand() % 30) / 10.0f;
            intimacy.labia_minora_length = 3.0f + (rand() % 40) / 10.0f;
            break;
        case AgeGroup::Mature:
            intimacy.labia_type = LabiaType::Large;
            intimacy.labia_majora_length = 7.0f + (rand() % 30) / 10.0f;
            intimacy.labia_minora_length = 3.5f + (rand() % 40) / 10.0f;
            break;
        case AgeGroup::Senior:
            intimacy.labia_type = LabiaType::Large;
            intimacy.labia_majora_length = 7.5f + (rand() % 30) / 10.0f;
            intimacy.labia_minora_length = 3.0f + (rand() % 40) / 10.0f;
            break;
    }
    
    // === 3. КЛИТОР ===
    switch(group) {
        case AgeGroup::Child:
            intimacy.clitoris_length = 0.5f + (rand() % 20) / 100.0f;
            intimacy.clitoris_diameter = 0.2f + (rand() % 10) / 100.0f;
            break;
        case AgeGroup::Teen:
            intimacy.clitoris_length = 0.8f + (rand() % 30) / 100.0f;
            intimacy.clitoris_diameter = 0.3f + (rand() % 10) / 100.0f;
            break;
        case AgeGroup::YoungAdult:
            intimacy.clitoris_length = 1.0f + (rand() % 40) / 100.0f;
            intimacy.clitoris_diameter = 0.35f + (rand() % 15) / 100.0f;
            break;
        case AgeGroup::Adult:
            intimacy.clitoris_length = 1.1f + (rand() % 40) / 100.0f;
            intimacy.clitoris_diameter = 0.4f + (rand() % 15) / 100.0f;
            break;
        case AgeGroup::Mature:
            intimacy.clitoris_length = 1.2f + (rand() % 40) / 100.0f;
            intimacy.clitoris_diameter = 0.4f + (rand() % 15) / 100.0f;
            break;
        case AgeGroup::Senior:
            intimacy.clitoris_length = 1.0f + (rand() % 30) / 100.0f;
            intimacy.clitoris_diameter = 0.35f + (rand() % 15) / 100.0f;
            break;
    }
    
    // === 4. ВЛАГАЛИЩЕ ===
    float base_depth, base_elasticity, base_tightness;
    
    switch(group) {
        case AgeGroup::Child:
            base_depth = 6.5f + (rand() % 30) / 10.0f;
            base_elasticity = 80.0f + (rand() % 15);
            base_tightness = 85.0f + (rand() % 10);
            break;
        case AgeGroup::Teen:
            base_depth = 7.5f + (rand() % 40) / 10.0f;
            base_elasticity = 75.0f + (rand() % 20);
            base_tightness = 75.0f + (rand() % 20);
            break;
        case AgeGroup::YoungAdult:
            base_depth = 8.5f + (rand() % 40) / 10.0f;
            base_elasticity = 70.0f + (rand() % 25);
            base_tightness = 65.0f + (rand() % 25);
            break;
        case AgeGroup::Adult:
            base_depth = 9.0f + (rand() % 40) / 10.0f;
            base_elasticity = 60.0f + (rand() % 25);
            base_tightness = 55.0f + (rand() % 25);
            break;
        case AgeGroup::Mature:
            base_depth = 9.5f + (rand() % 40) / 10.0f;
            base_elasticity = 50.0f + (rand() % 20);
            base_tightness = 45.0f + (rand() % 20);
            break;
        case AgeGroup::Senior:
            base_depth = 8.5f + (rand() % 30) / 10.0f;
            base_elasticity = 40.0f + (rand() % 20);
            base_tightness = 35.0f + (rand() % 20);
            break;
    }
    
    intimacy.vaginal_depth = base_depth;
    intimacy.vaginal_elasticity = base_elasticity;
    intimacy.vaginal_tightness = base_tightness;
    
    // === 5. СИЛА ТАЗОВОГО ДНА ===
    float pelvic_base;
    switch(group) {
        case AgeGroup::Child: pelvic_base = 70.0f + (rand() % 20); break;
        case AgeGroup::Teen: pelvic_base = 75.0f + (rand() % 20); break;
        case AgeGroup::YoungAdult: pelvic_base = 70.0f + (rand() % 25); break;
        case AgeGroup::Adult: pelvic_base = 60.0f + (rand() % 25); break;
        case AgeGroup::Mature: pelvic_base = 50.0f + (rand() % 20); break;
        case AgeGroup::Senior: pelvic_base = 40.0f + (rand() % 20); break;
    }
    intimacy.pelvic_floor_strength = pelvic_base;
    
    // === 6. ЛИБИДО ===
    float libido_base;
    switch(group) {
        case AgeGroup::Child: libido_base = 20.0f + (rand() % 30); break;
        case AgeGroup::Teen: libido_base = 40.0f + (rand() % 40); break;
        case AgeGroup::YoungAdult: libido_base = 60.0f + (rand() % 35); break;
        case AgeGroup::Adult: libido_base = 50.0f + (rand() % 40); break;
        case AgeGroup::Mature: libido_base = 40.0f + (rand() % 35); break;
        case AgeGroup::Senior: libido_base = 30.0f + (rand() % 30); break;
    }
    
    if (age > 45 && age < 50) libido_base *= 0.7f;
    if (age >= 50) libido_base *= 0.5f;
    intimacy.libido = std::clamp(libido_base, 0.0f, 100.0f);
    
    // === 7. ВЛИЯНИЕ РОДОВ ===
    if (intimacy.births_count > 0) {
        float birth_factor = 1.0f - (intimacy.births_count * 0.08f);
        intimacy.vaginal_elasticity *= birth_factor;
        intimacy.vaginal_tightness *= birth_factor;
        intimacy.pelvic_floor_strength *= (1.0f - intimacy.births_count * 0.05f);
        intimacy.vaginal_depth += intimacy.births_count * 0.3f;
        if (intimacy.births_count > 0) {
            intimacy.breast_volume += 50 * intimacy.births_count;
        }
    }
}

// === ОБНОВЛЕНИЕ ЦИКЛА ===
void FemaleCharacter::updateMenstrualCycle() {
    if (age < 12) {
        intimacy.menstrual_phase = MenstrualPhase::Luteal;
        intimacy.estrogen_level = 10.0f;
        intimacy.progesterone_level = 5.0f;
        intimacy.fertility_chance = 0;
        return;
    }
    
    if (age > 45) {
        if (rand() % 100 < 30) return;
    }
    
    if (age >= 50) {
        intimacy.menstrual_phase = MenstrualPhase::Luteal;
        intimacy.estrogen_level = 5.0f + (rand() % 10);
        intimacy.progesterone_level = 2.0f + (rand() % 5);
        intimacy.fertility_chance = 0;
        return;
    }
    
    if (intimacy.is_pregnant) {
        intimacy.menstrual_phase = MenstrualPhase::Luteal;
        intimacy.fertility_chance = 0;
        return;
    }
    
    intimacy.cycle_day = (intimacy.cycle_day % Constants::CYCLE_LENGTH) + 1;
    int day = intimacy.cycle_day;
    
    if (day <= 6) {
        intimacy.menstrual_phase = MenstrualPhase::Menstrual;
        intimacy.estrogen_level = 20.0f + (rand() % 10);
        intimacy.progesterone_level = 5.0f + (rand() % 10);
        intimacy.fertility_chance = 0;
        intimacy.cervix_position = CervixPosition::Low;
        intimacy.cervix_softness = 60.0f + (rand() % 20);
        intimacy.cervix_opening = 5.0f + (rand() % 30) / 10.0f;
    } else if (day <= 13) {
        intimacy.menstrual_phase = MenstrualPhase::Follicular;
        float progress = (day - 6) / 7.0f;
        intimacy.estrogen_level = 20.0f + 70.0f * progress;
        intimacy.progesterone_level = 5.0f + 10.0f * progress;
        intimacy.fertility_chance = (int)(progress * 20);
        intimacy.cervix_position = CervixPosition::Medium;
        intimacy.cervix_softness = 40.0f - progress * 20.0f;
        intimacy.cervix_opening = 2.0f + (rand() % 20) / 10.0f;
    } else if (day <= 15) {
        intimacy.menstrual_phase = MenstrualPhase::Ovulation;
        intimacy.estrogen_level = 90.0f + (rand() % 10);
        intimacy.progesterone_level = 30.0f + (rand() % 10);
        intimacy.fertility_chance = 25 + (rand() % 10);
        intimacy.cervix_position = CervixPosition::High;
        intimacy.cervix_softness = 20.0f + (rand() % 10);
        intimacy.cervix_opening = 1.0f + (rand() % 20) / 10.0f;
        zones[FemaleZone::GSpot].current_sensitivity = std::min(
            100.0f, 
            zones[FemaleZone::GSpot].current_sensitivity + 10.0f
        );
    } else {
        intimacy.menstrual_phase = MenstrualPhase::Luteal;
        float progress = (day - 15) / 13.0f;
        intimacy.estrogen_level = 90.0f - 70.0f * progress;
        intimacy.progesterone_level = 30.0f + 60.0f * progress;
        intimacy.fertility_chance = (int)(25 * (1.0f - progress));
        intimacy.cervix_position = CervixPosition::Low;
        intimacy.cervix_softness = 60.0f + progress * 30.0f;
        intimacy.cervix_opening = 2.0f + (rand() % 30) / 10.0f;
    }
    
    for (auto& [zone, params] : zones) {
        params.current_sensitivity = std::min(
            params.base_sensitivity,
            params.current_sensitivity + 2.0f
        );
    }
}

// === ПРИМЕНЕНИЕ ВОЗБУЖДЕНИЯ ===
void FemaleCharacter::applyArousal(float delta) {
    float phase_mod = 1.0f;
    switch(intimacy.menstrual_phase) {
        case MenstrualPhase::Ovulation: phase_mod = 1.5f; break;
        case MenstrualPhase::Menstrual: phase_mod = 0.6f; break;
        case MenstrualPhase::Luteal: phase_mod = 0.8f; break;
        default: break;
    }
    
    auto modifiers = getAgeModifiers();
    float arousal_mod = modifiers.arousal_speed_multiplier;
    
    intimacy.arousal = std::clamp(
        intimacy.arousal + delta * phase_mod * arousal_mod,
        0.0f, 100.0f
    );
    
    if (intimacy.arousal > 20) {
        intimacy.clitoris_state = ClitorisState::SemiExposed;
        intimacy.nipple_state = NippleState::SemiHard;
        if (intimacy.lubrication < VaginalLubrication::SlightlyWet) {
            intimacy.lubrication = VaginalLubrication::SlightlyWet;
        }
    }
    if (intimacy.arousal > 50) {
        intimacy.clitoris_state = ClitorisState::Exposed;
        intimacy.nipple_state = NippleState::Hard;
        intimacy.lubrication = VaginalLubrication::Wet;
        intimacy.vaginal_temp = 37.2f;
    }
    if (intimacy.arousal > 80) {
        intimacy.clitoris_state = ClitorisState::VeryExposed;
        intimacy.nipple_state = NippleState::VeryHard;
        intimacy.lubrication = VaginalLubrication::VeryWet;
        intimacy.vaginal_temp = 37.8f;
        intimacy.is_squirt_ready = (rand() % 100 < 15);
    }
}

// === ОРГАЗМ ===
void FemaleCharacter::triggerOrgasm() {
    intimacy.orgasm_count++;
    intimacy.arousal = 20.0f;
    intimacy.refractory_period = 3.0f + (rand() % 5);
    
    intimacy.pelvic_floor_strength = std::min(100.0f, intimacy.pelvic_floor_strength + 2.0f);
    intimacy.vaginal_tightness = std::min(100.0f, intimacy.vaginal_tightness + 5.0f);
    intimacy.lubrication_amount = std::max(0.0f, intimacy.lubrication_amount - 1.0f);
    
    if (intimacy.is_squirt_ready && (rand() % 100 < 30)) {
        triggerSquirt();
    }
}

void FemaleCharacter::triggerSquirt() {
    float volume = 10.0f + (rand() % 30);
    intimacy.arousal = std::max(0.0f, intimacy.arousal - 20.0f);
}

// === ГЛАВНЫЙ МЕТОД СТИМУЛЯЦИИ ===
StimulationResult FemaleCharacter::stimulateZone(
    FemaleZone zone,
    float penetration_depth,
    float diameter,
    float speed,
    float duration,
    float lubrication_used
) {
    StimulationResult result;
    auto& z = zones[zone];
    
    if (!z.is_penetrable) {
        result.vocalization = "Осторожно, не сюда...";
        return result;
    }
    
    if (penetration_depth > z.depth_end_cm) {
        auto next_zone = getNextZone(zone);
        if (next_zone != zone) {
            return stimulateZone(next_zone, penetration_depth, diameter, 
                                speed, duration, lubrication_used);
        }
    }
    
    auto modifiers = getAgeModifiers();
    auto restrictions = getAgeRestrictions();
    
    // Проверка глубины по возрасту
    if (penetration_depth > restrictions.max_penetration_depth_cm) {
        result.pain += (penetration_depth - restrictions.max_penetration_depth_cm) * 10.0f;
        result.vocalization = "Слишком глубоко!";
    }
    
    float max_diameter = z.current_diameter_cm + 
        (z.elasticity * modifiers.elasticity_multiplier / 100.0f) * 4.0f;
    
    if (diameter > max_diameter) {
        result.pain = (diameter - max_diameter) * 20.0f;
        result.pain = std::min(100.0f, result.pain);
    }
    
    float current_lube = getCurrentLubrication(zone);
    float lube_needed = z.lubrication_need;
    if (restrictions.needs_lubrication_extra) lube_needed *= 1.5f;
    
    if (current_lube + lubrication_used < lube_needed) {
        result.pain += 30.0f;
        result.pleasure *= 0.5f;
        result.vocalization = "Нужна смазка...";
    }
    
    float sens_factor = (z.current_sensitivity / 100.0f) * modifiers.sensitivity_multiplier;
    float speed_factor = speed / 100.0f;
    float duration_factor = duration / 10.0f;
    
    float pleasure_base = sens_factor * speed_factor * duration_factor * 30.0f;
    
    if (zone == FemaleZone::VaginalDeep || zone == FemaleZone::VaginalFornix) {
        pleasure_base *= 1.3f;
    }
    if (zone == FemaleZone::AnalSigmoid || zone == FemaleZone::AnalSplenicFlexure) {
        pleasure_base *= 1.5f;
    }
    
    float diameter_mod = 1.0f - std::abs(diameter - 4.0f) * 0.15f;
    diameter_mod = std::clamp(diameter_mod, 0.3f, 1.5f);
    
    float cycle_mod = getCycleSensitivityModifier(zone);
    
    result.pleasure = pleasure_base * diameter_mod * z.pleasure_multiplier * cycle_mod;
    result.pleasure = std::clamp(result.pleasure, 0.0f, 100.0f);
    
    z.current_sensitivity -= z.fatigue_rate * duration * 0.1f;
    z.current_sensitivity = std::max(5.0f, z.current_sensitivity);
    
    if (result.pleasure > 50) {
        z.muscle_tone += result.pleasure * 0.05f * modifiers.tone_multiplier;
        z.muscle_tone = std::min(100.0f, z.muscle_tone);
    }
    
    if (zone == FemaleZone::GSpot || 
        zone == FemaleZone::VaginalEntrance ||
        zone == FemaleZone::VaginalMiddle) {
        result.lubrication_produced = (0.3f + result.pleasure * 0.03f) * modifiers.lubrication_multiplier;
        intimacy.lubrication_amount = std::min(15.0f, intimacy.lubrication_amount + result.lubrication_produced);
    }
    
    handleSpecialZoneLogic(zone, result, penetration_depth);
    
    if (result.vocalization.empty()) {
        result.vocalization = getVocalizationForZone(result.pleasure, result.pain, zone);
    }
    
    if (result.pleasure > 80 && duration > 5.0f && intimacy.arousal > 70) {
        if (rand() % 100 < 35) {
            result.is_orgasmic = true;
            triggerOrgasm();
        }
    }
    
    intimacy.arousal = std::clamp(
        intimacy.arousal + result.pleasure * 0.3f * modifiers.arousal_speed_multiplier,
        0.0f, 100.0f
    );
    
    return result;
}

// === КОМБО-СТИМУЛЯЦИЯ ===
StimulationResult FemaleCharacter::stimulateMultiple(
    const std::vector<FemaleZone>& zones_list,
    float penetration_depth,
    float diameter,
    float speed,
    float duration,
    float lubrication_used
) {
    StimulationResult total;
    
    for (auto zone : zones_list) {
        auto result = stimulateZone(
            zone, penetration_depth, diameter, 
            speed * 0.7f, duration * 0.5f, lubrication_used
        );
        
        total.pleasure += result.pleasure * 0.4f;
        total.pain += result.pain * 0.2f;
        total.arousal_delta += result.arousal_delta * 0.3f;
        total.lubrication_produced += result.lubrication_produced;
        
        if (result.is_orgasmic) total.is_orgasmic = true;
        if (!result.vocalization.empty()) {
            total.vocalization = result.vocalization;
        }
    }
    
    total.pleasure = std::clamp(total.pleasure, 0.0f, 100.0f);
    total.pain = std::clamp(total.pain, 0.0f, 100.0f);
    
    return total;
}

// === ВСПОМОГАТЕЛЬНЫЕ МЕТОДЫ ===
FemaleZone FemaleCharacter::getNextZone(FemaleZone current) const {
    switch(current) {
        case FemaleZone::VaginalEntrance: return FemaleZone::VaginalMiddle;
        case FemaleZone::VaginalMiddle: return FemaleZone::VaginalDeep;
        case FemaleZone::VaginalDeep: return FemaleZone::VaginalFornix;
        case FemaleZone::VaginalFornix: return FemaleZone::Cervix;
        case FemaleZone::Cervix: return FemaleZone::Uterus;
        case FemaleZone::AnalSphincter: return FemaleZone::AnalCanal;
        case FemaleZone::AnalCanal: return FemaleZone::AnalAmpulla;
        case FemaleZone::AnalAmpulla: return FemaleZone::AnalRectum;
        case FemaleZone::AnalRectum: return FemaleZone::AnalSigmoid;
        case FemaleZone::AnalSigmoid: return FemaleZone::AnalSplenicFlexure;
        case FemaleZone::AnalSplenicFlexure: return FemaleZone::AnalSplenicFlexure;
        default: return current;
    }
}

float FemaleCharacter::getCurrentLubrication(FemaleZone zone) const {
    if (zone == FemaleZone::AnalSphincter || 
        zone == FemaleZone::AnalCanal || 
        zone == FemaleZone::AnalAmpulla ||
        zone == FemaleZone::AnalRectum ||
        zone == FemaleZone::AnalSigmoid ||
        zone == FemaleZone::AnalSplenicFlexure) {
        return 0.0f;
    }
    return intimacy.lubrication_amount;
}

float FemaleCharacter::getCycleSensitivityModifier(FemaleZone zone) const {
    switch(intimacy.menstrual_phase) {
        case MenstrualPhase::Ovulation:
            if (zone == FemaleZone::Cervix) return 1.3f;
            if (zone == FemaleZone::GSpot) return 1.4f;
            if (zone == FemaleZone::AnteriorFornix) return 1.3f;
            return 1.2f;
        case MenstrualPhase::Menstrual:
            if (zone == FemaleZone::VaginalEntrance) return 0.7f;
            return 0.8f;
        case MenstrualPhase::Luteal:
            return 0.9f;
        default:
            return 1.0f;
    }
}

std::string FemaleCharacter::getVocalizationForZone(
    float pleasure, float pain, FemaleZone zone
) const {
    if (pain > 40) return "Ай! Больно...";
    if (pain > 20) return "Помягче...";
    
    if (pleasure > 80) {
        switch(zone) {
            case FemaleZone::AnalSigmoid:
            case FemaleZone::AnalSplenicFlexure:
                return "Боже! Так глубоко!";
            case FemaleZone::AnteriorFornix:
                return "A-точка! Да!";
            case FemaleZone::PosteriorFornix:
                return "Так глубоко...";
            case FemaleZone::VestibularBulbs:
                return "Внутри! Я чувствую!";
            default:
                return "Боже, да!";
        }
    }
    
    if (pleasure > 60) {
        switch(zone) {
            case FemaleZone::AnalCanal:
                return "Ах... анальный канал...";
            case FemaleZone::AnalAmpulla:
                return "Ощущение наполненности...";
            case FemaleZone::PerinealBody:
                return "Промежность... Да!";
            case FemaleZone::Ears:
                return "Уши... Приятно...";
            case FemaleZone::Neck:
                return "Целуй шею...";
            default:
                return "Ммм... да!";
        }
    }
    
    if (pleasure > 30) {
        switch(zone) {
            case FemaleZone::Navel:
                return "Пупок... Нежно...";
            case FemaleZone::LowerBack:
                return "Массаж поясницы...";
            case FemaleZone::InnerThighs:
                return "Бёдра... Так близко...";
            default:
                return "Приятно...";
        }
    }
    
    return "Немного осторожнее...";
}

void FemaleCharacter::handleSpecialZoneLogic(
    FemaleZone zone, 
    StimulationResult& result,
    float penetration_depth
) {
    switch(zone) {
        case FemaleZone::AnalSigmoid:
        case FemaleZone::AnalSplenicFlexure:
            if (penetration_depth > 15.0f) {
                result.pleasure *= 1.5f;
                result.vocalization = "О боже! Ты прошёл поворот!";
            }
            break;
            
        case FemaleZone::AnalCanal:
            if (result.pleasure > 60) {
                zones[FemaleZone::AnalSphincter].muscle_tone = 
                    std::min(100.0f, zones[FemaleZone::AnalSphincter].muscle_tone + 10.0f);
            }
            break;
            
        case FemaleZone::AnteriorFornix:
            if (result.pleasure > 60 && intimacy.arousal > 50) {
                result.is_orgasmic = (rand() % 100 < 30);
            }
            break;
            
        case FemaleZone::VestibularBulbs: {
            float engorgement = result.pleasure * 0.2f;
            intimacy.arousal = std::min(100.0f, intimacy.arousal + engorgement);
            break;
        }
            
        case FemaleZone::RectouterinePouch:
            if (intimacy.menstrual_phase == MenstrualPhase::Ovulation) {
                result.pleasure *= 1.3f;
            }
            break;
            
        case FemaleZone::PerinealBody:
            result.pleasure *= 1.2f;
            intimacy.arousal += result.pleasure * 0.1f;
            break;
            
        case FemaleZone::GSpot: {
            if (result.pleasure > 70 && intimacy.arousal > 80) {
                if (rand() % 100 < 20) {
                    triggerSquirt();
                    result.vocalization = "О да! Сквирт!";
                }
            }
            break;
        }
            
        default: break;
    }
}

// === ВОЗРАСТНЫЕ СИСТЕМЫ ===
AgeModifiers FemaleCharacter::getAgeModifiers() const {
    AgeGroup group = getAgeGroup();
    
    switch(group) {
        case AgeGroup::Child:
            return {0.7f, 1.2f, 1.3f, 0.5f, 0.6f, 1.5f};
        case AgeGroup::Teen:
            return {0.9f, 1.1f, 1.1f, 0.8f, 0.9f, 1.2f};
        case AgeGroup::YoungAdult:
            return {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
        case AgeGroup::Adult:
            return {0.95f, 0.9f, 0.9f, 1.0f, 0.95f, 0.9f};
        case AgeGroup::Mature:
            return {0.85f, 0.8f, 0.75f, 0.9f, 0.8f, 0.8f};
        case AgeGroup::Senior:
            return {0.7f, 0.7f, 0.6f, 0.7f, 0.6f, 0.7f};
        default:
            return {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
    }
}

AgeRestrictions FemaleCharacter::getAgeRestrictions() const {
    AgeGroup group = getAgeGroup();
    
    switch(group) {
        case AgeGroup::Child: // 12-15
            return {
                true,   // can_penetrate_vaginal
                true,   // can_penetrate_anal
                false,  // can_penetrate_cervix
                true,   // can_get_pregnant
                true,   // needs_lubrication_extra
                7,      // max_penetration_depth_cm
                "⚠️ Юный возраст. Будьте осторожны!"
            };
        case AgeGroup::Teen: // 16-18
            return {
                true,   // can_penetrate_vaginal
                true,   // can_penetrate_anal
                true,   // can_penetrate_cervix
                true,   // can_get_pregnant
                true,   // needs_lubrication_extra
                10,     // max_penetration_depth_cm
                "🔞 Юная девушка. Нужна нежность."
            };
        case AgeGroup::YoungAdult: // 19-25
            return {
                true, true, true, true, false, 13,
                "✨ Молодая девушка в расцвете сил."
            };
        case AgeGroup::Adult: // 26-35
            return {
                true, true, true, true, false, 14,
                "🌹 Зрелая женщина. Знает, чего хочет."
            };
        case AgeGroup::Mature: // 36-45
            return {
                true, true, true, true, true, 14,
                "🌟 Опытная женщина. Ценит нежность."
            };
        case AgeGroup::Senior: // 46-50+
            return {
                true, true, false, false, true, 12,
                "👑 Мудрая женщина. Требует внимания."
            };
        default:
            return {true, true, true, true, false, 14, ""};
    }
}

const ZoneParameters& FemaleCharacter::getZoneParams(FemaleZone zone) const {
    // Используем статическую локальную переменную, которая инициализируется один раз
    static ZoneParameters empty = ZoneParameters();
    auto it = zones.find(zone);
    if (it != zones.end()) {
        return it->second;
    }
    return empty;
}

std::string FemaleCharacter::getStatsString() const {
    std::string result = "=== " + name + " ===\n";
    result += "Возраст: " + std::to_string(age) + " (" + ageGroupToString(getAgeGroup()) + ")\n";
    result += "Грудь: " + std::to_string((int)intimacy.breast_volume) + " мл\n";
    result += "Глубина влагалища: " + Utils::formatFloat(intimacy.vaginal_depth) + " см\n";
    result += "Эластичность: " + std::to_string((int)intimacy.vaginal_elasticity) + "\n";
    result += "Тонус: " + std::to_string((int)intimacy.vaginal_tightness) + "\n";
    result += "Фаза цикла: " + phaseToString(intimacy.menstrual_phase) + "\n";
    result += "День цикла: " + std::to_string(intimacy.cycle_day) + "\n";
    result += "Фертильность: " + std::to_string(intimacy.fertility_chance) + "%\n";
    result += "Либидо: " + std::to_string((int)intimacy.libido) + "\n";
    result += "Возбуждение: " + std::to_string((int)intimacy.arousal) + "\n";
    result += "Оргазмов: " + std::to_string(intimacy.orgasm_count) + "\n";
    result += "Смазка: " + Utils::formatFloat(intimacy.lubrication_amount) + " мл\n";
    
    auto modifiers = getAgeModifiers();
    result += "Множитель чувствительности: " + Utils::formatFloat(modifiers.sensitivity_multiplier) + "\n";
    
    auto restrictions = getAgeRestrictions();
    result += "Макс. глубина: " + std::to_string(restrictions.max_penetration_depth_cm) + " см\n";
    result += "Ограничение: " + restrictions.warning_message + "\n";
    
    return result;
}

std::string FemaleCharacter::getZonesInfo() const {
    std::string result = "=== ЗОНЫ ===\n";
    for (const auto& [zone, params] : zones) {
        result += zoneToString(zone) + ":\n";
        result += "  Глубина: " + Utils::formatFloat(params.depth_start_cm) + 
                  "-" + Utils::formatFloat(params.depth_end_cm) + " см\n";
        result += "  Чувствительность: " + std::to_string((int)params.current_sensitivity) + "\n";
        result += "  Тонус мышц: " + std::to_string((int)params.muscle_tone) + "\n";
        result += "  Проницаема: " + std::string(params.is_penetrable ? "Да" : "Нет") + "\n";
        result += "  " + params.sensation_desc + "\n";
    }
    return result;
}