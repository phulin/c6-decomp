#include "GameEffects/Objects/CombatResults.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"

// Linux XP2 RVA 0x2434eb0
bool GameEffects::Objects::CombatResults::IsFixedLocation() const {
    return true;
}
