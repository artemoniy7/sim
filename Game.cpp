#include "Game.hpp"
#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>
#include <random>
#include <algorithm>

Game::Game() {
    last_update = std::chrono::system_clock::now();
}

Game::~Game() {
    shutdown();
}

bool Game::init() {
    // Загружаем реплики
    if (!replies.loadFromFile("replies.json")) {
        std::cout << "⚠️ Не удалось загрузить реплики. Использую стандартные.\n";
    }
    
    // Создаём персонажей
    if (!createCharacters()) {
        return false;
    }
    
    state = GameState::Simulation;
    std::cout << "✅ Игра инициализирована!\n";
    return true;
}

void Game::shutdown() {
    delete male;
    delete female;
    male = nullptr;
    female = nullptr;
}

bool Game::createCharacters() {
    std::cout << "\n=== СОЗДАНИЕ ПЕРСОНАЖЕЙ ===\n";
    
    // Мужчина
    std::string name;
    int age;
    
    std::cout << "Введите имя мужчины: ";
    std::getline(std::cin, name);
    if (name.empty()) name = "Алексей";
    
    std::cout << "Введите возраст мужчины (18-60): ";
    std::cin >> age;
    std::cin.ignore();
    age = std::clamp(age, 18, 60);
    
    male = new Character(name, age);
    
    // Женщина
    std::string fname;
    int fage;
    
    std::cout << "Введите имя женщины: ";
    std::getline(std::cin, fname);
    if (fname.empty()) fname = "Анна";
    
    std::cout << "Введите возраст женщины (12-50): ";
    std::cin >> fage;
    std::cin.ignore();
    fage = std::clamp(fage, 12, 50);
    
    female = new FemaleCharacter(fname, fage);
    
    std::cout << "\n✅ Персонажи созданы!\n";
    return true;
}

void Game::run() {
    std::cout << "\n=== НАЧАЛО ИГРЫ ===\n";
    std::cout << "День " << day << ", " << getTimeString() << "\n\n";
    
    while (state != GameState::Exit) {
        // Вычисляем deltaTime
        auto now = std::chrono::system_clock::now();
        float deltaTime = std::chrono::duration<float>(now - last_update).count();
        last_update = now;
        
        // Ограничиваем deltaTime
        deltaTime = std::min(deltaTime, 0.1f);
        
        // Обновляем
        update(deltaTime);
        
        // Отрисовываем
        render();
        
        // Обработка ввода
        handleInput();
        
        // Небольшая задержка
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void Game::update(float deltaTime) {
    if (state == GameState::Paused) return;
    
    // Обновляем время
    updateTime();
    
    // Обработка действия
    if (is_action_active) {
        action_timer -= deltaTime * game_speed;
        if (action_timer <= 0.0f) {
            processAction();
            is_action_active = false;
            action_timer = 0.0f;
        }
    }
    
    // Восстановление энергии
    if (current_action == Action::Sleep) {
        float recovery = deltaTime * 5.0f * game_speed;
        male->setEnergy(std::min(100.0f, male->getBasic().energy + recovery));
        female->applyArousal(-recovery * 0.1f);
    }
    
    // Естественное снижение возбуждения
    if (current_action != Action::Foreplay && 
        current_action != Action::VaginalSex && 
        current_action != Action::AnalSex) {
        male->changeArousal(-deltaTime * 0.5f);
        female->applyArousal(-deltaTime * 0.3f);
    }
    
    // Обновляем статистику
    updateStats();
    
    // Проверяем события
    checkEvents();
}

void Game::render() const {
    // Для Windows используем cls, для Linux clear
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
    
    std::cout << "========================================\n";
    std::cout << "   СИМУЛЯТОР ЖИЗНИ v0.2\n";
    std::cout << "========================================\n";
    std::cout << "День " << day << ", " << getTimeString();
    if (state == GameState::Paused) std::cout << " [ПАУЗА]";
    std::cout << "\n";
    std::cout << std::string(40, '-') << "\n\n";
    
    // Статус мужчины
    if (male) {
        auto& m = male->getBasic();
        auto& mi = male->getIntimate();
        std::cout << "👨 " << male->getName() << " (" << male->getAge() << " лет)\n";
        std::cout << "  ❤️ Здоровье: " << (int)m.health << "%  ⚡ Энергия: " << (int)m.energy << "%\n";
        std::cout << "  😊 Настроение: " << (int)m.mood << "%  🔥 Возбуждение: " << (int)mi.arousal << "%\n";
        std::cout << "  📏 " << mi.penis_length << " см x " << mi.penis_girth << " см\n";
    }
    
    std::cout << "\n";
    
    // Статус женщины
    if (female) {
        auto& f = female->getIntimate();
        std::cout << "👩 " << female->getName() << " (" << female->getAge() << " лет) - ";
        std::cout << ageGroupToString(female->getAgeGroup()) << "\n";
        std::cout << "  🔥 Возбуждение: " << (int)f.arousal << "%  💧 Смазка: " << f.lubrication_amount << " мл\n";
        std::cout << "  📅 Цикл: " << phaseToString(f.menstrual_phase) << " (день " << f.cycle_day << ")\n";
        std::cout << "  🍼 Грудь: " << (int)f.breast_volume << " мл  💪 Тонус: " << (int)f.vaginal_tightness << "\n";
        std::cout << "  🌸 Клитор: " << (int)f.clitoris_state << "  🍑 Оргазмов: " << f.orgasm_count << "\n";
    }
    
    std::cout << "\n" << std::string(40, '-') << "\n";
    
    // Текущее действие
    std::cout << "🎯 Действие: " << getActionDescription(current_action);
    if (is_action_active) {
        std::cout << " [" << (int)(action_timer * 10) / 10.0f << "s]";
    }
    std::cout << "\n";
    
    // Статистика
    std::cout << "📊 Взаимодействий: " << total_interactions;
    std::cout << "  💦 Оргазмов: " << total_orgasms << "\n";
    std::cout << "⭐ Удовольствие: " << (int)total_pleasure << "\n";
    
    std::cout << "\n========================================\n";
    std::cout << "[1]Прелюдия [2]Вагинал [3]Анал [4]Орал\n";
    std::cout << "[5]Массаж [6]Спать [7]Пауза [0]Выход\n";
    std::cout << "========================================\n";
    std::cout << "> ";
    std::cout.flush();
}

void Game::handleInput() {
    std::string input;
    std::getline(std::cin, input);
    
    if (input.empty()) return;
    
    char key = input[0];
    
    switch(key) {
        case '1': setAction(Action::Foreplay); break;
        case '2': setAction(Action::VaginalSex); break;
        case '3': setAction(Action::AnalSex); break;
        case '4': setAction(Action::OralSex); break;
        case '5': setAction(Action::Caress); break;
        case '6': setAction(Action::Sleep); break;
        case '7': togglePause(); break;
        case '0': state = GameState::Exit; break;
        default: break;
    }
}

void Game::setAction(Action action) {
    if (current_action == action && is_action_active) {
        return;
    }
    
    // Проверка возможности
    if (action == Action::VaginalSex || 
        action == Action::AnalSex || 
        action == Action::OralSex) {
        auto restrictions = female->getAgeRestrictions();
        if (!restrictions.can_penetrate_vaginal && action == Action::VaginalSex) {
            std::cout << "\n⚠️ " << female->getName() << " слишком юна для этого!\n";
            return;
        }
        if (!restrictions.can_penetrate_anal && action == Action::AnalSex) {
            std::cout << "\n⚠️ " << female->getName() << " слишком юна для этого!\n";
            return;
        }
    }
    
    current_action = action;
    is_action_active = true;
    action_timer = 3.0f + (rand() % 3); // 3-5 секунд
    
    // Специальная логика для сна
    if (action == Action::Sleep) {
        action_timer = 60.0f; // 60 секунд = 8 часов игрового времени
    }
}

void Game::processAction() {
    if (!male || !female) return;
    
    total_interactions++;
    
    auto& m = male->getIntimate();
    auto& f = female->getIntimate();
    auto& m_basic = male->getBasic();
    
    float male_pleasure = 0.0f;
    float female_pleasure = 0.0f;
    std::string reaction;
    
    // Модификатор от фазы цикла
    float cycle_mod = 1.0f;
    if (f.menstrual_phase == MenstrualPhase::Ovulation) cycle_mod = 1.3f;
    else if (f.menstrual_phase == MenstrualPhase::Menstrual) cycle_mod = 0.6f;
    
    // Модификатор от настроения
    float mood_mod = m_basic.mood / 100.0f;
    
    // Возрастная группа для реплик
    AgeGroup ageGroup = female->getAgeGroup();
    
    switch(current_action) {
        case Action::Foreplay: {
            // Прелюдия - стимуляция эрогенных зон
            std::vector<FemaleZone> zones = {
                FemaleZone::Ears, FemaleZone::Neck, 
                FemaleZone::Breasts, FemaleZone::Nipples,
                FemaleZone::InnerThighs
            };
            
            FemaleZone zone = zones[rand() % zones.size()];
            auto result = female->stimulateZone(zone, 0.0f, 0.0f, 30.0f, 60.0f, 0.0f);
            
            female_pleasure = result.pleasure * 0.5f;
            
            // Получаем реплику
            std::string state = result.pleasure > 60 ? "loves" : "normal";
            reaction = replies.getReply(ageGroup, zone, state);
            if (reaction.empty() || reaction == "...") {
                reaction = result.vocalization;
            }
            
            male->changeArousal(15.0f * mood_mod);
            female->applyArousal(15.0f * cycle_mod * mood_mod);
            
            break;
        }
        
        case Action::VaginalSex: {
            // Вагинальный секс
            float depth = male->getIntimate().penis_length * 0.7f;
            float girth = male->getIntimate().penis_girth / 2.0f;
            
            auto restrictions = female->getAgeRestrictions();
            depth = std::min(depth, (float)restrictions.max_penetration_depth_cm);
            
            float lube = f.lubrication_amount;
            if (lube < 3.0f) lube = 5.0f;
            
            auto result = female->stimulateZone(
                FemaleZone::VaginalEntrance,
                depth, girth, 50.0f, 120.0f, lube
            );
            
            female_pleasure = result.pleasure;
            
            std::string state = result.pleasure > 70 ? "loves" : 
                               (result.pleasure > 30 ? "normal" : "undeveloped");
            reaction = replies.getReply(ageGroup, FemaleZone::VaginalEntrance, state);
            if (reaction.empty() || reaction == "...") {
                reaction = result.vocalization;
            }
            
            if (result.is_orgasmic) {
                total_orgasms++;
                female->triggerOrgasm();
            }
            
            male->changeArousal(30.0f * mood_mod);
            female->applyArousal(20.0f * cycle_mod * mood_mod);
            male->applyStaminaCost(20.0f);
            
            break;
        }
        
        case Action::AnalSex: {
            float depth = male->getIntimate().penis_length * 0.6f;
            float girth = male->getIntimate().penis_girth / 2.0f;
            
            auto restrictions = female->getAgeRestrictions();
            depth = std::min(depth, (float)restrictions.max_penetration_depth_cm);
            
            float lube = 8.0f + (rand() % 5);
            
            auto result = female->stimulateZone(
                FemaleZone::AnalSphincter,
                depth, girth, 30.0f, 120.0f, lube
            );
            
            female_pleasure = result.pleasure * 0.8f;
            
            std::string state = result.pleasure > 60 ? "loves" : 
                               (result.pleasure > 20 ? "normal" : "undeveloped");
            reaction = replies.getReply(ageGroup, FemaleZone::AnalCanal, state);
            if (reaction.empty() || reaction == "...") {
                reaction = result.vocalization;
            }
            
            if (result.is_orgasmic) {
                total_orgasms++;
                female->triggerOrgasm();
            }
            
            male->changeArousal(25.0f * mood_mod);
            female->applyArousal(15.0f * cycle_mod * mood_mod);
            male->applyStaminaCost(25.0f);
            
            break;
        }
        
        case Action::OralSex: {
            auto result = female->stimulateZone(
                FemaleZone::GSpot, 3.0f, 1.5f, 50.0f, 60.0f, 2.0f
            );
            
            female_pleasure = result.pleasure * 0.8f;
            
            std::string state = result.pleasure > 60 ? "loves" : "normal";
            reaction = replies.getReply(ageGroup, FemaleZone::GSpot, state);
            if (reaction.empty() || reaction == "...") {
                reaction = result.vocalization;
            }
            
            if (result.is_orgasmic) {
                total_orgasms++;
                female->triggerOrgasm();
            }
            
            male->changeArousal(20.0f * mood_mod);
            female->applyArousal(25.0f * cycle_mod * mood_mod);
            male->applyStaminaCost(15.0f);
            
            break;
        }
        
        case Action::Caress: {
            female_pleasure = 20.0f + (rand() % 20);
            reaction = "Ммм... приятно...";
            male->changeArousal(5.0f);
            female->applyArousal(10.0f * cycle_mod);
            
            break;
        }
        
        case Action::Sleep: {
            male->setEnergy(100.0f);
            male->setMood(std::min(100.0f, male->getBasic().mood + 20.0f));
            female->applyArousal(-50.0f);
            day++;
            hour = 6;
            time = TimeOfDay::Morning;
            reaction = "Доброе утро!";
            
            break;
        }
        
        default: break;
    }
    
    // Общее удовольствие
    total_pleasure += (male_pleasure + female_pleasure) * 0.5f;
    
    // Вербальная реакция
    if (!reaction.empty() && reaction != "...") {
        std::cout << "\n💬 " << female->getName() << ": \"" << reaction << "\"\n";
    }
    
    // Проверка оргазма мужчины
    if (m.arousal > 80 && (current_action == Action::VaginalSex || 
                           current_action == Action::AnalSex)) {
        if (rand() % 100 < 40) {
            male->triggerOrgasm();
            total_orgasms++;
            std::cout << "💦 " << male->getName() << " кончил!\n";
        }
    }
    
    // Эффект от оргазма
    if (female_pleasure > 80) {
        male->setMood(std::min(100.0f, male->getBasic().mood + 10.0f));
        female->applyArousal(5.0f);
    }
}

void Game::updateTime() {
    static float time_accumulator = 0.0f;
    time_accumulator += 0.1f;
    
    if (time_accumulator >= 1.0f) {
        time_accumulator = 0.0f;
        hour++;
        
        if (hour >= 24) {
            hour = 0;
            day++;
        }
        
        if (hour >= 6 && hour < 10) time = TimeOfDay::Morning;
        else if (hour >= 10 && hour < 16) time = TimeOfDay::Day;
        else if (hour >= 16 && hour < 21) time = TimeOfDay::Evening;
        else time = TimeOfDay::Night;
        
        if (hour % 2 == 0) {
            male->setEnergy(std::min(100.0f, male->getBasic().energy + 1.0f));
            male->changeArousal(-2.0f);
            female->applyArousal(-1.0f);
        }
    }
}

void Game::updateStats() {
    static float stat_timer = 0.0f;
    stat_timer += 0.1f;
    
    if (stat_timer >= 5.0f) {
        stat_timer = 0.0f;
        
        if (female->getIntimate().fertility_chance > 20 && 
            (current_action == Action::VaginalSex || 
             current_action == Action::Foreplay)) {
            if (rand() % 100 < 5) {
                // Событие беременности (закомментировано)
            }
        }
    }
}

void Game::checkEvents() {
    if (rand() % 1000 < 2) {
        std::vector<std::string> events = {
            "📱 Пришло сообщение от подруги",
            "🌧️ Начался дождь",
            "📺 По телевизору интересный фильм",
            "🍕 Заказали пиццу",
            "💡 Отключили свет"
        };
        std::cout << "\n✨ " << events[rand() % events.size()] << "\n";
    }
}

std::string Game::getActionDescription(Action action) const {
    switch(action) {
        case Action::Idle: return "Ожидание";
        case Action::Talk: return "Разговор";
        case Action::Caress: return "Ласки";
        case Action::Kiss: return "Поцелуи";
        case Action::Foreplay: return "Прелюдия 🔥";
        case Action::VaginalSex: return "Вагинальный секс 💕";
        case Action::AnalSex: return "Анальный секс 🔞";
        case Action::OralSex: return "Оральный секс 👅";
        case Action::Masturbate: return "Мастурбация";
        case Action::Sleep: return "Сон 💤";
        case Action::Eat: return "Еда 🍽️";
        case Action::Work: return "Работа 💼";
        case Action::Rest: return "Отдых 🌴";
        default: return "Неизвестно";
    }
}

std::string Game::getTimeString() const {
    std::string result = std::to_string(hour) + ":00";
    switch(time) {
        case TimeOfDay::Morning: return result + " (Утро)";
        case TimeOfDay::Day: return result + " (День)";
        case TimeOfDay::Evening: return result + " (Вечер)";
        case TimeOfDay::Night: return result + " (Ночь)";
        default: return result;
    }
}

void Game::togglePause() {
    if (state == GameState::Paused) {
        state = GameState::Simulation;
        std::cout << "\n▶️ Игра возобновлена\n";
    } else {
        state = GameState::Paused;
        std::cout << "\n⏸️ Игра на паузе\n";
    }
}

bool Game::saveGame(const std::string& filename) {
    std::cout << "💾 Сохранение игры...\n";
    return true;
}

bool Game::loadGame(const std::string& filename) {
    std::cout << "📂 Загрузка игры...\n";
    return true;
}