// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"

namespace abyss {

// 在这里声明你的三个我方单位类
class Hero : public Unit
{
    public:
        Hero(const std::string& id, const std::string& name, int hp, int atk, int armor)
        : Unit(std::move(id),std::move(name),hp,atk),armor_(armor) {}

        bool IsHero() const override { return true; }
        int Power() const override { return atk_; }
        void OnTurn(BattleContext& ctx) override {
            (void)ctx;
        }
        int TakeDamage(int damage) override {
            const int actual = std::min((damage-armor_),hp_);
            hp_ -= actual;
            return actual;
        }

    protected:
        int  armor_;
};

class Warrior : public Hero
{
    public:
        Warrior(const std::string& id, const std::string& name, int hp, int atk, int armor)
        : Hero(std::move(id),std::move(name),hp,atk,armor) {}
};

class Shield : public Hero
{
    public:
        Shield(const std::string& id, const std::string& name, int hp, int atk, int armor)
        : Hero(std::move(id),std::move(name),hp,atk,armor) {}
};

class Cleric : public Hero
{
    public:
        Cleric(const std::string& id, const std::string& name, int hp, int atk, int armor)
        : Hero(std::move(id),std::move(name),hp,atk,armor) {}
};
}  // namespace abyss

#endif  // ROBOT_H_
