#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/GovernorID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include <sstream>

// Linux XP2 RVA 0x23ec5d0
bool GameEffects::Objects::Governor::IsFixedLocation() const {
    return false;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ec3a0
GameCore::Player::ComponentID Governor::GetCityComponentId() const {
    const auto* city = Governor::GetCity();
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

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ebce0
const GameCore::City::Instance * Governor::GetCity() const {
    auto* player = Governor::GetPlayer();
    auto* governor = Governor::GetGovernor();
    if (!player || !governor) return nullptr;
    return GameCore::Player::Governors::Get(player).GetAssignedCity(governor);
}

// Linux XP2 RVA 0x23ec200
const GameCore::Governor::Instance * Governor::GetGovernor() const {
    auto* player = Governor::GetPlayer();
    if (!player) return nullptr;
    return GameCore::Player::Governors::Get(player).GetGovernor(m_Governor.GetID());
}

// Linux XP2 RVA 0x23ec280
GameCore::City::Instance * Governor::EditCity() {
    auto* player = Governor::EditPlayer();
    auto* governor = Governor::EditGovernor();
    if (!player || !governor) return nullptr;
    return GameCore::Player::Governors::Edit(player).EditAssignedCity(governor);
}

// Linux XP2 RVA 0x23ec2d0
GameCore::Player::Instance * Governor::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(m_Governor.GetOwner());
}

// Linux XP2 RVA 0x23ec300
GameCore::Governor::Instance * Governor::EditGovernor() {
    auto* player = Governor::EditPlayer();
    if (!player) return nullptr;
    return GameCore::Player::Governors::Edit(player).EditGovernor(m_Governor.GetID());
}

// Linux XP2 RVA 0x23ec360
const GameCore::Player::Instance * Governor::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(m_Governor.GetOwner());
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

// Linux XP2 RVA 0x23ec620
const GameCore::Player::List * Governor::GetTeamPlayers() const {
    const auto team = Governor::GetTeam();
    return team == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(team);
}

// Linux XP2 RVA 0x23ec580
const GameCore::PlotCoord Governor::GetPlotLocation() const {
    const auto * plot = Governor::GetPlot();
    return plot ? plot->GetLocation() : GameCore::PlotCoord();
}

// Linux XP2 RVA 0x23ec5f0
const GameCore::TeamTypes Governor::GetTeam() const {
    const auto * player = Governor::GetPlayer();
    return player ? player->GetTeam() : GameCore::TeamTypes(-1);
}

// Linux XP2 RVA 0x23ebc20
GameEffects::ModifierObjectTypeId Governor::GetTypeId() const {
    return {0x1946c807, 0x04f8, 0x489a, {0x89, 0xe6, 0x8a, 0x7e, 0x1b, 0x9b, 0x33, 0x23}};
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
    if (m_Governor < other.m_Governor) return true;
    if (other.m_Governor < m_Governor) return false;
    if (m_SubType < other.m_SubType) return true;
    if (other.m_SubType < m_SubType) return false;
    return m_SubValue < other.m_SubValue;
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

} // namespace GameEffects::Objects

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ebac0
Governor::Governor(const GameCore::Governor::Instance * governor,
                   GameEffects::GovernorSubType subType,
                   int32_t subValue)
{
    const GameCore::Player::GovernorID governorId =
        governor ? governor->GetComponentID() : GameCore::Player::GovernorID{};
    m_Governor = governorId;
    m_SubType = governor ? subType : GameEffects::GovernorSubType(0);
    m_SubValue = governor ? subValue : 0;
}

// Linux XP2 RVA 0x23ebc40
std::string Governor::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_GOVERNOR";
}

// Linux XP2 RVA 0x23ebc80
std::string Governor::GetName() const {
    const auto* city = Governor::GetCity();
    return city ? city->GetName() : "Unknown Governor";
}

// Linux XP2 RVA 0x23ec270
int32_t Governor::GetGovernorSubValue() const {
    return m_SubValue;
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


// Linux XP2 RVA 0x23ebeb0
std::string Governor::ToString() const {
    std::stringstream text;
    text << "Governor (" << m_Governor.GetID() << ")" << ", Owner: " << static_cast<int>(m_Governor.GetOwner());
    if (const auto* governor = Governor::GetGovernor()) text << ", Name: " << governor->GetName().c_str();
    return text.str();
}

} // namespace GameEffects::Objects
