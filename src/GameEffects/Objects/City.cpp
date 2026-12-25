#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameEffects/Functions.hpp"
#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Objects/City.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"
#include <sstream>

// Linux XP2 RVA 0x23e9690
bool GameEffects::Objects::City::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e8d70
City::City(const GameCore::City::Instance* city, GameEffects::CitySubType subType, int32_t subValue) {
    m_City = city ? city->GetComponentID() : GameCore::Player::CityID{};
    m_SubType = city ? subType : GameEffects::CitySubType::Base;
    m_SubValue = city ? subValue : 0;
}

// Linux XP2 RVA 0x23e8ee0
GameEffects::ModifierObjectReference City::GetPrimaryObject() {
    return GameEffects::MakeObject(City::GetCity());
}

// Linux XP2 RVA 0x23e8f50
std::string City::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_CITY";
}

// Linux XP2 RVA 0x23e8f90
std::string City::GetName() const {
    const auto* city = City::GetCity();
    return city ? city->GetName() : "Unknown City";
}

// Linux XP2 RVA 0x23e9480
int32_t City::GetCitySubValue() const {
    return m_SubValue;
}

// Linux XP2 RVA 0x23e95c0
const GameCore::PlayerTypes City::GetPlayerId() const {
    return m_City.GetOwner();
}

// Linux XP2 RVA 0x23e95e0
const GameEffects::PlotReference City::GetPlot() const {
    const auto* city = City::GetCity();
    return city ? const_cast<GameCore::Map::Plot::Instance*>(city->GetPlot()) : nullptr;
}

// Linux XP2 RVA 0x23e9610
const GameEffects::PlotIndex City::GetPlotIndex() const {
    const auto* plot = City::GetPlot();
    return plot ? plot->GetIndex() : -1;
}

// Linux XP2 RVA 0x23e9640
const GameCore::PlotCoord City::GetPlotLocation() const {
    const auto* plot = City::GetPlot();
    return plot ? plot->GetLocation() : GameCore::PlotCoord();
}

// Linux XP2 RVA 0x23e96b0
const GameCore::TeamTypes City::GetTeam() const {
    const auto* player = City::GetPlayer();
    return player ? player->GetTeam() : GameCore::TeamTypes(-1);
}

// Linux XP2 RVA 0x23e9720
GameCore::Game::Instance * City::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23e9740
const GameCore::Game::Instance * City::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23e9460
bool GameEffects::Objects::City::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23e9470
GameEffects::CitySubType GameEffects::Objects::City::GetCitySubType() const { return m_SubType; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e8f00
const GameCore::City::Instance * City::GetCity() const {
    const auto* player = City::GetPlayer();
    return player ? player->GetCities().Find(m_City.GetID()) : nullptr;
}

// Linux XP2 RVA 0x23e9490
GameCore::City::Instance * City::EditCity() {
    const auto* player = City::GetPlayer();
    return player ? player->GetCities().Find(m_City.GetID()) : nullptr;
}

// Linux XP2 RVA 0x23e94e0
const GameCore::Player::Instance * City::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(m_City.GetOwner());
}

// Linux XP2 RVA 0x23e9530
GameCore::Player::ComponentID City::GetCityComponentId() const {
    return m_City;
}

// Linux XP2 RVA 0x23e9570
GameCore::Player::Instance * City::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(m_City.GetOwner());
}

// Linux XP2 RVA 0x23e96e0
const GameCore::Player::List * City::GetTeamPlayers() const {
    const auto id = City::GetTeam();
    return id == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23e8ec0
GameEffects::ModifierObjectTypeId City::GetTypeId() const {
    return {0x8f769784, 0x3ad1, 0x4d5f, {0xa5, 0x56, 0xc7, 0x21, 0xef, 0x97, 0x17, 0x60}};
}

// Linux XP2 RVA 0x23e8ff0
IModifierObjectInterface* City::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == ICityInterface::GetInterfaceTypeId())
        return static_cast<ICityInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId())
        return static_cast<IPlayerInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId())
        return static_cast<IPlotInterface*>(this);
    if (type == ITeamInterface::GetInterfaceTypeId())
        return static_cast<ITeamInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(City::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23e9310
bool City::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == City::GetTypeId()))
        return rhs.GetTypeId() < City::GetTypeId();
    const auto& other = static_cast<const City&>(rhs);
    if (m_City < other.m_City) return true;
    if (other.m_City < m_City) return false;
    if (m_SubType < other.m_SubType) return true;
    if (other.m_SubType < m_SubType) return false;
    return m_SubValue < other.m_SubValue;
}

// Linux XP2 RVA 0x23e93e0
bool City::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == City::GetTypeId()))
        return false;
    const auto& other = static_cast<const City&>(rhs);
    return m_City == other.m_City &&
           m_SubType == other.m_SubType &&
           m_SubValue == other.m_SubValue;
}


// Linux XP2 RVA 0x23e9140
std::string City::ToString() const {
    std::stringstream text;
    text << "City (" << m_City.GetID() << ")" << ", Owner: " << static_cast<int>(m_City.GetOwner());
    if (const auto* city = City::GetCity()) text << ", Name: " << city->GetName();
    return text.str();
}

} // namespace GameEffects::Objects
