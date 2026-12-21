#include "GameEffects/Objects/CombatResults.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"

// Linux XP2 RVA 0x2434eb0
bool GameEffects::Objects::CombatResults::IsFixedLocation() const {
    return true;
}

// Linux XP2 RVA 0x2373020
bool GameEffects::Objects::CombatResults::IsTemporary() const { return true; }

// Linux XP2 RVA 0x2373030
const GameCore::Combat::Results * GameEffects::Objects::CombatResults::GetCombatResults() const { return m_CombatResults; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x2373120
int CombatResults::GetRandomValue(int index) const {
    return static_cast<unsigned>(index) < 3 ? m_RandNumbers[index] : 100;
}

} // namespace GameEffects::Objects
