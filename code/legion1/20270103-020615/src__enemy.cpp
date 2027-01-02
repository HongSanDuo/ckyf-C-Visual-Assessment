#include "robot.h"
#include "enemy.h"
#include "stages.h"
#include "report.h"
#include "army_manager.h"
namespace abyss {

// 在这里实现所有敌人类型
int EnemyAttack(Hero* HERO[], Enemy* ENEMY[]);
Hero* EnemyAim(Hero* HERO[]);
int Etarget(ArmyManager& army);
void SumSkel(ArmyManager& army);

int EnemyAttack(Hero* HERO[], Enemy* ENEMY[]){
    int alive = 0,i;
    Hero* target = EnemyAim(HERO);
    for (i=0; i<5; i++){
        if(ENEMY[i]->Alive()){
            alive++;
            int actual = target->TakeDamage(ENEMY[i]->Atk());
            Attack(ENEMY[i]->Id(),target->Id(),actual);
            if(!target->Alive()) {
                Die(target->Id());
                target = EnemyAim(HERO);
            } 
        }
    }
    return alive;
}
// 用一个函数更新攻击对象
Hero* EnemyAim(Hero* HERO[]){
    if(HERO[1]->Alive()) return HERO[1];
    else if(HERO[0]->Alive()) return HERO[0];
    else return HERO[2]; 
}

void AbyssMage::Action(ArmyManager& army){
    if(army.Army[3]->Alive()){
        if(rounds >0 && rounds%3 == 0 && army.AliveEnemy() < 5) SumSkel(army);
        else {
            std::shared_ptr<Unit> target = army.Army[Etarget(army)];
            int actual = target->TakeDamage(army.Army[3]->Atk());
            Attack(army.Army[3]->Id(),target->Id(),actual);
            if(!target->Alive()) Die(target->Id());
        }
        army.FindMinEnemy()->Heal(14);
        rounds++;
    }
}

void AbyssMage::SumSkel(ArmyManager& army){
    Summon++;
    std::shared_ptr<SummonSkelection> skel = std::make_shared<SummonSkelection>("skel"+std::to_string(Summon),"召唤骷髅",35,11,0,0.0);
    army.Add(skel);
    skel->Announce();
}

void SkelectionGuard::Action(ArmyManager& army){
    if(army.Army[4]->Alive()){
        std::shared_ptr<Unit> target = army.Army[Etarget(army)];
        int actual = target->TakeDamage(army.Army[4]->Atk());
        Attack(army.Army[4]->Id(),target->Id(),actual);
        if(!target->Alive()) Die(target->Id());
    }
    if(army.Army[5]->Alive()){
        std::shared_ptr<Unit> target = army.Army[Etarget(army)];
        int actual = target->TakeDamage(army.Army[5]->Atk());
        Attack(army.Army[5]->Id(),target->Id(),actual);
        if(!target->Alive()) Die(target->Id());
    }

}


void SummonSkelection::Action(ArmyManager& army,int i){
    if(army.Army[i]->Alive()){
        std::shared_ptr<Unit> target = army.Army[Etarget(army)];
        int actual = target->TakeDamage(army.Army[i]->Atk());
        Attack(army.Army[i]->Id(),target->Id(),actual);
        if(!target->Alive()) Die(target->Id());
    }
}
int Etarget(ArmyManager& army){
    if(army.Army[1]->Alive()) return 1;
    else if(army.Army[0]->Alive()) return 0;
    else return 2;
}

void Dragon::ChangeStage(ArmyManager& army){
    std::static_pointer_cast<Dragon>(army.Army[3])->ChangeAtk(atk[state%3]);
    std::static_pointer_cast<Dragon>(army.Army[3])->ChangePR(PR[state%3]);
    state++;
}

void Dragon::Action(ArmyManager& army){
    if(rounds%4 == 0){
        ChangeStage(army);
        std::shared_ptr<Unit> PetrifactionAim = army.FindMaxHero();
        if(PetrifactionAim != nullptr){
            std::static_pointer_cast<Hero>(PetrifactionAim)->Petrifaction();
        }
    }
    if(ban){
        std::shared_ptr<Unit> target = army.Army[Etarget(army)];
        int actual = target->TakeDamage(army.Army[3]->Atk());
        Attack(army.Army[3]->Id(),target->Id(),actual);
        if(!target->Alive()) Die(target->Id());
    }
    rounds++;
}

void DragonSoul::Action(ArmyManager& army){
    if(army.Army[4]->Alive() && ban){
        std::cout << "龙灵侵蚀!!! 我方全体扣除20hp" << '\n';
        for(int i=0; i<3; i++){
            std::shared_ptr<Unit> target = army.Army[i];
            target->TakeDamage(20);
            if(!target->Alive()) Die(target->Id());
        }
    }
}
}  // namespace abyss
