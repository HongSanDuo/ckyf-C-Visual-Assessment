#include "battle.h"
#include "robot.h"
#include "enemy.h"
#include "stages.h"
#include "report.h"
#include "army_manager.h"

namespace abyss {

int HeroAttack(Hero hero,Enemy* ENEMY[]);
int ClericAct(Hero* HERO[],Enemy* ENEMY[]);
Enemy* HeroAim(Enemy* ENEMY[]);
int EnemyAttack(Hero* HERO[], Enemy* ENEMY[]);
Hero* EnemyAim(Hero* HERO[]);
void BuildHeroes(ArmyManager& army);
void BuildStagesTwo(ArmyManager& army);
void BuildStagesThree(ArmyManager& army);

// 在这里实现三关的主循环
void RunAllStages()
{
    StageMark(1,"混沌之始");
    {
        Warrior w("warrior","卡尔文",150,24,2);
        Shield s("shield","布莱恩",180,11,4);
        Cleric c("cleric","艾琳",130,4,0);
        Goblin g1("gob1","哥布林",55,16,0,0.0);
        Goblin g2("gob2","哥布林",55,16,0,0.0);
        SkeletionArcher a1("a1","骷髅弓箭手",40,12,0,0.0);
        SkeletionArcher a2("a2","骷髅弓箭手",40,12,0,0.0);
        SkeletionArcher a3("a3","骷髅弓箭手",40,12,0,0.0);
        Hero* HERO[3] = {&w,&s,&c};
        Enemy* ENEMY[5] = {&g1,&g2,&a1,&a2,&a3};
        for(int i=0; i<3; i++){
            HERO[i]->Announce();
        }
        for(int i=0; i<5; i++){
            ENEMY[i]->Announce();
        }
 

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
        // res结果：-1->LOSE 1->WIN
    }
    StageMark(2,"深渊召唤");    
    {
        ArmyManager army;
        BuildHeroes(army);
        BuildStagesTwo(army);
        
        int i,res,rounds=0;
        while(1){
            for(i=0; i<3; i++){
                std::static_pointer_cast<Hero>(army.Army[i])->Action(army);
            }
            if (army.AliveEnemy()==0) {res=1; break;}
            
            std::static_pointer_cast<AbyssMage>(army.Army[3])->Action(army);
            std::static_pointer_cast<SkelectionGuard>(army.Army[4])->Action(army);
            for(i=6; i < static_cast<int>(army.Army.size()); ++i){
                std::static_pointer_cast<SummonSkelection>(army.Army[i])->Action(army,i);
            }
            if(army.AliveHero()==0) {res =-1; break;}
        }
    }
    StageMark(3,"深渊巨龙");
    {
        ArmyManager army;
        BuildHeroes(army);
        BuildStagesThree(army);

        int i,res,mark=0;
        while(1){
            for(i=0; i<3; i++){
                std::static_pointer_cast<Hero>(army.Army[i])->Action(army);
            }
            if (army.AliveEnemy()==0) {res=1; break;}
            if(!mark && army.Army[3]->Hp() <= 90){
                std::shared_ptr<DragonSoul> ds = std::make_shared<DragonSoul>("soul","龙灵",90,28,0,0.3);
                std::static_pointer_cast<Dragon>(army.Army[3])->ban = 0;
                army.Add(ds);
                ds->Announce();
                mark = 1;
                army.Army[3]->Heal(500);    
            }

            std::static_pointer_cast<Dragon>(army.Army[3])->Action(army);
            if(mark)std::static_pointer_cast<DragonSoul>(army.Army[4])->Action(army);
            if (army.AliveHero()==0) {res=1; break;}
            
        }
    }
}




}  // namespace abyss
