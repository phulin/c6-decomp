#include "GameCore/AI/BehaviorTree/FindUnitsEvaluator.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d5220
bool FindUnitsEvaluator::ChooseUnitsFrom(std::vector<Unit::Instance*>& availableUnits) {
    if (!m_list.size() && !m_getUpgradeable) return false;
    std::vector<Unit::Instance*> candidates;
    candidates.reserve(availableUnits.size());
    if (!m_list.size()) {
        for (auto* unit : availableUnits)
            if (Unit::Upgrade::Manager::Get(*game.components)->CanUpgrade(unit, true, nullptr))
                candidates.push_back(unit);
        availableUnits = candidates;
        return !availableUnits.empty();
    }

    const std::span rows(m_list.data(), m_list.size());
    for (auto* unit : availableUnits) {
        for (const auto& row : rows) {
            if (int(row.Item) != unit->GetType()) continue;
            candidates.push_back(unit);
            break;
        }
    }
    Unit::Instance* best = nullptr;
    BEHAVIOR_TREE_PRIORITY bestPriority{};
    int bestDistance = 0;
    for (auto* unit : candidates) {
        BEHAVIOR_TREE_PRIORITY priority{};
        for (const auto& row : rows) {
            if (int(row.Item) != unit->GetType()) continue;
            priority = row.Priority;
            break;
        }
        const int distance = game.map->GetPlotDistance(m_location, unit->GetLocation());
        if (!best || priority > bestPriority || (priority == bestPriority && distance < bestDistance)) {
            best = unit;
            bestPriority = priority;
            bestDistance = distance;
        }
    }
    availableUnits.clear();
    availableUnits.push_back(best); // Even a failed type search leaves one null entry.
    return best != nullptr;
}

// Linux XP2 RVA 0x26d7280
FindUnitsEvaluator::FindUnitsEvaluator(const UnitPriorityList& list, const GameCore::PlotCoord& location,
    bool getUpgradeable, const Simulation::Initialization::Initializer& game)
    : m_list(list), m_location(location), m_getUpgradeable(getUpgradeable), game(game) {}

} // namespace GameCore::AI::BehaviorTree
