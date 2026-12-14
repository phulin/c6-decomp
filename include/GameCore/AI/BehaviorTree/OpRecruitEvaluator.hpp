#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include <vector>

namespace GameCore::AI::BehaviorTree {

class OpRecruitEvaluator : public GameCore::AI::Control::UnitEvaluator {
public:
    OpRecruitEvaluator(GameCore::AI::Operation::Operation & op, bool ongoing, int range);
    bool ChooseUnitsFrom(std::vector<GameCore::Unit::Instance*>& availableUnits) override;
private:
    GameCore::AI::Operation::Operation & m_operation;  // 0x8
    bool m_ongoingRecruitment;  // 0x10
    int m_range;  // 0x14
};

} // namespace GameCore::AI::BehaviorTree
