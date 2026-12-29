#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_PotentialTradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Objects/PotentialTradeRoute.cpp.h"
#include <sstream>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ee650
PotentialTradeRoute::PotentialTradeRoute(const GameCore::Player::CityID& start, const GameCore::Player::CityID& end) {
    m_OriginCity = start;
    m_DestinationCity = end;
}

// Linux XP2 RVA 0x23ee760
std::string PotentialTradeRoute::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_POTENTIAL_TRADEROUTE";
}

// Linux XP2 RVA 0x23ee7a0
std::string PotentialTradeRoute::GetName() const {
    const auto* origin = GameCore::City::CManager::GetCity(m_OriginCity);
    const auto* destination = GameCore::City::CManager::GetCity(m_DestinationCity);
    if (!origin || !destination) return "Unknown Potential Trade Route";
    return std::string(origin->GetName()) + ", " + destination->GetName() + " Potential TradeRoute";
}

// Linux XP2 RVA 0x23eef90
const GameCore::PlayerTypes PotentialTradeRoute::GetPlayerId() const {
    return m_OriginCity.GetOwner();
}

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

// Linux XP2 RVA 0x23ee740
static const GameEffects::ModifierObjectTypeId PotentialTradeRoute_TypeId = {0x46211e2a, 0xd4cc, 0x4c46, {0xb9, 0x29, 0xd1, 0xff, 0xe4, 0xb3, 0x83, 0xbc}};
GameEffects::ModifierObjectTypeId PotentialTradeRoute::GetTypeId() const {
    return PotentialTradeRoute_TypeId;
}

// Linux XP2 RVA 0x23ee940
IModifierObjectInterface* PotentialTradeRoute::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == ITradeRouteInterface::GetInterfaceTypeId())
        return static_cast<ITradeRouteInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId())
        return static_cast<IPlayerInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(PotentialTradeRoute::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23eec20
bool PotentialTradeRoute::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == PotentialTradeRoute::GetTypeId()))
        return rhs.GetTypeId() < PotentialTradeRoute::GetTypeId();
    const auto& other = static_cast<const PotentialTradeRoute&>(rhs);
    if (m_OriginCity < other.m_OriginCity) return true;
    return m_OriginCity == other.m_OriginCity && m_DestinationCity < other.m_DestinationCity;
}

// Linux XP2 RVA 0x23eecf0
bool PotentialTradeRoute::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == PotentialTradeRoute::GetTypeId()))
        return false;
    const auto& other = static_cast<const PotentialTradeRoute&>(rhs);
    return m_OriginCity == other.m_OriginCity &&
           m_DestinationCity == other.m_DestinationCity;
}

// Linux XP2 RVA 0x23eea30
std::string PotentialTradeRoute::ToString() const {
    const auto* origin = GameCore::City::CManager::GetCity(m_OriginCity);
    const auto* destination = GameCore::City::CManager::GetCity(m_DestinationCity);
    if (origin && destination) {
        std::stringstream text;
        text << "Potential Trade Route between: " << origin->GetName() << " and " << destination->GetName();
        return text.str();
    }
    return "Unknown Potential Trade Route";
}

} // namespace GameEffects::Objects
