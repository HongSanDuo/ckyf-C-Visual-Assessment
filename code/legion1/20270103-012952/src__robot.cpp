#include "robot.h"
#include "enemy.h"
#include "stages.h"
#include "report.h"
#include "army_manager.h"

namespace abyss {

// 在这里实现三个我方单位
int HeroAttack(Hero hero, Enemy* ENEMY[]);
int ClericAct(Hero* HERO[], Enemy* ENEMY[]);
Enemy* HeroAim(Enemy* ENEMY[]);
std::shared_ptr<Unit> HTarget(ArmyManager& army);
std::shared_ptr<Unit> HealAim(ArmyManager& army);

void Hero::Action(ArmyManager& army){ (void)army;}
    
int HeroAttack(Hero hero,Enemy* ENEMY[]){
    if(hero.Hp() != 0){
        Enemy* target = HeroAim(ENEMY);
        int actual = target->TakeDamage(hero.Atk());
        Attack(hero.Id(),target->Id(),actual);
        if(!target->Alive()) {
            Die(target->Id());
            target = HeroAim(ENEMY);
        }
        return 1;
    } 
    else return 0;
}
int ClericAct(Hero* HERO[],Enemy* ENEMY[]){
    if(HERO[2]->Alive()){
        if(HERO[2]->Hp() != 0){
            int i,max;
            for(i=1,max=0; i<3; i++){
                if(HERO[i]->MaxHp()-HERO[i]->Hp() > HERO[max]->MaxHp() - HERO[max]->Hp())
                    max = i;
            }
            if(HERO[max]->MaxHp() == HERO[max]->Hp()){
                return 1;
            }
            else HERO[max]->Heal(15);
        }return 1;
    }else return 0;
}
Enemy* HeroAim(Enemy* ENEMY[]){
    int i;
    for(i=0; i<5; i++){
        if(ENEMY[i]->Alive())break;
    }
    return ENEMY[i];
}

void Warrior::Action(ArmyManager& army){
    int i = 0;
    if(army.Army[i]->Alive() && ++CountPetrifaction > 2){
        std::shared_ptr<Unit> target = HTarget(army);
        if(target==nullptr)return;
        int actual = target->TakeDamage(army.Army[i]->Atk());
        Attack(army.Army[i]->Id(),target->Id(),actual);
        if(!target->Alive()) Die(target->Id());
    }
}
void Shield::Action(ArmyManager& army){
    int i = 1;
    if(army.Army[i]->Alive() && ++CountPetrifaction > 2){
        std::shared_ptr<Unit> target = HTarget(army);
        if(target == nullptr) return;
        int actual = target->TakeDamage(army.Army[i]->Atk());
        Attack(army.Army[i]->Id(),target->Id(),actual);
        if(!target->Alive()) Die(target->Id());
    }
}
void Cleric::Action(ArmyManager& army){
    int i = 2;
    if(army.Army[i]->Alive() && ++CountPetrifaction > 2){
        std::shared_ptr<Unit> target = HealAim(army);
        if(target == nullptr) return;
        target->Heal(15);
    }
}

std::shared_ptr<Unit> HTarget(ArmyManager& army){
    for(const auto& unit : army.Army ){
        if( !unit->IsHero() && unit->Alive()) return unit;
    }
    return nullptr;
}
std::shared_ptr<Unit> HealAim(ArmyManager& army){
    if(army.Army[1]->Alive()) return army.Army[1];
    else return army.FindMinHero();
}
}  // namespace abyss
