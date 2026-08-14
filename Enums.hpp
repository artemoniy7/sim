#pragma once
#include <string>

// === ОБЩИЕ ПЕРЕЧИСЛЕНИЯ ===
enum class ErectionType { 
    Flaccid,    // 0 - мягкий
    Semi,       // 1 - полуэрекция
    Full,       // 2 - полная
    Painful     // 3 - болезненная (перевозбуждение)
};

enum class StaminaLevel { 
    Low = 0, 
    Medium = 1, 
    High = 2, 
    Expert = 3 
};

// === ЖЕНСКИЕ ПЕРЕЧИСЛЕНИЯ ===
enum class BreastSize { 
    Flat, 
    Small, 
    Medium, 
    Large, 
    VeryLarge 
};

enum class NippleState { 
    Soft, 
    SemiHard, 
    Hard, 
    VeryHard 
};

enum class LabiaType { 
    Small, 
    Medium, 
    Large, 
    Asymmetric 
};

enum class ClitorisState { 
    Retracted,      // скрыт
    SemiExposed,    // полуоткрыт
    Exposed,        // открыт
    VeryExposed     // максимально открыт
};

enum class VaginalLubrication { 
    Dry = 0, 
    SlightlyWet = 1, 
    Wet = 2, 
    VeryWet = 3, 
    Excessive = 4 
};

enum class CervixPosition { 
    Low, 
    Medium, 
    High, 
    VeryHigh 
};

enum class MenstrualPhase { 
    Follicular, 
    Ovulation, 
    Luteal, 
    Menstrual 
};

enum class AgeGroup {
    Child,          // 12-15
    Teen,           // 16-18
    YoungAdult,     // 19-25
    Adult,          // 26-35
    Mature,         // 36-45
    Senior          // 46-50+
};

// === ЖЕНСКИЕ ЗОНЫ ===
enum class FemaleZone {
    // Влагалище
    VaginalEntrance,    // вход (0-2.5 см)
    VaginalMiddle,      // средняя часть (2.5-6 см)
    VaginalDeep,        // глубокая часть (6-10 см)
    VaginalFornix,      // свод (9-12 см)
    
    // Матка
    Cervix,             // шейка матки
    Uterus,             // полость матки
    
    // G-спот
    GSpot,              // точка Графенберга
    
    // Уретра
    UrethralOpening,    // наружное отверстие
    UrethralInternal,   // внутренняя часть
    
    // Анус (глубокие зоны)
    AnalSphincter,      // наружный сфинктер (0-1.5 см)
    AnalCanal,          // анальный канал (1.5-4 см)
    AnalAmpulla,        // ампула прямой кишки (4-8 см)
    AnalRectum,         // прямая кишка (8-12 см)
    AnalSigmoid,        // сигмовидная кишка (12-18 см)
    AnalSplenicFlexure, // селезёночный изгиб (18-25 см)
    
    // Новые эрогенные зоны
    PerinealBody,       // промежностное тело
    VestibularBulbs,    // луковицы преддверия
    UterosacralLigament,// крестцово-маточная связка
    PosteriorFornix,    // задний свод
    AnteriorFornix,     // передний свод (A-точка)
    RectouterinePouch,  // дугласово пространство
    
    // Точки на теле
    Ears,               // мочки ушей
    Neck,               // шея
    Breasts,            // грудь (общая зона)
    Nipples,            // соски
    InnerThighs,        // внутренняя поверхность бёдер
    LowerBack,          // поясница
    Navel,              // пупок
    Tailbone            // копчик
};

// === ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ===
inline std::string phaseToString(MenstrualPhase phase) {
    switch(phase) {
        case MenstrualPhase::Menstrual: return "Менструация";
        case MenstrualPhase::Follicular: return "Фолликулярная";
        case MenstrualPhase::Ovulation: return "ОВУЛЯЦИЯ (пик)";
        case MenstrualPhase::Luteal: return "Лютеиновая";
        default: return "Неизвестно";
    }
}

inline std::string zoneToString(FemaleZone zone) {
    switch(zone) {
        case FemaleZone::VaginalEntrance: return "Вход во влагалище";
        case FemaleZone::VaginalMiddle: return "Средняя часть влагалища";
        case FemaleZone::VaginalDeep: return "Глубокая часть влагалища";
        case FemaleZone::VaginalFornix: return "Свод влагалища";
        case FemaleZone::Cervix: return "Шейка матки";
        case FemaleZone::Uterus: return "Матка";
        case FemaleZone::GSpot: return "G-точка";
        case FemaleZone::UrethralOpening: return "Наружная уретра";
        case FemaleZone::UrethralInternal: return "Внутренняя уретра";
        case FemaleZone::AnalSphincter: return "Наружный сфинктер ануса";
        case FemaleZone::AnalCanal: return "Анальный канал";
        case FemaleZone::AnalAmpulla: return "Ампула прямой кишки";
        case FemaleZone::AnalRectum: return "Прямая кишка";
        case FemaleZone::AnalSigmoid: return "Сигмовидная кишка";
        case FemaleZone::AnalSplenicFlexure: return "Селезёночный изгиб";
        case FemaleZone::PerinealBody: return "Промежность";
        case FemaleZone::VestibularBulbs: return "Луковицы преддверия";
        case FemaleZone::PosteriorFornix: return "Задний свод";
        case FemaleZone::AnteriorFornix: return "Передний свод (A-точка)";
        case FemaleZone::RectouterinePouch: return "Дугласово пространство";
        case FemaleZone::Ears: return "Мочки ушей";
        case FemaleZone::Neck: return "Шея";
        case FemaleZone::Breasts: return "Грудь";
        case FemaleZone::Nipples: return "Соски";
        case FemaleZone::InnerThighs: return "Внутренняя сторона бёдер";
        case FemaleZone::LowerBack: return "Поясница";
        case FemaleZone::Navel: return "Пупок";
        case FemaleZone::Tailbone: return "Копчик";
        default: return "Неизвестно";
    }
}

inline AgeGroup getAgeGroup(int age) {
    if (age < 16) return AgeGroup::Child;
    if (age < 19) return AgeGroup::Teen;
    if (age < 26) return AgeGroup::YoungAdult;
    if (age < 36) return AgeGroup::Adult;
    if (age < 46) return AgeGroup::Mature;
    return AgeGroup::Senior;
}

inline std::string ageGroupToString(AgeGroup group) {
    switch(group) {
        case AgeGroup::Child: return "Подросток (12-15)";
        case AgeGroup::Teen: return "Юная (16-18)";
        case AgeGroup::YoungAdult: return "Молодая (19-25)";
        case AgeGroup::Adult: return "Зрелая (26-35)";
        case AgeGroup::Mature: return "Опытная (36-45)";
        case AgeGroup::Senior: return "Старше (46-50+)";
        default: return "Неизвестно";
    }
}