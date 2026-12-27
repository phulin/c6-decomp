#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI::BehaviorTree {

struct ProtectUnitData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > UnitList;
    GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> > DamagePercentage;
    int NumUnitsToProtect;
};

} // namespace GameCore::AI::BehaviorTree
