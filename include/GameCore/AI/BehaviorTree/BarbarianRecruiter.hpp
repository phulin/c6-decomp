#pragma once

#include "GameCore/AI/Control/UnitEvaluator.hpp"

#include <array>
#include <string>

namespace c6 { struct BarbarianManager; }

namespace GameCore::AI::BehaviorTree {

class BarbarianRecruiter : public Control::UnitEvaluator {
public:
    using TagList = std::vector<std::string>;
    BarbarianRecruiter(const c6::BarbarianManager&, int tribe, unsigned melee, unsigned ranged,
                       unsigned siege, unsigned support, Definition::BarbarianAttackForceReference def);
    ~BarbarianRecruiter();
    bool ChooseUnitsFrom(std::vector<Unit::Instance*>& availableUnits) override;
    const TagList& GetNeededUnitTags();

private:
    int m_tribe;
    std::array<unsigned, 4> m_counts;
    Definition::BarbarianAttackForceReference m_attackDef;
    TagList m_neededTags;
    const c6::BarbarianManager& manager;
};

} // namespace GameCore::AI::BehaviorTree
