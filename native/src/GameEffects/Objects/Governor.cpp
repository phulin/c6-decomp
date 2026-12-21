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

// Linux XP2 RVA 0x23ebc20
GameEffects::ModifierObjectTypeId Governor::GetTypeId() const {
    return {0x1946c807, 0x04f8, 0x489a, {0x89, 0xe6, 0x8a, 0x7e, 0x1b, 0x9b, 0x33, 0x23}};
}

// Linux XP2 RVA 0x23ebd30
IModifierObjectInterface* Governor::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    constexpr ModifierObjectInterfaceTypeId governorId =
        {0xc58ed836, 0x370a, 0x4e08, {0x8a, 0x5b, 0x03, 0x23, 0xb6, 0x31, 0xb4, 0xb6}};
    if (type == governorId)
        return static_cast<IGovernorInterface*>(this);
    constexpr ModifierObjectInterfaceTypeId cityId =
        {0xde7bb784, 0x1e7f, 0x4245, {0x95, 0xd5, 0x51, 0x72, 0x02, 0xf0, 0xcb, 0x64}};
    if (type == cityId)
        return static_cast<ICityInterface*>(this);
    constexpr ModifierObjectInterfaceTypeId gameId =
        {0x8c5f89f4, 0x5cf8, 0x4ded, {0xa5, 0xc4, 0xdc, 0xbc, 0x1c, 0x2f, 0x51, 0x4b}};
    if (type == gameId)
        return static_cast<IGameInterface*>(this);
    constexpr ModifierObjectInterfaceTypeId playerId =
        {0x3bca4c49, 0xf422, 0x44ae, {0x8a, 0x10, 0x85, 0x7b, 0x3e, 0xce, 0xfd, 0x3a}};
    if (type == playerId)
        return static_cast<IPlayerInterface*>(this);
    constexpr ModifierObjectInterfaceTypeId plotId =
        {0xb653a88b, 0x121d, 0x43af, {0x89, 0x17, 0x2e, 0xad, 0xa2, 0xd3, 0x9f, 0x84}};
    if (type == plotId)
        return static_cast<IPlotInterface*>(this);
    constexpr ModifierObjectInterfaceTypeId teamId =
        {0x211ebd46, 0x7dba, 0x4f44, {0x83, 0xd8, 0x2c, 0xe4, 0xc7, 0x00, 0xd5, 0x69}};
    if (type == teamId)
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
