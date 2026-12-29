#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_City.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"
#include "Reconstruction/inc/GameEffects/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"

namespace Serialization {
::Serialization::OStream& operator<<(::Serialization::OStream&, const GameCore::PlayerTypes&);
::Serialization::IStream& operator>>(::Serialization::IStream&, GameCore::PlayerTypes&);
} // namespace Serialization

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasImprovement.h"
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
static const GameEffects::ModifierObjectTypeId City_TypeId = {0x8f769784, 0x3ad1, 0x4d5f, {0xa5, 0x56, 0xc7, 0x21, 0xef, 0x97, 0x17, 0x60}};
GameEffects::ModifierObjectTypeId City::GetTypeId() const {
    return City_TypeId;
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
    return std::tie(m_City, m_SubType, m_SubValue) < std::tie(other.m_City, other.m_SubType, other.m_SubValue);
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

static uint32_t GameEffects_City_CurrentVersion = 2;

namespace GameEffects::Serialization {

// Linux XP2 RVA 0x23e9760
bool Load(::Serialization::IStream& loadFrom, GameEffects::ModifierObjectReference& object, CityObject_t) {
    uint32_t version = 0;
    loadFrom >> version;

    GameCore::PlayerTypes eOwner = static_cast<GameCore::PlayerTypes>(-1);
    uint32_t cityId = 0;
    int32_t subType = 0;
    int32_t subValue = 0;
    loadFrom >> eOwner;
    loadFrom >> cityId;
    if (version >= 2) {
        loadFrom >> subType;
        loadFrom >> subValue;
    }

    GameCore::Player::Manager& playerManager = GameCore::Context::Globals::GetPlayerManager();
    const GameCore::Player::Instance* player = playerManager.GetValidPlayer(eOwner);
    const GameCore::City::Instance* city = player ? player->GetCities().Find(cityId) : nullptr;
    if (!city) {
        object.reset();
        return false;
    }

    if (subType == 1) {
        const GameCore::Governor::Instance* governor =
            GameCore::Player::Governors::Get(player).GetAssignedGovernor(city);
        object = GameEffects::MakeObject(governor, static_cast<GameEffects::GovernorSubType>(0), 0);
    } else {
        object = GameEffects::MakeObject(city, static_cast<GameEffects::CitySubType>(subType), subValue);
    }
    return true;
}

// Linux XP2 RVA 0x23e98d0
bool Save(::Serialization::OStream& saveTo, const GameEffects::ModifierObjectReference& object, CityObject_t) {
    bool result = false;
    const auto cityObject = std::static_pointer_cast<GameEffects::Objects::City>(object);
    if (cityObject) {
        const GameCore::Player::ComponentID city =
            cityObject->GameEffects::Objects::City::GetCityComponentId();
        saveTo << GameEffects_City_CurrentVersion;
        saveTo << city.GetOwner();
        saveTo << city.GetID();
        saveTo << static_cast<int>(cityObject->GetCitySubType());
        saveTo << cityObject->GetCitySubValue();
        result = true;
    }
    return result;
}

} // namespace GameEffects::Serialization
