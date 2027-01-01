#include "battle.h"
#include "robot.h"
#include "enemy.h"
#include "stages.h"
#include "report.h"

namespace abyss {

int HeroAttack(Hero hero,Enemy* ENEMY[]);
int ClericAct(Hero* HERO[],Enemy* ENEMY[]);
Enemy* HeroAim(Enemy* ENEMY[]);
int EnemyAttack(Hero* HERO[], Enemy* ENEMY[]);
Hero* EnemyAim(Hero* HERO[]);

// 在这里实现三关的主循环
void RunAllStages()
{
    StageMark(1,"混沌之始");
    Warrior w("Warrior","卡尔文",150,24,2);
    Shield s("Shield","布莱恩",180,11,4);
    Cleric c("Cleric","艾琳",130,4,0);
    Goblin g1("gob1","哥布林",55,16,0,0.0);
    Goblin g2("gob2","哥布林",55,16,0,0.0);
    SkeletionArcher a1("a1","骷髅弓箭手",40,12,0,0.0);
    SkeletionArcher a2("a2","骷髅弓箭手",40,12,0,0.0);
    SkeletionArcher a3("a3","骷髅弓箭手",40,12,0,0.0);
    Hero* HERO[3] = {&w,&s,&c};
    Enemy* ENEMY[5] = {&g1,&g2,&a1,&a2,&a3};

    int res;
    
    while(1){
        int ck_h=0,ck_e=0;// check alive
        ck_h += HeroAttack(*HERO[0],ENEMY);
        ck_h += HeroAttack(*HERO[1],ENEMY);
        ck_h += ClericAct(HERO,ENEMY);
        if (ck_h == 0) {res = -1;break;} 

        ck_e += EnemyAttack(HERO,ENEMY);
        if (ck_e == 0) {res = 1;break;}
    }
    // res结果：-1->lose 1->victory
}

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
                Enemy* target = HeroAim(ENEMY);
                int actual = target->TakeDamage(HERO[2]->Atk());
                Attack(HERO[2]->Id(),target->Id(),actual);
                if(!target->Alive()) {
                    Die(target->Id());
                    target = HeroAim(ENEMY);
                }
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
}  // namespace abyss
