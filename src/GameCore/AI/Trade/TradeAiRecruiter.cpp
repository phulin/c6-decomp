#include "GameCore/AI/Trade/TradeAiRecruiter.hpp"

#include "GameCore/Game/StartingGrants.hpp"

namespace GameCore::AI::Trade {

// Linux XP2 RVA 0x21b6ed0
TradeAiRecruiter::TradeAiRecruiter() = default;

// Linux XP2 RVA 0x21b6ff0
bool TradeAiRecruiter::ChooseUnitsFrom(std::vector<Unit::Instance*>& availableUnits) {
    std::erase_if(availableUnits, [this](const auto* unit) {
        const auto* definition = unit->GetDefinition(*grants);
        return !definition || !definition->IsMakeTradeRoute() || unit->GetTrade().IsOnActiveRoute(routes);
    });
    return !availableUnits.empty();
}

} // namespace GameCore::AI::Trade
