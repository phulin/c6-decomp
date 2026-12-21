#include "GameEffects/Objects/UnitDeath.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"

// Linux XP2 RVA 0x2373960
bool GameEffects::Objects::UnitDeath::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x2373460
const GameCore::Game::Instance * UnitDeath::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x2373890
GameCore::Game::Instance * UnitDeath::EditGame() { return GameCore::Context::Globals::EditGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x2373880
bool GameEffects::Objects::UnitDeath::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x2373980
int UnitDeath::GetRandomValue(int index) const {
    return static_cast<unsigned>(index) < 3 ? m_RandNumbers[index] : 100;
}

} // namespace GameEffects::Objects
