#include "Types/Vector.inl"

#include "GameCore/AI/HomelandAiRecruiter.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x213d510
bool HomelandAiRecruiter::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *,
                    ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    auto it = availableUnits.begin();
    while (it != availableUnits.end()) {
        const GameCore::Definition::Unit * const & unitDef =
            GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<uint32_t>((*it)->GetType()));

        if (unitDef->IsMakeTradeRoute() || (*it)->IsDelayedDeath()) {
            auto cur = it;
            it = availableUnits.erase(cur);
            continue;
        }

        if ((*it)->GetDefinition()->IsSpy()) {
            auto cur = it;
            availableUnits.erase(cur);
        } else {
            ++it;
        }
    }

    return availableUnits.size() != 0;
}

} // namespace GameCore::AI
