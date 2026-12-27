#include "Types/Vector.inl"

#include "GameCore/AI/Trade/TradeAiRecruiter.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/Trade/TradeAiRecruiter.cpp.h"

namespace GameCore::AI::Trade {

// Linux XP2 RVA 0x21b6ff0
bool TradeAiRecruiter::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *,
                    ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    // XP2 backs up before erase so the loop increment revisits the shifted unit.
    // Removing the first entry temporarily forms an iterator before begin().
    for (auto it = availableUnits.begin(); it != availableUnits.end(); ++it) {
        const GameCore::Definition::Unit * const & unitDef =
            GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<uint32_t>((*it)->GetType()));

        if (!unitDef->IsMakeTradeRoute() || (*it)->GetTrade().IsOnActiveRoute()) {
            auto cur = it;
            --it;
            availableUnits.erase(cur);
        }
    }

    return availableUnits.size() != 0;
}

} // namespace GameCore::AI::Trade
