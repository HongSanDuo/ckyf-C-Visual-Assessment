// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"
#include "army_manager.h"

namespace abyss {

// 在这里声明你的三个我方单位类
class Hero : public Unit
{
    public:
        Hero(const std::string& id, const std::string& name, int hp, int atk, int armor)
        : Unit(std::move(id),std::move(name),hp,atk),armor_(armor) {}

        bool IsHero() const override { return true; }
        int Power() const override { return atk_; }
        int TakeDamage(int damage) override {
            const int actual = std::min((damage-armor_),hp_);
            hp_ -= actual;
            return actual;
        }
        virtual void Action(ArmyManager& army) ;
        void Petrifaction(){ CountPetrifaction = 0; }
        void UnPetrifaction(){ CountPetrifaction = 2; }

    protected:
        int  armor_;
        int CountPetrifaction = 2;
};

class Warrior : public Hero
{
    public:
        Warrior(const std::string& id, const std::string& name, int hp, int atk, int armor)
        : Hero(std::move(id),std::move(name),hp,atk,armor) {}

        void Action(ArmyManager& army) ;
};

class Shield : public Hero
{
    public:
        Shield(const std::string& id, const std::string& name, int hp, int atk, int armor)
        : Hero(std::move(id),std::move(name),hp,atk,armor) {}

        void Action(ArmyManager& army) ;
};

class Cleric : public Hero
{
    public:
        Cleric(const std::string& id, const std::string& name, int hp, int atk, int armor)
        : Hero(std::move(id),std::move(name),hp,atk,armor) {}
        
        void Action(ArmyManager& army) ;
};
}  // namespace abyss

#endif  // ROBOT_H_
