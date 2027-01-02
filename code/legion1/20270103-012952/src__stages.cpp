// 三关的敌人配置
//
// 每一关的敌人名单与数值见左侧任务简报的「关卡设计表」。
// 你要自己设计一种数据结构，把三关的配置表达出来。
#include <vector>
#include "army_manager.h"
#include "robot.h"
#include "enemy.h"

namespace abyss {

// 在这里定义三关的配置
void BuildHeroes(ArmyManager& army){
    std::shared_ptr<Warrior> w = std::make_shared<Warrior>("warrior","卡尔文",150,24,2);
    std::shared_ptr<Shield> s = std::make_shared<Shield>("shield","布莱恩",180,11,4);
    std::shared_ptr<Cleric> c = std::make_shared<Cleric>("cleric","艾琳",130,4,0);
    army.Add(w);army.Add(s);army.Add(c);
    w->Announce();s->Announce();c->Announce();
}

void BuildStagesTwo(ArmyManager& army){
    std::shared_ptr<AbyssMage> mage = std::make_shared<AbyssMage>("mage","深渊法师",130,15,0,0.0);
    std::shared_ptr<SkelectionGuard> sg1 = std::make_shared<SkelectionGuard>("sg1","骨甲卫士",75,18,0,0.3);
    std::shared_ptr<SkelectionGuard> sg2 = std::make_shared<SkelectionGuard>("sg2","骨甲卫士",75,18,0,0.3);
    army.Add(mage);army.Add(sg1);army.Add(sg2);
    mage->Announce();sg1->Announce();sg2->Announce();
}

void BuildStagesThree(ArmyManager& army){
    std::shared_ptr<Dragon> dragon = std::make_shared<Dragon>("dragon","深渊巨龙",360,32,0,0.0);
    army.Add(dragon);
    dragon->Announce();
}
}  // namespace abyss
