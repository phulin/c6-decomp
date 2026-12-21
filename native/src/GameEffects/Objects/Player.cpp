#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Objects/Player.hpp"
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
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23edb30
GameCore::Game::Instance * Player::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23edb50
const GameCore::Game::Instance * Player::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23eda10
bool GameEffects::Objects::Player::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23eda20
GameEffects::PlayerSubType GameEffects::Objects::Player::GetPlayerSubType() const { return m_SubType; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23eda40
GameCore::Player::Instance * Player::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(m_Player);
}

// Linux XP2 RVA 0x23eda70
const GameCore::Player::Instance * Player::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(m_Player);
}

// Linux XP2 RVA 0x23edaf0
const GameCore::Player::List * Player::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23ed5b0
GameEffects::ModifierObjectTypeId Player::GetTypeId() const {
    return {0x6b60bc36, 0x26ae, 0x423a, {0xbc, 0x40, 0x22, 0x8a, 0x8c, 0x7b, 0x0d, 0x4d}};
}

// Linux XP2 RVA 0x23ed690
IModifierObjectInterface* Player::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IPlayerInterface::GetInterfaceTypeId())
        return static_cast<IPlayerInterface*>(this);
    if (type == ITeamInterface::GetInterfaceTypeId())
        return static_cast<ITeamInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23ed780
bool Player::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == GetTypeId()))
        return rhs.GetTypeId() < GetTypeId();
    const auto& other = static_cast<const Player&>(rhs);
    if (m_Player < other.m_Player) return true;
    if (other.m_Player < m_Player) return false;
    if (m_SubType < other.m_SubType) return true;
    if (other.m_SubType < m_SubType) return false;
    return m_SubValue < other.m_SubValue;
}

// Linux XP2 RVA 0x23ed840
bool Player::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == GetTypeId()))
        return false;
    const auto& other = static_cast<const Player&>(rhs);
    return m_Player == other.m_Player &&
           m_SubType == other.m_SubType &&
           m_SubValue == other.m_SubValue;
}

} // namespace GameEffects::Objects
