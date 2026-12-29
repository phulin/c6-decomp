#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Alliance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_ArtifactExtraction.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_District.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_PotentialTradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Team.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_TradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_UnitDeath.h"
#include "au/Serialization/GameEffects/Objects.cpp.h"

#include <cstdint>
#include <memory>
#include <tuple>

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Objects/TradeRoute.cpp.h"
#include <string>
#include <sstream>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23effa0
TradeRoute::TradeRoute(const GameCore::Trade::Route * route) {
    m_OriginCity = route->GetOriginCity();
    m_DestinationCity = route->GetDestinationCity();
}

// Linux XP2 RVA 0x23f0080
TradeRoute::TradeRoute(const GameCore::Player::CityID & start, const GameCore::Player::CityID & end) {
    m_OriginCity = start;
    m_DestinationCity = end;
}

// Linux XP2 RVA 0x23f0190
std::string TradeRoute::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_TRADEROUTE";
}

// Linux XP2 RVA 0x23f01d0
std::string TradeRoute::GetName() const {
    const GameCore::City::Instance * origin = GameCore::City::CManager::GetCity(m_OriginCity);
    const GameCore::City::Instance * destination = GameCore::City::CManager::GetCity(m_DestinationCity);
    if (!origin || !destination) return "Unknown Trade Route";

    return std::string(origin->GetName()) + ", " + destination->GetName() + " TradeRoute";
}

// Linux XP2 RVA 0x23f09c0
const GameCore::PlayerTypes TradeRoute::GetPlayerId() const {
    return m_OriginCity.GetOwner();
}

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

// Linux XP2 RVA 0x23f0170
static const GameEffects::ModifierObjectTypeId TradeRoute_TypeId = {0x47106d84, 0xf52e, 0x4d1c, {0xa8, 0xe8, 0xb9, 0x1f, 0x4e, 0xa7, 0xf8, 0xd6}};
GameEffects::ModifierObjectTypeId TradeRoute::GetTypeId() const {
    return TradeRoute_TypeId;
}

// Linux XP2 RVA 0x23f0370
IModifierObjectInterface* TradeRoute::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == ITradeRouteInterface::GetInterfaceTypeId())
        return static_cast<ITradeRouteInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId())
        return static_cast<IPlayerInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(TradeRoute::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23f0650
bool TradeRoute::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == TradeRoute::GetTypeId()))
        return rhs.GetTypeId() < TradeRoute::GetTypeId();
    const auto& other = static_cast<const TradeRoute&>(rhs);
    if (m_OriginCity < other.m_OriginCity) return true;
    return m_OriginCity == other.m_OriginCity && m_DestinationCity < other.m_DestinationCity;
}

// Linux XP2 RVA 0x23f0720
bool TradeRoute::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == TradeRoute::GetTypeId()))
        return false;
    const auto& other = static_cast<const TradeRoute&>(rhs);
    return m_OriginCity == other.m_OriginCity &&
           m_DestinationCity == other.m_DestinationCity;
}

// Linux XP2 RVA 0x23f0460
std::string TradeRoute::ToString() const {
    const auto* origin = GameCore::City::CManager::GetCity(m_OriginCity);
    const auto* destination = GameCore::City::CManager::GetCity(m_DestinationCity);
    if (origin && destination) {
        std::stringstream text;
        text << "Trade Route between: " << origin->GetName() << " and " << destination->GetName();
        return text.str();
    }
    return "Unknown Trade Route";
}

} // namespace GameEffects::Objects

static unsigned int Serialization_PotentialTradeRoutes_CurrentVersion = 1;

namespace Serialization {

// Linux XP2 RVA 0x23f09e0
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::TradeRoute>& readFrom) {
    saveTo << Serialization_PotentialTradeRoutes_CurrentVersion;
    saveTo << readFrom->GameEffects::Objects::TradeRoute::GetOriginCity();
    saveTo << readFrom->GameEffects::Objects::TradeRoute::GetDestinationCity();
    return saveTo;
}

// Linux XP2 RVA 0x23f0a40
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::TradeRoute>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;

    GameCore::Player::CityID origin;
    GameCore::Player::CityID destination;
    loadFrom >> origin;
    loadFrom >> destination;
    const auto* route = GameCore::Trade::Manager::Get().GetRoute(origin, destination);
    if (route) {
        writeTo = std::static_pointer_cast<GameEffects::Objects::TradeRoute>(
            GameEffects::MakeObject(route));
    } else {
        writeTo.reset();
    }
    return loadFrom;
}

} // namespace Serialization
