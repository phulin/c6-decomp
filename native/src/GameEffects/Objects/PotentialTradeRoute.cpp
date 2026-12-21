#include "GameCore/Trade/Manager.hpp"
#include "GameEffects/Objects/PotentialTradeRoute.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23eed70
GameCore::Game::Instance * PotentialTradeRoute::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23eed90
const GameCore::Game::Instance * PotentialTradeRoute::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23eec10
bool GameEffects::Objects::PotentialTradeRoute::IsTemporary() const { return true; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23eedb0
GameCore::Trade::Route * PotentialTradeRoute::EditRoute() {
    return GameCore::Trade::Manager::Edit().EditTempRoute(m_OriginCity, m_DestinationCity);
}

// Linux XP2 RVA 0x23eee20
const GameCore::Trade::Route * PotentialTradeRoute::GetRoute() const {
    return GameCore::Trade::Manager::Get().GetTempRoute(m_OriginCity, m_DestinationCity);
}

// Linux XP2 RVA 0x23eee90
const GameCore::Player::CityID PotentialTradeRoute::GetOriginCity() const {
    return m_OriginCity;
}

// Linux XP2 RVA 0x23eeed0
const GameCore::Player::CityID PotentialTradeRoute::GetDestinationCity() const {
    return m_DestinationCity;
}

// Linux XP2 RVA 0x23eef10
GameCore::Player::Instance * PotentialTradeRoute::EditPlayer() {
    return &GameCore::Context::Globals::GetGame()->EditPlayer(m_OriginCity.GetOwner());
}

// Linux XP2 RVA 0x23eef50
const GameCore::Player::Instance * PotentialTradeRoute::GetPlayer() const {
    return &GameCore::Context::Globals::GetGame()->GetPlayer(m_OriginCity.GetOwner());
}

} // namespace GameEffects::Objects
