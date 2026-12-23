#include "Types/Vector.inl"

#include "GameCore/AI/Trade/TradeAiRecruiter.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::AI::Trade {

// Linux XP2 RVA 0x21b6ff0
bool TradeAiRecruiter::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *,
                    ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    auto it = availableUnits.begin();
    while (it != availableUnits.end()) {
        const GameCore::Definition::Unit * const & unitDef =
            GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<uint32_t>((*it)->GetType()));

        if (!unitDef->IsMakeTradeRoute() || (*it)->GetTrade().IsOnActiveRoute()) {
            auto cur = it;
            it = availableUnits.erase(cur);
        } else {
            ++it;
        }
    }

    return availableUnits.size() != 0;
}

} // namespace GameCore::AI::Trade
