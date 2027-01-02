// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>
#include <algorithm>

#include "unit.h"

namespace abyss {

// 在这里声明你的管理类
class ArmyManager
{
    public:
        void Add(std::shared_ptr<Unit> unit);
        void Del(std::shared_ptr<Unit> unit);
        int AliveEnemy();
        std::shared_ptr<Unit> FindMinEnemy();

        int AliveHero();
        std::shared_ptr<Unit> FindMinHero();
        std::shared_ptr<Unit> FindMaxHero();

        std::vector<std::shared_ptr<Unit>> Army;
};
}  // namespace abyss

#endif  // ARMY_MANAGER_H_
