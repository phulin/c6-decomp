#include "GameCore/AI/HomelandAiRecruiter.hpp"

#include "GameCore/Game/StartingGrants.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x213c9a0
HomelandAiRecruiter::HomelandAiRecruiter() = default;

// Linux XP2 RVA 0x213d510
bool HomelandAiRecruiter::ChooseUnitsFrom(std::vector<GameCore::Unit::Instance *> & availableUnits) {
    std::erase_if(availableUnits, [&](const Unit::Instance* unit) {
        const auto* row = unit->GetDefinition(*grants);
        return row->IsMakeTradeRoute() || unit->operations.IsDelayedDeath() || row->spy;
    });
    return !availableUnits.empty();
}

} // namespace GameCore::AI
