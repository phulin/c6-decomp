#include "Types/Vector.inl"

#include "GameCore/AI/HomelandAiRecruiter.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/HomelandAiRecruiter.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x213d510
bool HomelandAiRecruiter::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *,
                    ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    // XP2 backs up before erase so the loop increment revisits the shifted unit.
    // Removing the first entry temporarily forms an iterator before begin().
    for (auto it = availableUnits.begin(); it != availableUnits.end(); ++it) {
        const GameCore::Definition::Unit * const & unitDef =
            GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<uint32_t>((*it)->GetType()));

        if (unitDef->IsMakeTradeRoute() || (*it)->IsDelayedDeath()) {
            auto cur = it;
            --it;
            availableUnits.erase(cur);
        } else if ((*it)->GetDefinition()->IsSpy()) {
            auto cur = it;
            --it;
            availableUnits.erase(cur);
        }
    }

    return availableUnits.size() != 0;
}

} // namespace GameCore::AI
