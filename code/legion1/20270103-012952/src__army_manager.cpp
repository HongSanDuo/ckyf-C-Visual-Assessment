#include "army_manager.h"
#include "unit.h"

namespace abyss {

// 在这里实现管理类

void ArmyManager::Add(std::shared_ptr<Unit> unit){
    Army.push_back(std::move(unit));
}
void ArmyManager::Del(std::shared_ptr<Unit> unit){
    Army.erase(std::remove(Army.begin(),Army.end(),unit),Army.end());
}

int ArmyManager::AliveEnemy(){
    int count = 0;
    for(const auto& unit : Army){
        if (unit && unit->Alive() && !unit->IsHero()) {
            ++count;
        }
    }
    return count;
}
int ArmyManager::AliveHero(){
    int count = 0;
    for(const auto& unit : Army){
        if (unit && unit->Alive() && unit->IsHero()) {
            ++count;
        }
    }
    return count;
}

std::shared_ptr<Unit> ArmyManager::FindMinEnemy(){
    std::shared_ptr<Unit> weakest = nullptr;
    int minHp = 200;

    for (const auto& unit : Army) {
        if (!unit || !unit->Alive() || unit->IsHero()) continue;
        int hp = unit->Hp();
        if (hp < minHp) {
            minHp = hp;
            weakest = unit;
        }
    }
    return weakest;
}
std::shared_ptr<Unit> ArmyManager::FindMinHero(){
    std::shared_ptr<Unit> weakest = nullptr;
    int minHp = 200;

    for (const auto& unit : Army) {
        if (!unit || !unit->Alive() || !unit->IsHero() || unit->Hp() == unit->MaxHp()) continue;
        int hp = unit->Hp();
        if (hp < minHp) {
            minHp = hp;
            weakest = unit;
        }
    }
    return weakest;
}
std::shared_ptr<Unit> ArmyManager::FindMaxHero(){
    std::shared_ptr<Unit> strong = nullptr;
    int maxHp = 0;

    for(const auto& unit : Army) {
        if(!unit || !unit->Alive() || !unit->IsHero()) continue;
        int hp = unit->Hp();
        if(hp > maxHp) {
            maxHp = hp;
            strong = nullptr;
        }
    }
    return strong;
}
}  // namespace abyss
