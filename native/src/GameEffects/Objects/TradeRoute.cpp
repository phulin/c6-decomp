#include "GameCore/Trade/Manager.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23f07a0
GameCore::Game::Instance * TradeRoute::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23f07c0
const GameCore::Game::Instance * TradeRoute::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23f0640
bool GameEffects::Objects::TradeRoute::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23f07e0
GameCore::Trade::Route * TradeRoute::EditRoute() {
    return GameCore::Trade::Manager::Edit().EditRoute(m_OriginCity, m_DestinationCity);
}

// Linux XP2 RVA 0x23f0850
const GameCore::Trade::Route * TradeRoute::GetRoute() const {
    return GameCore::Trade::Manager::Get().GetRoute(m_OriginCity, m_DestinationCity);
}

// Linux XP2 RVA 0x23f08c0
const GameCore::Player::CityID TradeRoute::GetOriginCity() const {
    return m_OriginCity;
}

// Linux XP2 RVA 0x23f0900
const GameCore::Player::CityID TradeRoute::GetDestinationCity() const {
    return m_DestinationCity;
}

// Linux XP2 RVA 0x23f0940
GameCore::Player::Instance * TradeRoute::EditPlayer() {
    return &GameCore::Context::Globals::GetGame()->EditPlayer(m_OriginCity.GetOwner());
}

// Linux XP2 RVA 0x23f0980
const GameCore::Player::Instance * TradeRoute::GetPlayer() const {
    return &GameCore::Context::Globals::GetGame()->GetPlayer(m_OriginCity.GetOwner());
}

} // namespace GameEffects::Objects
