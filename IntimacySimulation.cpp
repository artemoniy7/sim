#include "IntimacySimulation.hpp"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <random>

IntimacySimulation::IntimacySimulation(Character* male_, FemaleCharacter* female_, RepliesManager* replies_)
    : male(male_), female(female_), replies(replies_) {
    // Инициализация
}

std::string IntimacySimulation::getPositionName(Position pos) const {
    switch(pos) {
        case Position::Missionary: return "Миссионерская";
        case Position::Doggy: return "Догги-стайл";
        case Position::Cowgirl: return "Наездница";
        case Position::Spoon: return "Ложки";
        case Position::Standing: return "Стоя";
        case Position::SixtyNine: return "69";
        default: return "Неизвестно";
    }
}

std::string IntimacySimulation::getZoneName(PenetrationZone zone) const {
    switch(zone) {
        case PenetrationZone::Vaginal: return "Влагалище";
        case PenetrationZone::Anal: return "Анус";
        case PenetrationZone::Oral: return "Рот";
        case PenetrationZone::Clitoral: return "Клитор (наружный)";
        case PenetrationZone::Perineal: return "Промежность";
        default: return "Неизвестно";
    }
}

bool IntimacySimulation::isZoneAvailable(PenetrationZone zone) const {
    if (!male || !female) return false;
    
    auto restrictions = female->getAgeRestrictions();
    
    switch(zone) {
        case PenetrationZone::Vaginal:
            return restrictions.can_penetrate_vaginal;
        case PenetrationZone::Anal:
            return restrictions.can_penetrate_anal;
        case PenetrationZone::Oral:
        case PenetrationZone::Clitoral:
        case PenetrationZone::Perineal:
            return true;
        default:
            return false;
    }
}

float IntimacySimulation::getMaxDepthForZone(PenetrationZone zone) const {
    if (!female) return 0.0f;
    
    switch(zone) {
        case PenetrationZone::Vaginal:
            return female->getIntimate().vaginal_depth;
        case PenetrationZone::Anal:
            return 15.0f;
        case PenetrationZone::Oral:
            return 12.0f;
        case PenetrationZone::Clitoral:
        case PenetrationZone::Perineal:
            return 0.0f;
        default:
            return 0.0f;
    }
}

float IntimacySimulation::getPleasureMultiplier(PenetrationZone zone, float depth) const {
    if (!female) return 0.0f;
    
    float base_mult = 1.0f;
    auto& f = female->getIntimate();
    
    float cycle_mod = 1.0f;
    if (f.menstrual_phase == MenstrualPhase::Ovulation) cycle_mod = 1.3f;
    else if (f.menstrual_phase == MenstrualPhase::Menstrual) cycle_mod = 0.7f;
    
    float arousal_mod = 0.5f + (f.arousal / 200.0f);
    
    float zone_mod = 1.0f;
    switch(zone) {
        case PenetrationZone::Vaginal: zone_mod = 1.2f; break;
        case PenetrationZone::Anal: zone_mod = 0.8f; break;
        case PenetrationZone::Oral: zone_mod = 0.9f; break;
        case PenetrationZone::Clitoral: zone_mod = 1.5f; break;
        case PenetrationZone::Perineal: zone_mod = 0.6f; break;
    }
    
    float max_depth = getMaxDepthForZone(zone);
    float depth_ratio = (max_depth > 0) ? depth / max_depth : 0.0f;
    float depth_mod = 1.0f - std::abs(depth_ratio - 0.7f) * 0.5f;
    depth_mod = std::clamp(depth_mod, 0.3f, 1.0f);
    
    return base_mult * cycle_mod * arousal_mod * zone_mod * depth_mod;
}

float IntimacySimulation::getPainMultiplier(PenetrationZone zone, float depth) const {
    if (!female) return 1.0f;
    
    float max_depth = getMaxDepthForZone(zone);
    float depth_ratio = (max_depth > 0) ? depth / max_depth : 0.0f;
    
    float pain_base = 0.0f;
    if (depth_ratio > 0.8f) {
        pain_base = (depth_ratio - 0.8f) * 5.0f;
    }
    
    float zone_pain = 1.0f;
    switch(zone) {
        case PenetrationZone::Anal: zone_pain = 1.5f; break;
        case PenetrationZone::Vaginal: zone_pain = 0.8f; break;
        default: zone_pain = 0.5f; break;
    }
    
    float lube_factor = 1.0f / (1.0f + female->getIntimate().lubrication_amount * 0.1f);
    
    return pain_base * zone_pain * lube_factor;
}

std::string IntimacySimulation::getReaction(float pleasure, float pain, PenetrationZone zone) const {
    if (pain > 40.0f) {
        std::vector<std::string> reactions = {
            "Ой! Больно!",
            "Ай! Помягче!",
            "Боль... Не надо так глубоко...",
            "Осторожнее!"
        };
        return reactions[rand() % reactions.size()];
    }
    
    if (pain > 20.0f) {
        std::vector<std::string> reactions = {
            "Немного больно...",
            "Давай помедленнее...",
            "Осторожней, пожалуйста"
        };
        return reactions[rand() % reactions.size()];
    }
    
    if (pleasure > 80.0f) {
        std::vector<std::string> reactions = {
            "О да! Не останавливайся!",
            "Боже! Это невероятно!",
            "Я сейчас!",
            "Ещё! Глубже!"
        };
        return reactions[rand() % reactions.size()];
    }
    
    if (pleasure > 60.0f) {
        std::vector<std::string> reactions = {
            "Ммм... Как приятно...",
            "Да... продолжай...",
            "Хорошо..."
        };
        return reactions[rand() % reactions.size()];
    }
    
    if (pleasure > 30.0f) {
        std::vector<std::string> reactions = {
            "Приятно...",
            "Нежно...",
            "Хорошо..."
        };
        return reactions[rand() % reactions.size()];
    }
    
    std::vector<std::string> reactions = {
        "...",
        "Немного осторожнее..."
    };
    return reactions[rand() % reactions.size()];
}

void IntimacySimulation::start() {
    state = IntimacyState::SelectPosition;
    std::cout << "\n=== НАЧАЛО ИНТИМНОЙ СИМУЛЯЦИИ ===\n";
    std::cout << "Выберите позу:\n";
}

bool IntimacySimulation::update() {
    if (state == IntimacyState::Finish) {
        return true;
    }
    
    if (state == IntimacyState::Action && is_action_active) {
        action_progress += 0.02f * (penetration_speed / 100.0f);
        
        if (action_progress >= 1.0f) {
            is_action_active = false;
            calculateFinalResult();
            state = IntimacyState::Finish;
            return true;
        }
        
        current_depth_cm = target_depth_cm * (action_progress * 1.5f);
        current_depth_cm = std::min(current_depth_cm, target_depth_cm);
    }
    
    return false;
}

void IntimacySimulation::render() const {
    if (!male || !female) return;
    
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
    
    std::cout << "========================================\n";
    std::cout << "   ИНТИМНАЯ СИМУЛЯЦИЯ\n";
    std::cout << "========================================\n\n";
    
    std::cout << "👨 " << male->getName() << " (" << male->getAge() << " лет)\n";
    std::cout << "  🔥 Возбуждение: " << (int)male->getIntimate().arousal << "%\n";
    std::cout << "  📏 Длина: " << male->getIntimate().penis_length << " см\n";
    std::cout << "  📐 Обхват: " << male->getIntimate().penis_girth << " см\n\n";
    
    std::cout << "👩 " << female->getName() << " (" << female->getAge() << " лет)\n";
    std::cout << "  🔥 Возбуждение: " << (int)female->getIntimate().arousal << "%\n";
    std::cout << "  💧 Смазка: " << female->getIntimate().lubrication_amount << " мл\n";
    std::cout << "  🌸 Либидо: " << (int)female->getIntimate().libido << "%\n";
    std::cout << "  📅 Цикл: " << phaseToString(female->getIntimate().menstrual_phase) << "\n\n";
    
    std::cout << std::string(40, '-') << "\n";
    
    // Объявляем переменные вне switch
    float pleasure = 0.0f;
    float pain = 0.0f;
    
    switch(state) {
        case IntimacyState::SelectPosition:
            std::cout << "📋 ВЫБОР ПОЗЫ:\n";
            std::cout << "  1. Миссионерская\n";
            std::cout << "  2. Догги-стайл\n";
            std::cout << "  3. Наездница\n";
            std::cout << "  4. Ложки\n";
            std::cout << "  5. Стоя\n";
            std::cout << "  6. 69\n";
            std::cout << "\nВведите номер позы: ";
            break;
            
        case IntimacyState::PositionResponse:
            std::cout << "💬 " << female->getName() << ": \"" << getPositionName(current_position) << "? ";
            if (female->getIntimate().arousal > 50) {
                std::cout << "Ммм... Да, я хочу этого!\"\n";
            } else {
                std::cout << "Хм... Ну... Давай попробуем.\"\n";
            }
            std::cout << "\nСогласиться? (1 - Да, 2 - Нет): ";
            break;
            
        case IntimacyState::SelectHole:
            std::cout << "🔞 ВЫБОР ОТВЕРСТИЯ:\n";
            if (isZoneAvailable(PenetrationZone::Vaginal))
                std::cout << "  1. Влагалище\n";
            if (isZoneAvailable(PenetrationZone::Anal))
                std::cout << "  2. Анус\n";
            std::cout << "  3. Рот\n";
            std::cout << "  4. Клитор (наружный)\n";
            std::cout << "  5. Промежность\n";
            std::cout << "\nВведите номер: ";
            break;
            
        case IntimacyState::Insertion:
            std::cout << "📏 ВВОД ГЛУБИНЫ:\n";
            std::cout << "Максимальная глубина для " << getZoneName(current_zone) << ": ";
            std::cout << getMaxDepthForZone(current_zone) << " см\n";
            std::cout << "Введите глубину (0-" << (int)getMaxDepthForZone(current_zone) << " см): ";
            break;
            
        case IntimacyState::Penetration:
            std::cout << "💕 ПРОНИКНОВЕНИЕ:\n";
            std::cout << "Выбранная глубина: " << target_depth_cm << " см\n";
            std::cout << "Текущая глубина: " << current_depth_cm << " см\n";
            std::cout << "Прогресс: " << (int)((current_depth_cm / target_depth_cm) * 100) << "%\n\n";
            std::cout << "Нажмите Enter для продолжения...";
            break;
            
        case IntimacyState::SelectSpeed:
            std::cout << "⚡ ВЫБОР СКОРОСТИ:\n";
            std::cout << "  1. Очень медленно\n";
            std::cout << "  2. Медленно\n";
            std::cout << "  3. Средне\n";
            std::cout << "  4. Быстро\n";
            std::cout << "  5. Очень быстро\n";
            std::cout << "\nВведите номер скорости: ";
            break;
            
        case IntimacyState::SelectDepth:
            std::cout << "🔄 ВЫБОР ГЛУБИНЫ ПРОНИКНОВЕНИЯ:\n";
            std::cout << "Текущая глубина: " << current_depth_cm << " см\n";
            std::cout << "Максимальная: " << getMaxDepthForZone(current_zone) << " см\n";
            std::cout << "  1. Мелко (30%)\n";
            std::cout << "  2. Средне (60%)\n";
            std::cout << "  3. Глубоко (90%)\n";
            std::cout << "  4. Максимально (100%)\n";
            std::cout << "  5. Своя глубина (ввести см)\n";
            std::cout << "\nВведите номер: ";
            break;
            
        case IntimacyState::Action: {
            std::cout << "🔞 ПРОЦЕСС:\n";
            std::cout << "Поза: " << getPositionName(current_position) << "\n";
            std::cout << "Зона: " << getZoneName(current_zone) << "\n";
            std::cout << "Глубина: " << current_depth_cm << " / " << target_depth_cm << " см\n";
            std::cout << "Скорость: " << (int)penetration_speed << "%\n";
            std::cout << "Прогресс: " << (int)(action_progress * 100) << "%\n\n";
            
            pleasure = 50.0f + current_depth_cm * 2.0f;
            pain = getPainMultiplier(current_zone, current_depth_cm) * 20.0f;
            pleasure = std::min(100.0f, pleasure);
            pain = std::min(100.0f, pain);
            
            std::cout << "😊 Удовольствие: " << (int)pleasure << "%\n";
            std::cout << "😣 Боль: " << (int)pain << "%\n";
            std::cout << "💬 " << getReaction(pleasure, pain, current_zone) << "\n";
            break;
        }
            
        case IntimacyState::Finish:
            std::cout << "📊 ИТОГ:\n";
            std::cout << "Поза: " << getPositionName(current_position) << "\n";
            std::cout << "Зона: " << getZoneName(current_zone) << "\n";
            std::cout << "Глубина: " << final_result.penetration_depth_cm << " см\n";
            std::cout << "Скорость: " << (int)final_result.speed << "%\n";
            std::cout << "Удовольствие: " << (int)final_result.pleasure << "%\n";
            std::cout << "Боль: " << (int)final_result.pain << "%\n";
            if (final_result.is_orgasm) {
                std::cout << "💦 ОРГАЗМ! ДА!\n";
            }
            std::cout << "💬 Реакция: \"" << final_result.reaction << "\"\n";
            break;
            
        default:
            break;
    }
    
    std::cout << "\n========================================\n";
}

void IntimacySimulation::selectPosition(int posIndex) {
    if (state != IntimacyState::SelectPosition) return;
    
    switch(posIndex) {
        case 1: current_position = Position::Missionary; break;
        case 2: current_position = Position::Doggy; break;
        case 3: current_position = Position::Cowgirl; break;
        case 4: current_position = Position::Spoon; break;
        case 5: current_position = Position::Standing; break;
        case 6: current_position = Position::SixtyNine; break;
        default:
            std::cout << "❌ Неверный выбор!\n";
            return;
    }
    
    state = IntimacyState::PositionResponse;
}

void IntimacySimulation::confirmPosition(bool accept) {
    if (state != IntimacyState::PositionResponse) return;
    
    if (!accept) {
        std::cout << "\n💬 " << female->getName() << ": \"Извини, но я не хочу в этой позе...\"\n";
        state = IntimacyState::SelectPosition;
        return;
    }
    
    female->applyArousal(10.0f);
    male->changeArousal(10.0f);
    
    state = IntimacyState::SelectHole;
}

void IntimacySimulation::selectHole(int holeIndex) {
    if (state != IntimacyState::SelectHole) return;
    
    PenetrationZone selected_zone;
    switch(holeIndex) {
        case 1: selected_zone = PenetrationZone::Vaginal; break;
        case 2: selected_zone = PenetrationZone::Anal; break;
        case 3: selected_zone = PenetrationZone::Oral; break;
        case 4: selected_zone = PenetrationZone::Clitoral; break;
        case 5: selected_zone = PenetrationZone::Perineal; break;
        default:
            std::cout << "❌ Неверный выбор!\n";
            return;
    }
    
    if (!isZoneAvailable(selected_zone)) {
        std::cout << "❌ Эта зона недоступна!\n";
        return;
    }
    
    current_zone = selected_zone;
    state = IntimacyState::Insertion;
}

void IntimacySimulation::setTargetDepth(float depth) {
    if (state != IntimacyState::Insertion && state != IntimacyState::Penetration) {
        return;
    }
    
    float max_depth = getMaxDepthForZone(current_zone);
    if (max_depth > 0) {
        depth = std::clamp(depth, 0.0f, max_depth);
    }
    
    target_depth_cm = depth;
    current_depth_cm = 0.0f;
    
    if (state == IntimacyState::Insertion) {
        state = IntimacyState::Penetration;
    } else if (state == IntimacyState::Penetration) {
        state = IntimacyState::SelectDepth;
    }
}

void IntimacySimulation::setSpeed(float speed) {
    if (state != IntimacyState::SelectSpeed) return;
    
    penetration_speed = std::clamp(speed, 0.0f, 100.0f);
    
    state = IntimacyState::Action;
    is_action_active = true;
    action_progress = 0.0f;
}

void IntimacySimulation::startAction() {
    if (state != IntimacyState::SelectDepth) {
        return;
    }
    
    state = IntimacyState::SelectSpeed;
}

void IntimacySimulation::calculateFinalResult() {
    final_result.max_depth_cm = getMaxDepthForZone(current_zone);
    final_result.penetration_depth_cm = current_depth_cm;
    final_result.speed = penetration_speed;
    
    float pleasure_mult = getPleasureMultiplier(current_zone, current_depth_cm);
    float base_pleasure = 30.0f + (target_depth_cm / getMaxDepthForZone(current_zone)) * 50.0f;
    final_result.pleasure = std::min(100.0f, base_pleasure * pleasure_mult);
    
    final_result.pain = std::min(100.0f, getPainMultiplier(current_zone, current_depth_cm) * 30.0f);
    
    float orgasm_chance = 0.0f;
    if (final_result.pleasure > 70.0f) {
        orgasm_chance = (final_result.pleasure - 70.0f) * 2.5f;
        if (female->getIntimate().arousal > 60) {
            orgasm_chance *= 1.5f;
        }
        if (female->getIntimate().menstrual_phase == MenstrualPhase::Ovulation) {
            orgasm_chance *= 1.3f;
        }
    }
    final_result.is_orgasm = (rand() % 100) < orgasm_chance;
    
    final_result.reaction = getReaction(final_result.pleasure, final_result.pain, current_zone);
    if (final_result.is_orgasm) {
        final_result.reaction = "💥 О да! Я кончаю!!! 💥";
    }
    
    final_result.zone_name = getZoneName(current_zone);
    final_result.is_complete = true;
}