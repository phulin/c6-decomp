#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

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

#include <cstdint>

#include <memory>

#include <tuple>

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Logging.h"

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include <sstream>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ee650
PotentialTradeRoute::PotentialTradeRoute(const GameCore::Player::CityID& start, const GameCore::Player::CityID& end) {
    m_OriginCity = start;
    m_DestinationCity = end;
}

// Linux XP2 RVA 0x23ee740
static const GameEffects::ModifierObjectTypeId PotentialTradeRoute_TypeId = {0x46211e2a, 0xd4cc, 0x4c46, {0xb9, 0x29, 0xd1, 0xff, 0xe4, 0xb3, 0x83, 0xbc}};

// Linux XP2 RVA 0x23ee760
std::string PotentialTradeRoute::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_POTENTIAL_TRADEROUTE";
}

// Linux XP2 RVA 0x23ee7a0
std::string PotentialTradeRoute::GetName() const {
    const auto* origin = GameCore::City::CManager::GetCity(m_OriginCity);
    const auto* destination = GameCore::City::CManager::GetCity(m_DestinationCity);
    if (!destination || !origin) return "Unknown Potential Trade Route";
    return std::string(origin->GetName()) + ", " + destination->GetName() + " Potential TradeRoute";
}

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

// Linux XP2 RVA 0x23eea30
std::string PotentialTradeRoute::ToString() const {
    const auto* origin = GameCore::City::CManager::GetCity(m_OriginCity);
    const auto* destination = GameCore::City::CManager::GetCity(m_DestinationCity);
    if (destination && origin) {
        std::stringstream text;
        text << "Potential Trade Route between: " << origin->GetName() << " and " << destination->GetName();
        return text.str();
    }
    return "Unknown Potential Trade Route";
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23eec10
bool GameEffects::Objects::PotentialTradeRoute::IsTemporary() const { return true; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23eec20
bool PotentialTradeRoute::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == PotentialTradeRoute::GetTypeId()))
        return rhs.GetTypeId() < PotentialTradeRoute::GetTypeId();
    const auto& other = static_cast<const PotentialTradeRoute&>(rhs);
    if (m_OriginCity < other.m_OriginCity) return true;
    return m_OriginCity == other.m_OriginCity
        ? m_DestinationCity < other.m_DestinationCity
        : false;
}

// Linux XP2 RVA 0x23eecf0
bool PotentialTradeRoute::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == PotentialTradeRoute::GetTypeId()))
        return false;
    const auto& other = static_cast<const PotentialTradeRoute&>(rhs);
    return m_OriginCity == other.m_OriginCity &&
           m_DestinationCity == other.m_DestinationCity;
}

// Linux XP2 RVA 0x23eed70
GameCore::Game::Instance * PotentialTradeRoute::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23eed90
const GameCore::Game::Instance * PotentialTradeRoute::GetGame() const { return GameCore::Context::Globals::GetGame(); }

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

// Linux XP2 RVA 0x23eef90
const GameCore::PlayerTypes PotentialTradeRoute::GetPlayerId() const {
    return m_OriginCity.GetOwner();
}

} // namespace GameEffects::Objects

static unsigned int Serialization_TradeRoutes_CurrentVersion = 1;

namespace Serialization {

// Linux XP2 RVA 0x23eefb0
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::PotentialTradeRoute>& readFrom) {
    saveTo << Serialization_TradeRoutes_CurrentVersion;
    saveTo << readFrom->GameEffects::Objects::PotentialTradeRoute::GetOriginCity();
    saveTo << readFrom->GameEffects::Objects::PotentialTradeRoute::GetDestinationCity();
    return saveTo;
}

// Linux XP2 RVA 0x23ef010
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::PotentialTradeRoute>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;

    GameCore::Player::CityID origin;
    GameCore::Player::CityID destination;
    loadFrom >> origin;
    loadFrom >> destination;
    const auto* route = GameCore::Trade::Manager::Get().GetTempRoute(origin, destination);
    if (route) {
        writeTo = std::static_pointer_cast<GameEffects::Objects::PotentialTradeRoute>(
            GameEffects::MakeObject(route));
    } else {
        writeTo.reset();
    }
    return loadFrom;
}

} // namespace Serialization

namespace GameEffects::Objects {

PotentialTradeRoute::~PotentialTradeRoute() {}

} // namespace GameEffects::Objects
