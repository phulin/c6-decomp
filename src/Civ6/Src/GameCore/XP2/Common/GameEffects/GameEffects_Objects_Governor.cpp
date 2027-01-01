#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_City.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace Serialization {

::Serialization::OStream& operator<<(::Serialization::OStream&, const GameCore::PlayerTypes&);

::Serialization::IStream& operator>>(::Serialization::IStream&, GameCore::PlayerTypes&);

} // namespace Serialization

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Logging.h"

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include <sstream>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ebac0
Governor::Governor(const GameCore::Governor::Instance * governor,
                   GameEffects::GovernorSubType subType,
                   int32_t subValue)
{
    m_Governor = governor ? governor->GetComponentID() : GameCore::Player::GovernorID();
    m_SubType = governor ? subType : GameEffects::GovernorSubType(0);
    m_SubValue = governor ? subValue : 0;
}

// Linux XP2 RVA 0x23ebc00
Governor::~Governor() {}

// Linux XP2 RVA 0x23ebc20
static const GameEffects::ModifierObjectTypeId Governor_TypeId = {0x1946c807, 0x04f8, 0x489a, {0x89, 0xe6, 0x8a, 0x7e, 0x1b, 0x9b, 0x33, 0x23}};

// Linux XP2 RVA 0x23ebc40
std::string Governor::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_GOVERNOR";
}

// Linux XP2 RVA 0x23ebc80
std::string Governor::GetName() const {
    const auto* city = Governor::GetCity();
    return city ? city->GetName() : "Unknown Governor";
}

GameEffects::ModifierObjectTypeId Governor::GetTypeId() const {
    return Governor_TypeId;
}

// Linux XP2 RVA 0x23ebd30
IModifierObjectInterface* Governor::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IGovernorInterface::GetInterfaceTypeId())
        return static_cast<IGovernorInterface*>(this);
    if (type == ICityInterface::GetInterfaceTypeId())
        return static_cast<ICityInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId())
        return static_cast<IPlayerInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId())
        return static_cast<IPlotInterface*>(this);
    if (type == ITeamInterface::GetInterfaceTypeId())
        return static_cast<ITeamInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(Governor::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23ec0b0
bool Governor::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Governor::GetTypeId()))
        return rhs.GetTypeId() < Governor::GetTypeId();
    const auto& other = static_cast<const Governor&>(rhs);
    return std::tie(m_Governor, m_SubType, m_SubValue) < std::tie(other.m_Governor, other.m_SubType, other.m_SubValue);
}

// Linux XP2 RVA 0x23ec180
bool Governor::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Governor::GetTypeId()))
        return false;
    const auto& other = static_cast<const Governor&>(rhs);
    return m_Governor == other.m_Governor &&
           m_SubType == other.m_SubType &&
           m_SubValue == other.m_SubValue;
}

// Linux XP2 RVA 0x23ebeb0
std::string Governor::ToString() const {
    std::stringstream text;
    text << "Governor (" << m_Governor.GetID() << ")" << ", Owner: " << static_cast<int>(m_Governor.GetOwner());
    if (const auto* governor = Governor::GetGovernor()) text << ", Name: " << governor->GetName().c_str();
    return text.str();
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23ec250
bool GameEffects::Objects::Governor::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ec280
GameCore::City::Instance * Governor::EditCity() {
    auto* player = Governor::EditPlayer();
    auto* governor = Governor::EditGovernor();
    return !player || !governor ? nullptr : GameCore::Player::Governors::Edit(player).EditAssignedCity(governor);
}

// Linux XP2 RVA 0x23ebce0
const GameCore::City::Instance * Governor::GetCity() const {
    auto* player = Governor::GetPlayer();
    auto* governor = Governor::GetGovernor();
    if (!player || !governor) return nullptr;
    return GameCore::Player::Governors::Get(player).GetAssignedCity(governor);
}

// Linux XP2 RVA 0x23ec3a0
GameCore::Player::ComponentID Governor::GetCityComponentId() const {
    const auto* city = Governor::GetCity();
    return city ? city->GetComponentID() : GameCore::Player::ComponentID{};
}

// Linux XP2 RVA 0x23ec410
GameCore::Game::Instance * Governor::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23ec430
const GameCore::Game::Instance * Governor::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x23ec300
GameCore::Governor::Instance * Governor::EditGovernor() {
    auto* player = Governor::EditPlayer();
    if (!player) return nullptr;
    return GameCore::Player::Governors::Edit(player).EditGovernor(m_Governor.GetID());
}

// Linux XP2 RVA 0x23ec200
const GameCore::Governor::Instance * Governor::GetGovernor() const {
    auto* player = Governor::GetPlayer();
    if (!player) return nullptr;
    return GameCore::Player::Governors::Get(player).GetGovernor(m_Governor.GetID());
}

// Linux XP2 RVA 0x23ec470
GameCore::Player::ComponentID Governor::GetGovernorComponentId() const {
    return m_Governor;
}

// Linux XP2 RVA 0x23ec4b0
GameCore::GovernorTypes Governor::GetGovernorType() const {
    const auto* governor = Governor::GetGovernor();
    return governor ? governor->GetType() : GameCore::GovernorTypes(-1);
}

// Linux XP2 RVA 0x23ec2d0
GameCore::Player::Instance * Governor::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(m_Governor.GetOwner());
}

// Linux XP2 RVA 0x23ec360
const GameCore::Player::Instance * Governor::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(m_Governor.GetOwner());
}

// Linux XP2 RVA 0x23ec500
const GameCore::PlayerTypes Governor::GetPlayerId() const {
    return m_Governor.GetOwner();
}

// Linux XP2 RVA 0x23ec520
const GameEffects::PlotReference Governor::GetPlot() const {
    const auto* city = Governor::GetCity();
    return city ? const_cast<GameCore::Map::Plot::Instance *>(city->GetPlot()) : nullptr;
}

// Linux XP2 RVA 0x23ec550
const GameEffects::PlotIndex Governor::GetPlotIndex() const {
    const auto* plot = Governor::GetPlot();
    return plot ? plot->GetIndex() : -1;
}

// Linux XP2 RVA 0x23ec580
const GameCore::PlotCoord Governor::GetPlotLocation() const {
    const auto * plot = Governor::GetPlot();
    return plot ? plot->GetLocation() : GameCore::PlotCoord();
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23ec5d0
bool GameEffects::Objects::Governor::IsFixedLocation() const {
    return false;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ec5f0
const GameCore::TeamTypes Governor::GetTeam() const {
    const auto * player = Governor::GetPlayer();
    return player ? player->GetTeam() : GameCore::TeamTypes(-1);
}

// Linux XP2 RVA 0x23ec620
const GameCore::Player::List * Governor::GetTeamPlayers() const {
    const auto team = Governor::GetTeam();
    return team == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(team);
}

} // namespace GameEffects::Objects

namespace GameEffects::Serialization {

// Linux XP2 RVA 0x23ec660
bool Load(::Serialization::IStream& loadFrom, GameEffects::ModifierObjectReference& object, GovernorObject_t) {
    uint32_t version = 0;
    loadFrom >> version;

    GameCore::PlayerTypes eOwner = static_cast<GameCore::PlayerTypes>(-1);
    uint32_t guvnaId = 0;
    int32_t subType = 0;
    int32_t subValue = 0;
    loadFrom >> eOwner;
    loadFrom >> guvnaId;
    loadFrom >> subType;
    loadFrom >> subValue;

    GameCore::Player::Manager& playerManager = GameCore::Context::Globals::GetPlayerManager();
    const GameCore::Player::Instance* player = playerManager.GetValidPlayer(eOwner);
    if (player) {
        const GameCore::Governor::Instance* governor =
            GameCore::Player::Governors::Get(player).GetGovernor(guvnaId);
        if (governor) {
            object = GameEffects::MakeObject(
                governor, static_cast<GameEffects::GovernorSubType>(subType), subValue);
            return true;
        }
    }

    object.reset();
    return false;
}

} // namespace GameEffects::Serialization

static uint32_t GameEffects_Governor_CurrentVersion = 1;

namespace GameEffects::Serialization {

// Linux XP2 RVA 0x23ec7a0
bool Save(::Serialization::OStream& saveTo, const GameEffects::ModifierObjectReference& object, GovernorObject_t) {
    bool result = false;
    const auto governorObject = std::static_pointer_cast<GameEffects::Objects::Governor>(object);
    if (governorObject) {
        const GameCore::Player::ComponentID guvna =
            governorObject->GameEffects::Objects::Governor::GetGovernorComponentId();
        saveTo << GameEffects_Governor_CurrentVersion;
        saveTo << guvna.GetOwner();
        saveTo << guvna.GetID();
        saveTo << static_cast<int>(governorObject->GetGovernorSubType());
        saveTo << governorObject->GetGovernorSubValue();
        result = true;
    }
    return result;
}

} // namespace GameEffects::Serialization

namespace GameEffects::Objects {

int32_t Governor::GetGovernorSubValue() const {
    return m_SubValue;
}

} // namespace GameEffects::Objects

GameEffects::GovernorSubType GameEffects::Objects::Governor::GetGovernorSubType() const { return m_SubType; }
