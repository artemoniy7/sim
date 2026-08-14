#include "RepliesManager.hpp"
#include <fstream>
#include "json.hpp"
#include <iostream>

using json = nlohmann::json;

bool RepliesManager::loadFromFile(const std::string& filename) {
    try {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Не удалось открыть файл: " << filename << std::endl;
            return false;
        }
        
        json data;
        file >> data;
        
        // Парсинг JSON
        if (data.contains("age_groups")) {
            auto& groups = data["age_groups"];
            
            // Для каждой возрастной группы
            for (auto& [groupName, groupData] : groups.items()) {
                AgeGroup group;
                if (groupName == "child") group = AgeGroup::Child;
                else if (groupName == "teen") group = AgeGroup::Teen;
                else if (groupName == "young_adult") group = AgeGroup::YoungAdult;
                else if (groupName == "adult") group = AgeGroup::Adult;
                else if (groupName == "mature") group = AgeGroup::Mature;
                else if (groupName == "senior") group = AgeGroup::Senior;
                else continue;
                
                // Парсинг зон
                if (groupData.contains("zones")) {
                    auto& zonesData = groupData["zones"];
                    
                    for (auto& [zoneName, zoneData] : zonesData.items()) {
                        FemaleZone zone;
                        if (zoneName == "vaginal_entrance") zone = FemaleZone::VaginalEntrance;
                        else if (zoneName == "vaginal_middle") zone = FemaleZone::VaginalMiddle;
                        else if (zoneName == "vaginal_deep") zone = FemaleZone::VaginalDeep;
                        else if (zoneName == "vaginal_fornix") zone = FemaleZone::VaginalFornix;
                        else if (zoneName == "g_spot") zone = FemaleZone::GSpot;
                        else if (zoneName == "clitoris") zone = FemaleZone::VestibularBulbs;
                        else if (zoneName == "anal_sphincter") zone = FemaleZone::AnalSphincter;
                        else if (zoneName == "anal_canal") zone = FemaleZone::AnalCanal;
                        else if (zoneName == "anal_ampulla") zone = FemaleZone::AnalAmpulla;
                        else if (zoneName == "anal_rectum") zone = FemaleZone::AnalRectum;
                        else if (zoneName == "anal_sigmoid") zone = FemaleZone::AnalSigmoid;
                        else if (zoneName == "anal_splenic_flexure") zone = FemaleZone::AnalSplenicFlexure;
                        else if (zoneName == "cervix") zone = FemaleZone::Cervix;
                        else if (zoneName == "uterus") zone = FemaleZone::Uterus;
                        else if (zoneName == "breasts") zone = FemaleZone::Breasts;
                        else if (zoneName == "nipples") zone = FemaleZone::Nipples;
                        else if (zoneName == "ears") zone = FemaleZone::Ears;
                        else if (zoneName == "neck") zone = FemaleZone::Neck;
                        else if (zoneName == "inner_thighs") zone = FemaleZone::InnerThighs;
                        else if (zoneName == "perineum") zone = FemaleZone::PerinealBody;
                        else if (zoneName == "anterior_fornix") zone = FemaleZone::AnteriorFornix;
                        else if (zoneName == "posterior_fornix") zone = FemaleZone::PosteriorFornix;
                        else continue;
                        
                        // Заполнение реплик
                        ZoneReplies zoneReplies;
                        if (zoneData.contains("undeveloped")) {
                            zoneReplies.undeveloped = zoneData["undeveloped"].get<std::vector<std::string>>();
                        }
                        if (zoneData.contains("normal")) {
                            zoneReplies.normal = zoneData["normal"].get<std::vector<std::string>>();
                        }
                        if (zoneData.contains("loves")) {
                            zoneReplies.loves = zoneData["loves"].get<std::vector<std::string>>();
                        }
                        
                        replies[group][zone] = zoneReplies;
                    }
                }
            }
        }
        
        std::cout << "✅ Загружено реплик: " << replies.size() << " возрастных групп\n";
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "❌ Ошибка загрузки JSON: " << e.what() << std::endl;
        return false;
    }
}

std::string RepliesManager::getReply(
    AgeGroup ageGroup,
    FemaleZone zone,
    const std::string& state
) const {
    // Проверка наличия возрастной группы
    auto groupIt = replies.find(ageGroup);
    if (groupIt == replies.end()) {
        return "...";
    }
    
    // Проверка наличия зоны
    auto zoneIt = groupIt->second.find(zone);
    if (zoneIt == groupIt->second.end()) {
        return "...";
    }
    
    const auto& zoneReplies = zoneIt->second;
    const std::vector<std::string>* repliesVector = nullptr;
    
    if (state == "undeveloped") {
        repliesVector = &zoneReplies.undeveloped;
    } else if (state == "normal") {
        repliesVector = &zoneReplies.normal;
    } else if (state == "loves") {
        repliesVector = &zoneReplies.loves;
    } else {
        return "...";
    }
    
    if (repliesVector->empty()) {
        return "...";
    }
    
    // Случайный выбор реплики (используем mutable gen)
    std::uniform_int_distribution<size_t> dist(0, repliesVector->size() - 1);
    return (*repliesVector)[dist(gen)];
}

bool RepliesManager::hasReplies(AgeGroup ageGroup, FemaleZone zone) const {
    auto groupIt = replies.find(ageGroup);
    if (groupIt == replies.end()) return false;
    
    auto zoneIt = groupIt->second.find(zone);
    return zoneIt != groupIt->second.end();
}