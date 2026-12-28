#include "auto/GameCore/Player/Religion.inl"
#include "GameCore/FixedPoint.hpp"
#include "auto/GameCore/Player/Treasury.inl"
#include "GameCore/YieldTypes.hpp"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "GameCore/Player/InstanceID.inl"
#include "auto/Types/Functions.inl"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Interfaces/IPlayer1.hpp"
#include "GameCore/Interfaces/IPlayerCulturalIdentity1.hpp"
#include "GameCore/Exports/PlayerCulturalIdentity.hpp"
#include "GameCore/Interfaces/IPlayerGovernors1.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Exports/PlayerGovernors.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Interfaces/IPlayerStats1.hpp"
#include "GameCore/Exports/PlayerStats.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Functions.hpp"
#include "GameCore/Exports/PlayerCities.hpp"
#include "GameCore/Player/CultureAccess.inl"
#include "GameCore/Exports/PlayerCulture.hpp"
#include "GameCore/Player/InstanceEditDiplomacy.inl"
#include "GameCore/Exports/PlayerDiplomacy.hpp"
#include "GameCore/Exports/PlayerDistricts.hpp"
#include "auto/GameCore/Player/Instance.inl"
#include "GameCore/Exports/PlayerGreatPeoplePoints.hpp"
#include "GameCore/Exports/PlayerInfluence.hpp"
#include "GameCore/Exports/InfluenceMap.hpp"
#include "GameCore/Player/InstanceEditReligion.inl"
#include "GameCore/Exports/PlayerReligion.hpp"
#include "GameCore/Exports/PlayerTechs.hpp"
#include "GameCore/Exports/PlayerTrade.hpp"
#include "GameCore/Player/InstanceEditTreasury.inl"
#include "GameCore/Exports/PlayerTreasury.hpp"
#include "GameCore/Exports/PlayerUnits.hpp"
#include "GameCore/Player/ReligionAccess.inl"
#include "GameCore/Player/TreasuryAccess.inl"
#include "auto/GameCore/Cache/Player/Instance.inl"
#include "GameCore/Cache/Lua/IPlayer.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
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

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8cd50
GameCore::Interfaces::IPlayerCities1 * Player::EditCities() {
    return new GameCore::Exports::PlayerCities(&m_pkPlayer->EditCities());
}

// Linux XP2 RVA 0x2c8c8d0
GameCore::Interfaces::IPlayerCulture1 * Player::EditCulture() {
    return new GameCore::Exports::PlayerCulture(&m_pkPlayer->EditCulture());
}

// Linux XP2 RVA 0x2c8c990
GameCore::Interfaces::IPlayerDiplomacy1 * Player::EditDiplomacy() {
    return new GameCore::Exports::PlayerDiplomacy(&m_pkPlayer->EditDiplomacy());
}

// Linux XP2 RVA 0x2c8ce10
GameCore::Interfaces::IPlayerDistricts1 * Player::EditDistricts() {
    return new GameCore::Exports::PlayerDistricts(&m_pkPlayer->EditDistricts());
}

// Linux XP2 RVA 0x2c8ced0
GameCore::Interfaces::IPlayerGreatPeoplePoints1 * Player::EditGreatPeoplePoints() {
    return new GameCore::Exports::PlayerGreatPeoplePoints(&m_pkPlayer->EditGreatPeoplePoints());
}

// Linux XP2 RVA 0x2c8cf90
GameCore::Interfaces::IPlayerInfluence1 * Player::EditInfluence() {
    return new GameCore::Exports::PlayerInfluence(&m_pkPlayer->EditInfluence());
}

// Linux XP2 RVA 0x2c8cbd0
GameCore::Interfaces::IPlayerReligion1 * Player::EditReligion() {
    return new GameCore::Exports::PlayerReligion(&m_pkPlayer->EditReligion());
}

// Linux XP2 RVA 0x2c8c810
GameCore::Interfaces::IPlayerTechs1 * Player::EditTechs() {
    return new GameCore::Exports::PlayerTechs(&m_pkPlayer->EditTechs());
}

// Linux XP2 RVA 0x2c8ca50
GameCore::Interfaces::IPlayerTrade1 * Player::EditTrade() {
    return new GameCore::Exports::PlayerTrade(&m_pkPlayer->EditTrade());
}

// Linux XP2 RVA 0x2c8cb10
GameCore::Interfaces::IPlayerTreasury1 * Player::EditTreasury() {
    return new GameCore::Exports::PlayerTreasury(&m_pkPlayer->EditTreasury());
}

// Linux XP2 RVA 0x2c8cc90
GameCore::Interfaces::IPlayerUnits1 * Player::EditUnits() {
    return new GameCore::Exports::PlayerUnits(&m_pkPlayer->EditUnits());
}

// Linux XP2 RVA 0x2c8d130
void Player::Push(lua_State * L) const {
    GameCore::Cache::Lua::IPlayer::PushPlayer(L, m_pkCachePlayer->GetID());
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8c550
void Player::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8c7b0
GameCore::FixedPoint Player::GetFaithBalance() const {
    if (m_pkPlayer) return m_pkPlayer->GetReligion().GetFaithBalance();
    return m_pkCachePlayer->GetReligion().GetFaithBalance();
}

// Linux XP2 RVA 0x2c8c770
GameCore::FixedPoint Player::GetGoldBalance() const {
    if (m_pkPlayer) return m_pkPlayer->GetTreasury().GetGoldBalance();
    return m_pkCachePlayer->GetTreasury().GetGoldBalance();
}

// Linux XP2 RVA 0x2c8c740
GameCore::FixedPoint Player::GetYieldRate(GameCore::YieldTypes eYield) const {
    if (m_pkPlayer) return m_pkPlayer->GetYieldRate(eYield);
    return m_pkCachePlayer->GetYieldRate(eYield);
}

// Linux XP2 RVA 0x2c8c3c0
void * Player::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IPlayer1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    if (guidInterface == GameCore::Interfaces::IPlayerCulturalIdentity1::GetInterfaceId()) {
        if (m_pkPlayer != nullptr) return new GameCore::Exports::PlayerCulturalIdentity(*m_pkPlayer);
        return nullptr;
    }
    if (guidInterface == GameCore::Interfaces::IPlayerGovernors1::GetInterfaceId()) {
        if (m_pkPlayer) {
            const auto iD = m_pkPlayer->GetID();
            if (iD != static_cast<GameCore::PlayerTypes>(-1)) return new GameCore::Exports::PlayerGovernors(GameCore::Player::Governors::Get(iD));
            return nullptr;
        }
        if (m_pkCachePlayer) {
            const auto iD2 = m_pkCachePlayer->GetID();
            if (iD2 != static_cast<GameCore::PlayerTypes>(-1)) return new GameCore::Exports::PlayerGovernors(GameCore::Player::Governors::Get(iD2));
            return nullptr;
        }
        return nullptr;
    }
    if (guidInterface == GameCore::Interfaces::IPlayerStats1::GetInterfaceId() && m_pkPlayer != nullptr) return new GameCore::Exports::PlayerStats(m_pkPlayer->GetStats());
    return nullptr;
}

} // namespace GameCore::Exports
