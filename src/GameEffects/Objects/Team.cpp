#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Objects/Team.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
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
#include "GameCore/Unit/Manager.hpp"
#include "Localization/String.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"
#include "au/GameEffects/Objects/Team.cpp.h"
#include <sstream>

namespace GameEffects::Objects {



// Linux XP2 RVA 0x23ef840
std::string Team::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_TEAM";
}

// Linux XP2 RVA 0x23ef880
std::string Team::GetName() const {
    auto name = GameCore::Context::Globals::GetConfiguration()->GetTeamName(m_Team);
    return name.toUTF8();
}

// Linux XP2 RVA 0x23efd60
GameCore::Game::Instance * Team::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23efd80
const GameCore::Game::Instance * Team::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23efc40
bool GameEffects::Objects::Team::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23efc50
GameCore::Player::Instance * Team::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(GetPlayerId());
}

// Linux XP2 RVA 0x23efc90
const GameCore::Player::Instance * Team::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(GetPlayerId());
}

// Linux XP2 RVA 0x23efcd0
const GameCore::PlayerTypes Team::GetPlayerId() const {
    const auto& players = GameCore::Context::Globals::GetPlayerManager().GetWasEverAlive();
    auto player = players.begin();
    const auto end = players.end();
    for (; player != end; ++player) {
        if ((*player)->GetTeam() == m_Team) return (*player)->GetID();
    }
    return GameCore::PlayerTypes(-1);
}

// Linux XP2 RVA 0x23efda0
const GameCore::TeamTypes Team::GetTeam() const {
    return m_Team;
}

// Linux XP2 RVA 0x23efdc0
const GameCore::Player::List * Team::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23ef820
static const GameEffects::ModifierObjectTypeId Team_TypeId = {0xce553169, 0x1abc, 0x4193, {0x97, 0x12, 0x00, 0xe1, 0x79, 0x54, 0x8d, 0xea}};
GameEffects::ModifierObjectTypeId Team::GetTypeId() const {
    return Team_TypeId;
}

// Linux XP2 RVA 0x23ef910
IModifierObjectInterface* Team::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == ITeamInterface::GetInterfaceTypeId())
        return static_cast<ITeamInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId())
        return static_cast<IPlayerInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23efa00
bool Team::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == GetTypeId()))
        return rhs.GetTypeId() < GetTypeId();
    const auto& other = static_cast<const Team&>(rhs);
    return m_Team < other.m_Team;
}

// Linux XP2 RVA 0x23efa90
bool Team::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == GetTypeId()))
        return false;
    const auto& other = static_cast<const Team&>(rhs);
    return m_Team == other.m_Team;
}


// Linux XP2 RVA 0x23efaf0
std::string Team::ToString() const {
    std::stringstream text;
    text << "Team: " << static_cast<int>(m_Team);
    return text.str();
}

} // namespace GameEffects::Objects
