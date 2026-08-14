#pragma once
#include "Character.hpp"
#include "FemaleCharacter.hpp"
#include "RepliesManager.hpp"

struct InteractionContext {
    Character* male;
    FemaleCharacter* female;
    RepliesManager* replies;
    float intensity;        // 0-1
    float duration;         // в секундах
    bool use_lubrication;
    bool is_gentle;
};

struct InteractionResult {
    float male_pleasure;
    float female_pleasure;
    float male_arousal_delta;
    float female_arousal_delta;
    float energy_cost;
    bool male_orgasm;
    bool female_orgasm;
    bool female_squirt;
    std::string vocalization;
    std::string description;
    float lubrication_used;
    float pain_level;
};

class Interaction {
public:
    // Базовое взаимодействие
    static InteractionResult performForeplay(InteractionContext& ctx);
    static InteractionResult performVaginalSex(InteractionContext& ctx);
    static InteractionResult performAnalSex(InteractionContext& ctx);
    static InteractionResult performOralSex(InteractionContext& ctx);
    static InteractionResult performMasturbation(InteractionContext& ctx);
    
    // Вспомогательные
    static float calculateCompatibility(const Character* male, const FemaleCharacter* female);
    static std::string getPositionName(int position);
    
private:
    static float calculatePleasure(float sensitivity, float speed, float duration, float intensity);
    static float calculatePain(float diameter, float maxDiameter, float lubrication);
    static std::string getReaction(float pleasure, float pain, FemaleZone zone, RepliesManager* replies, AgeGroup ageGroup);
};