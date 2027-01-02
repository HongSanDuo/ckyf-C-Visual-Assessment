// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"

namespace abyss {

// 在这里声明你的敌人类型
class Enemy : public Unit
{
    public:
        Enemy(const std::string& id, const std::string& name, int hp, int atk,int armor, double PR)
        : Unit(std::move(id),std::move(name),hp,atk),armor_(armor),PR_(PR) {}

        bool IsHero() const override { return false; }
        int Power() const override { return atk_; }
        
        int TakeDamage(int damage) override {
            const int actual = std::min((int)(damage*(1.0-PR_)), hp_);
            hp_ -= actual;
            return actual;
        }

    protected:
    double PR_;
    int armor_;
};

class Goblin : public Enemy
{
    public:
        Goblin(const std::string& id, const std::string& name, int hp, int atk,int armor, double PR)
        : Enemy(std::move(id),std::move(name),hp,atk,armor,PR) {}
};

class SkeletionArcher : public Enemy
{
    public:
        SkeletionArcher(const std::string& id, const std::string& name, int hp, int atk,int armor, double PR)
        : Enemy(std::move(id),std::move(name),hp,atk,armor,PR) {}
};

class AbyssMage : public Enemy
{
    public:
        AbyssMage(const std::string& id, const std::string& name, int hp, int atk, int armor, double PR)
        : Enemy(std::move(id),std::move(name),hp,atk,armor,PR) {}

        void Action(ArmyManager& army);
        void SumSkel(ArmyManager& army);
    
        int rounds=0;
        int Summon=0;    
};

class SkelectionGuard : public Enemy
{
    public:
        SkelectionGuard(const std::string& id, const std::string& name, int hp, int atk, int armor, double PR)
        : Enemy(std::move(id),std::move(name),hp,atk,armor,PR) {}

        void Action(ArmyManager& army) ;
};

class SummonSkelection : public Enemy
{
    public:
        SummonSkelection(const std::string& id, const std::string& name, int hp, int atk, int armor, double PR)
        : Enemy(std::move(id),std::move(name),hp,atk,armor,PR) {}

    void Action(ArmyManager& army,int i) ;
};

class Dragon : public Enemy
{
    public:
        Dragon(const std::string& id, const std::string& name, int hp, int atk, int armor,double PR)
        : Enemy(std::move(id),std::move(name),hp,atk,armor,PR) {}

        void Action(ArmyManager& army);
        void ChangeStage(ArmyManager& army);
        void ChangeAtk(int& atk){atk_=atk;}
        void ChangePR(double& PR){PR_=PR;}

        int ban=1; // 龙灵生成后 ban = 0;
        int rounds=0;
        int state = 0;
        int atk[3]={22,48,32};
        double PR[3]={0.5,0.0,0.3};
};

class DragonSoul : public Enemy
{
    public:
        DragonSoul(const std::string& id, const std::string& name, int hp, int atk, int armor,double PR)
        : Enemy(std::move(id),std::move(name),hp,atk,armor,PR) {}

        void Action(ArmyManager& army);

        int ban=1;
};
}  // namespace abyss

#endif  // ENEMY_H_
