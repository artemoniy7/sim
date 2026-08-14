#include "Interaction.hpp"
#include <random>
#include <algorithm>
#include <cmath>

InteractionResult Interaction::performForeplay(InteractionContext& ctx) {
    InteractionResult result;
    
    auto& male = ctx.male->getIntimate();
    auto& female = ctx.female->getIntimate();
    
    std::vector<FemaleZone> zones = {
        FemaleZone::Ears, FemaleZone::Neck,
        FemaleZone::Breasts, FemaleZone::Nipples,
        FemaleZone::InnerThighs, FemaleZone::PerinealBody
    };
    
    FemaleZone zone = zones[rand() % zones.size()];
    
    auto stim_result = ctx.female->stimulateZone(
        zone, 0.0f, 0.0f, 
        40.0f + ctx.intensity * 40.0f,
        ctx.duration * 0.5f,
        0.0f
    );
    
    result.female_pleasure = stim_result.pleasure * 0.6f;
    result.female_arousal_delta = stim_result.pleasure * 0.3f * ctx.intensity;
    result.vocalization = stim_result.vocalization;
    result.female_orgasm = stim_result.is_orgasmic;
    
    result.male_arousal_delta = 10.0f + ctx.intensity * 20.0f;
    result.male_pleasure = result.male_arousal_delta * 0.5f;
    
    result.description = "Нежные прикосновения к " + zoneToString(zone);
    
    return result;
}

InteractionResult Interaction::performVaginalSex(InteractionContext& ctx) {
    InteractionResult result;
    
    auto male_int = ctx.male->getIntimate();
    auto& female_int = ctx.female->getIntimate();
    
    float depth = male_int.penis_length * (0.6f + ctx.intensity * 0.3f);
    float diameter = male_int.penis_girth / 2.0f;
    
    auto restrictions = ctx.female->getAgeRestrictions();
    depth = std::min(depth, (float)restrictions.max_penetration_depth_cm);
    
    float lube = female_int.lubrication_amount;
    if (ctx.use_lubrication) lube += 3.0f;
    lube = std::max(lube, 2.0f);
    
    auto stim_result = ctx.female->stimulateZone(
        FemaleZone::VaginalEntrance,
        depth, diameter,
        30.0f + ctx.intensity * 50.0f,
        ctx.duration,
        lube
    );
    
    result.female_pleasure = stim_result.pleasure;
    result.female_arousal_delta = stim_result.pleasure * 0.4f;
    result.vocalization = stim_result.vocalization;
    result.female_orgasm = stim_result.is_orgasmic;
    result.pain_level = stim_result.pain;
    result.lubrication_used = stim_result.lubrication_produced;
    
    float depth_factor = depth / 10.0f;
    float tightness = female_int.vaginal_tightness / 100.0f;
    float arousal_factor = ctx.male->getIntimate().arousal / 100.0f;
    
    result.male_pleasure = 30.0f + 
        depth_factor * 20.0f +
        tightness * 30.0f +
        arousal_factor * 20.0f;
    result.male_pleasure = std::clamp(result.male_pleasure, 0.0f, 100.0f);
    
    result.male_arousal_delta = result.male_pleasure * 0.5f;
    result.energy_cost = 15.0f + ctx.intensity * 20.0f;
    
    if (result.male_pleasure > 70 && ctx.duration > 60.0f) {
        result.male_orgasm = (rand() % 100 < 30);
    }
    
    result.description = "Вагинальный секс: " + 
        std::to_string((int)depth) + "см x " + 
        std::to_string((int)diameter) + "см";
    
    return result;
}

InteractionResult Interaction::performAnalSex(InteractionContext& ctx) {
    InteractionResult result;
    
    auto male_int = ctx.male->getIntimate();
    auto& female_int = ctx.female->getIntimate();
    
    float depth = male_int.penis_length * (0.5f + ctx.intensity * 0.3f);
    float diameter = male_int.penis_girth / 2.0f;
    
    auto restrictions = ctx.female->getAgeRestrictions();
    depth = std::min(depth, (float)restrictions.max_penetration_depth_cm);
    
    float lube = 5.0f;
    if (ctx.use_lubrication) lube += 5.0f;
    
    auto stim_result = ctx.female->stimulateZone(
        FemaleZone::AnalSphincter,
        depth, diameter,
        20.0f + ctx.intensity * 40.0f,
        ctx.duration,
        lube
    );
    
    result.female_pleasure = stim_result.pleasure * 0.7f;
    result.female_arousal_delta = stim_result.pleasure * 0.3f;
    result.vocalization = stim_result.vocalization;
    result.female_orgasm = stim_result.is_orgasmic;
    result.pain_level = stim_result.pain;
    result.lubrication_used = stim_result.lubrication_produced + lube;
    
    float tightness = 70.0f / 100.0f;
    result.male_pleasure = 25.0f + tightness * 40.0f;
    result.male_pleasure = std::clamp(result.male_pleasure, 0.0f, 100.0f);
    result.male_arousal_delta = result.male_pleasure * 0.5f;
    result.energy_cost = 20.0f + ctx.intensity * 25.0f;
    
    if (result.male_pleasure > 70 && ctx.duration > 60.0f) {
        result.male_orgasm = (rand() % 100 < 25);
    }
    
    result.description = "Анальный секс: " + 
        std::to_string((int)depth) + "см";
    
    return result;
}

InteractionResult Interaction::performOralSex(InteractionContext& ctx) {
    InteractionResult result;
    
    auto stim_result = ctx.female->stimulateZone(
        FemaleZone::GSpot,
        3.0f, 1.5f,
        50.0f + ctx.intensity * 40.0f,
        ctx.duration * 0.7f,
        2.0f
    );
    
    result.female_pleasure = stim_result.pleasure * 0.9f;
    result.female_arousal_delta = stim_result.pleasure * 0.5f;
    result.vocalization = stim_result.vocalization;
    result.female_orgasm = stim_result.is_orgasmic;
    
    result.male_arousal_delta = 15.0f + ctx.intensity * 25.0f;
    result.male_pleasure = result.male_arousal_delta * 0.6f;
    result.energy_cost = 10.0f;
    
    result.description = "Оральный секс (куннилингус)";
    
    return result;
}

InteractionResult Interaction::performMasturbation(InteractionContext& ctx) {
    InteractionResult result;
    
    result.male_arousal_delta = 10.0f + ctx.intensity * 30.0f;
    result.male_pleasure = result.male_arousal_delta * 0.7f;
    result.energy_cost = 5.0f;
    
    if (result.male_pleasure > 80) {
        result.male_orgasm = (rand() % 100 < 30);
    }
    
    if (ctx.female->getIntimate().arousal > 30) {
        result.female_arousal_delta = 5.0f + ctx.intensity * 10.0f;
        result.female_pleasure = result.female_arousal_delta * 0.5f;
    }
    
    result.vocalization = "Ммм...";
    result.description = "Мастурбация";
    
    return result;
}

float Interaction::calculateCompatibility(const Character* male, const FemaleCharacter* female) {
    if (!male || !female) return 0.0f;
    
    float score = 0.0f;
    
    float length = male->getIntimate().penis_length;
    float depth = female->getIntimate().vaginal_depth;
    
    float length_ratio = length / (depth * 0.8f);
    float length_score = 1.0f - std::abs(length_ratio - 1.0f);
    score += length_score * 0.3f;
    
    float girth = male->getIntimate().penis_girth;
    float girth_score = 1.0f - std::abs(girth - 12.0f) / 6.0f;
    score += std::clamp(girth_score, 0.0f, 1.0f) * 0.2f;
    
    int age_diff = std::abs(male->getAge() - female->getAge());
    float age_score = 1.0f - age_diff / 30.0f;
    score += std::clamp(age_score, 0.0f, 1.0f) * 0.2f;
    
    float libido_ratio = male->getIntimate().libido / female->getIntimate().libido;
    float libido_score = 1.0f - std::abs(libido_ratio - 1.0f) / 2.0f;
    score += std::clamp(libido_score, 0.0f, 1.0f) * 0.3f;
    
    return std::clamp(score, 0.0f, 1.0f);
}

std::string Interaction::getPositionName(int position) {
    switch(position) {
        case 0: return "Миссионерская";
        case 1: return "Догги-стайл";
        case 2: return "Наездница";
        case 3: return "Ложки";
        case 4: return "69";
        default: return "Стандартная";
    }
}

float Interaction::calculatePleasure(float sensitivity, float speed, float duration, float intensity) {
    float base = sensitivity / 100.0f;
    float speed_factor = speed / 100.0f;
    float duration_factor = std::min(duration / 60.0f, 2.0f);
    float intensity_factor = intensity;
    
    float pleasure = base * speed_factor * duration_factor * intensity_factor * 100.0f;
    return std::clamp(pleasure, 0.0f, 100.0f);
}

float Interaction::calculatePain(float diameter, float maxDiameter, float lubrication) {
    if (diameter <= maxDiameter) return 0.0f;
    
    float excess = diameter - maxDiameter;
    float pain = excess * 20.0f;
    pain /= (1.0f + lubrication / 5.0f);
    
    return std::min(pain, 100.0f);
}