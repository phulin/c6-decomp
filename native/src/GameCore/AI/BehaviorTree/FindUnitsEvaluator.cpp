#include "Types/Vector.inl"

#include "GameCore/AI/BehaviorTree/FindUnitsEvaluator.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d7280
FindUnitsEvaluator::FindUnitsEvaluator(
    const UnitPriorityList & list, const GameCore::PlotCoord & location,
    bool getUpgradeable)
    : m_list(list),
      m_location(location),
      m_getUpgradeable(getUpgradeable) {}

// Linux XP2 RVA 0x26d5220
bool FindUnitsEvaluator::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *,
                    ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    typedef ::Types::Vector<GameCore::Unit::Instance *,
                            ::Types::LinearAlloc::Default<1, 0> > UnitVector;

    if (m_list.size() != 0) {
        UnitVector possibleUnits;
        possibleUnits.reserve(availableUnits.size());

        for (GameCore::Unit::Instance * unitIt : availableUnits) {
            for (BehaviorTreePriority<GameCore::UnitTypes> listIt : m_list) {
                if (listIt.Item == unitIt->GetType()) {
                    possibleUnits.push_back(unitIt);
                    break;
                }
            }
        }

        int bestDistance = 0;
        BEHAVIOR_TREE_PRIORITY bestPriority = BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY;
        GameCore::Unit::Instance * bestUnit = nullptr;

        for (GameCore::Unit::Instance * it : possibleUnits) {
            BEHAVIOR_TREE_PRIORITY curPriority =
                BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY;
            for (BehaviorTreePriority<GameCore::UnitTypes> listIt : m_list) {
                if (listIt.Item == it->GetType()) {
                    curPriority = listIt.Priority;
                    break;
                }
            }

            int curDistance = GameCore::Context::Globals::GetMap()->GetPlotDistance(
                m_location, it->GetLocation());
            if (curPriority > bestPriority || bestUnit == nullptr ||
                (curPriority == bestPriority && curDistance < bestDistance)) {
                bestUnit = it;
                bestPriority = curPriority;
                bestDistance = curDistance;
            }
        }

        availableUnits.clear();
        availableUnits.push_back(bestUnit);
        return bestUnit != nullptr;
    }

    if (m_getUpgradeable) {
        UnitVector upgradeableUnits;
        upgradeableUnits.reserve(availableUnits.size());
        for (GameCore::Unit::Instance * unit : availableUnits) {
            if (GameCore::Unit::Upgrade::Manager::Get().CanUpgrade(
                    unit, true, nullptr)) {
                upgradeableUnits.push_back(unit);
            }
        }
        availableUnits = upgradeableUnits;
        return availableUnits.size() != 0;
    }

    return false;
}

} // namespace GameCore::AI::BehaviorTree
