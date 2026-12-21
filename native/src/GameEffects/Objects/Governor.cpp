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
    const auto* city = GetCity();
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
    auto* player = GetPlayer();
    auto* governor = GetGovernor();
    if (!player || !governor) return nullptr;
    return GameCore::Player::Governors::Get(player).GetAssignedCity(governor);
}

// Linux XP2 RVA 0x23ec200
const GameCore::Governor::Instance * Governor::GetGovernor() const {
    auto* player = GetPlayer();
    if (!player) return nullptr;
    return GameCore::Player::Governors::Get(player).GetGovernor(m_Governor.GetID());
}

// Linux XP2 RVA 0x23ec280
GameCore::City::Instance * Governor::EditCity() {
    auto* player = EditPlayer();
    auto* governor = EditGovernor();
    if (!player || !governor) return nullptr;
    return GameCore::Player::Governors::Edit(player).EditAssignedCity(governor);
}

// Linux XP2 RVA 0x23ec2d0
GameCore::Player::Instance * Governor::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(m_Governor.GetOwner());
}

// Linux XP2 RVA 0x23ec300
GameCore::Governor::Instance * Governor::EditGovernor() {
    auto* player = EditPlayer();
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
    const auto* governor = GetGovernor();
    return governor ? governor->GetType() : GameCore::GovernorTypes(-1);
}

// Linux XP2 RVA 0x23ec620
const GameCore::Player::List * Governor::GetTeamPlayers() const {
    const auto team = GetTeam();
    return team == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(team);
}

} // namespace GameEffects::Objects
