#include "GameEffects/Objects/Governor.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"

// Linux XP2 RVA 0x23ec5d0
bool GameEffects::Objects::Governor::IsFixedLocation() const {
    return false;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ec3a0
GameCore::Player::ComponentID Governor::GetCityComponentId() const {
    const auto* city = GetCity();
    return city ? city->GetComponentID() : GameCore::Player::ComponentID{};
}

// Linux XP2 RVA 0x23ec410
GameCore::Game::Instance * Governor::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23ec430
const GameCore::Game::Instance * Governor::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23ec250
bool GameEffects::Objects::Governor::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23ec260
GameEffects::GovernorSubType GameEffects::Objects::Governor::GetGovernorSubType() const { return m_SubType; }
