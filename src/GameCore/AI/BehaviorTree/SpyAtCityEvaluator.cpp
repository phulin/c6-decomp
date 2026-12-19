#include "GameCore/AI/BehaviorTree/SpyAtCityEvaluator.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

#include <cstdint>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x2704900
SpyAtCityEvaluator::SpyAtCityEvaluator(const GameCore::PlotCoord & destination)
    : m_destination(destination) {}

// Linux XP2 RVA 0x2704a50
bool SpyAtCityEvaluator::ChooseUnitsFrom(std::vector<GameCore::Unit::Instance *> & availableUnits) {
    std::vector<Unit::Instance*> chosen;
    chosen.reserve(availableUnits.size());
    for (auto* unit : availableUnits) {
        if (!unit) continue;
        if (!(unit->GetLocation() == m_destination)) continue;
        if (unit->GetAiController() != UINT32_MAX) continue;
        const auto* grants = unit->roster;
        if (!grants && (Context::Globals::GetContext() || Context::Globals::GetGame())) {
            const auto& owner = Context::Globals::GetPlayer(PlayerTypes{unit->GetOwner()});
            grants = owner.game ? owner.game->grants : nullptr;
        }
        const auto* definition = grants ? unit->GetDefinition(*grants) : nullptr;
        if (definition && Simulation::TeleportOperations::IsSpy(*definition)) {
            chosen.push_back(unit);
            break;
        }
    }
    availableUnits = chosen;
    return !availableUnits.empty();
}

} // namespace GameCore::AI::BehaviorTree
