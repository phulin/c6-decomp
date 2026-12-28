#include "GameCore/Player/Processor.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Exports/Player.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Interfaces/IInfluenceMap1.hpp"
#include "GameCore/Interfaces/IPlayerCities1.hpp"
#include "GameCore/Interfaces/IPlayerCulture1.hpp"
#include "GameCore/Interfaces/IPlayerDiplomacy1.hpp"
#include "GameCore/Interfaces/IPlayerDistricts1.hpp"
#include "GameCore/Interfaces/IPlayerGreatPeoplePoints1.hpp"
#include "GameCore/Interfaces/IPlayerInfluence1.hpp"
#include "GameCore/Interfaces/IPlayerReligion1.hpp"
#include "GameCore/Interfaces/IPlayerTechs1.hpp"
#include "GameCore/Interfaces/IPlayerTrade1.hpp"
#include "GameCore/Interfaces/IPlayerTreasury1.hpp"
#include "GameCore/Interfaces/IPlayerUnits1.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Reflection/Constants1.hpp"
#include "GameCore/Player/Reflection/Variants1.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Exports/Player.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8c2e0
Player::Player(GameCore::Player::Instance * player)
    : m_pkPlayer(player), m_pkCachePlayer(nullptr), m_uiRefCount(1) {
    if (m_pkPlayer && GameCore::Context::Globals::GetEngineUtility())
        GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
}

// Linux XP2 RVA 0x2c8c380
Player::~Player() {
    if (m_pkPlayer && GameCore::Context::Globals::GetEngineUtility())
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
}

// Linux XP2 RVA 0x2c8c340
Player::Player(const GameCore::Cache::Player::Instance * player)
    : m_pkPlayer(nullptr), m_pkCachePlayer(player), m_uiRefCount(1) {}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8c5c0
GameCore::PlayerTypes Player::GetID() const {
    return m_pkPlayer ? m_pkPlayer->GetID() : m_pkCachePlayer->GetID();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8c550
void Player::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8d110
void Player::FillCache(GameCore::Player::Reflection::Constants1 * pkData) const {
    GameCore::Cache::Player::Instance::Fill(m_pkPlayer, pkData);
}

// Linux XP2 RVA 0x2c8d120
void Player::FillCache(GameCore::Player::Reflection::Variants1 * pkData, bool bOnlyChanged) const {
    GameCore::Cache::Player::Instance::Fill(m_pkPlayer, pkData, false);
}

// Linux XP2 RVA 0x2c8c5a0
GameCore::CivilizationTypes Player::GetCivilization() const {
    if (m_pkPlayer) return m_pkPlayer->GetCivilizationType();
    return m_pkCachePlayer->GetCivilization();
}

// Linux XP2 RVA 0x2c8c580
GameCore::EraTypes Player::GetEra() const {
    if (m_pkPlayer) return m_pkPlayer->GetEra();
    return m_pkCachePlayer->GetEra();
}

// Linux XP2 RVA 0x2c8c7f0
int Player::GetFavor() const {
    if (m_pkPlayer) return m_pkPlayer->GetFavor();
    return m_pkCachePlayer->GetFavor();
}

// Linux XP2 RVA 0x2c8c560
int Player::GetScore() const {
    if (m_pkPlayer) return m_pkPlayer->GetScore();
    return m_pkCachePlayer->GetScore();
}

// Linux XP2 RVA 0x2c8c5e0
GameCore::TeamTypes Player::GetTeam() const {
    if (m_pkPlayer) return m_pkPlayer->GetTeam();
    return m_pkCachePlayer->GetTeam();
}

// Linux XP2 RVA 0x2c8c680
bool Player::IsAlive() const {
    if (m_pkPlayer) return m_pkPlayer->IsAlive();
    return m_pkCachePlayer->IsAlive();
}

// Linux XP2 RVA 0x2c8c720
bool Player::IsBarbarian() const {
    if (m_pkPlayer) return m_pkPlayer->IsBarbarian();
    return m_pkCachePlayer->IsBarbarian();
}

// Linux XP2 RVA 0x2c8c700
bool Player::IsHuman() const {
    if (m_pkPlayer) return m_pkPlayer->IsHuman();
    return m_pkCachePlayer->IsHuman();
}

// Linux XP2 RVA 0x2c8c6c0
bool Player::IsMajor() const {
    if (m_pkPlayer) return m_pkPlayer->IsMajor();
    return m_pkCachePlayer->IsMajor();
}

// Linux XP2 RVA 0x2c8c6e0
bool Player::IsMinor() const {
    if (m_pkPlayer) return m_pkPlayer->IsMinor();
    return m_pkCachePlayer->IsMinor();
}

// Linux XP2 RVA 0x2c8c620
bool Player::IsSimultaneousTurns() const {
    if (m_pkPlayer) return m_pkPlayer->IsSimultaneousTurns();
    return m_pkCachePlayer->IsSimultaneousTurns();
}

// Linux XP2 RVA 0x2c8c600
bool Player::IsTurnActive() const {
    if (m_pkPlayer) return m_pkPlayer->IsTurnActive();
    return m_pkCachePlayer->IsTurnActive();
}

// Linux XP2 RVA 0x2c8c640
bool Player::NeedsTurnActiveUpdate() const {
    if (m_pkPlayer) return GameCore::Player::Processor::NeedsTurnActivateUpdate(*m_pkPlayer);
    return m_pkCachePlayer->NeedsTurnActiveUpdate();
}

// Linux XP2 RVA 0x2c8c660
bool Player::PreviouslyActiveThisTurn() const {
    if (m_pkPlayer) return GameCore::Player::Processor::PreviouslyActiveThisTurn(*m_pkPlayer);
    return false;
}

// Linux XP2 RVA 0x2c8c6a0
bool Player::WasEverAlive() const {
    if (m_pkPlayer) return m_pkPlayer->WasEverAlive();
    return m_pkCachePlayer->WasEverAlive();
}

} // namespace GameCore::Exports
