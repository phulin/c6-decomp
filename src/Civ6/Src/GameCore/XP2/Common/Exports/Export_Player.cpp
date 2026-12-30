#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerCulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulturalIdentity.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerGovernors.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerGovernors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerStats.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCities.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerDiplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerDistricts.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerGreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerInfluence.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerTechs.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerTrade.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerTreasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerUnits.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayer.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IInfluenceMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerCities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerCulture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerDiplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerDistricts.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerGreatPeoplePoints.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerInfluence.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerReligion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerTechs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerTrade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerTreasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerUnits.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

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

// Linux XP2 RVA 0x2c8c5c0
GameCore::PlayerTypes Player::GetID() const {
    return m_pkPlayer ? m_pkPlayer->GetID() : m_pkCachePlayer->GetID();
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

// Linux XP2 RVA 0x2c8d050
GameCore::Interfaces::IInfluenceMap1 * Player::EditInfluenceMap() {
    return new GameCore::Exports::InfluenceMap(m_pkPlayer->m_pkInfluenceMap);
}

// Linux XP2 RVA 0x2c8cda0
const GameCore::Interfaces::IPlayerCities1 * Player::GetCities() const {
    if (m_pkPlayer != nullptr) return new GameCore::Exports::PlayerCities(const_cast<GameCore::Player::Cities *>(&m_pkPlayer->GetCities()));
    return new GameCore::Exports::PlayerCities(&m_pkCachePlayer->GetCities());
}

// Linux XP2 RVA 0x2c8c920
const GameCore::Interfaces::IPlayerCulture1 * Player::GetCulture() const {
    if (m_pkPlayer != nullptr) return new GameCore::Exports::PlayerCulture(const_cast<GameCore::Player::Culture *>(&m_pkPlayer->GetCulture()));
    return new GameCore::Exports::PlayerCulture(&m_pkCachePlayer->GetCulture());
}

// Linux XP2 RVA 0x2c8c9e0
const GameCore::Interfaces::IPlayerDiplomacy1 * Player::GetDiplomacy() const {
    if (m_pkPlayer != nullptr) return new GameCore::Exports::PlayerDiplomacy(const_cast<GameCore::Player::Diplomacy *>(&m_pkPlayer->GetDiplomacy()));
    return new GameCore::Exports::PlayerDiplomacy(&m_pkCachePlayer->GetDiplomacy());
}

// Linux XP2 RVA 0x2c8ce60
const GameCore::Interfaces::IPlayerDistricts1 * Player::GetDistricts() const {
    if (m_pkPlayer != nullptr) return new GameCore::Exports::PlayerDistricts(const_cast<GameCore::Player::Districts *>(&m_pkPlayer->GetDistricts()));
    return new GameCore::Exports::PlayerDistricts(&m_pkCachePlayer->GetDistricts());
}

// Linux XP2 RVA 0x2c8cf20
const GameCore::Interfaces::IPlayerGreatPeoplePoints1 * Player::GetGreatPeoplePoints() const {
    if (m_pkPlayer != nullptr) return new GameCore::Exports::PlayerGreatPeoplePoints(const_cast<GameCore::Player::GreatPeoplePoints *>(&m_pkPlayer->GetGreatPeoplePoints()));
    return new GameCore::Exports::PlayerGreatPeoplePoints(&m_pkCachePlayer->GetGreatPeoplePoints());
}

// Linux XP2 RVA 0x2c8cfe0
const GameCore::Interfaces::IPlayerInfluence1 * Player::GetInfluence() const {
    if (m_pkPlayer != nullptr) return new GameCore::Exports::PlayerInfluence(const_cast<GameCore::Player::Influence *>(&m_pkPlayer->GetInfluence()));
    return new GameCore::Exports::PlayerInfluence(&m_pkCachePlayer->GetInfluence());
}

// Linux XP2 RVA 0x2c8d0a0
const GameCore::Interfaces::IInfluenceMap1 * Player::GetInfluenceMap() const {
    if (m_pkPlayer != nullptr) return new GameCore::Exports::InfluenceMap(m_pkPlayer->m_pkInfluenceMap);
    return new GameCore::Exports::InfluenceMap(&m_pkCachePlayer->GetInfluenceMap());
}

// Linux XP2 RVA 0x2c8cc20
const GameCore::Interfaces::IPlayerReligion1 * Player::GetReligion() const {
    if (m_pkPlayer != nullptr) return new GameCore::Exports::PlayerReligion(const_cast<GameCore::Player::Religion *>(&m_pkPlayer->GetReligion()));
    return new GameCore::Exports::PlayerReligion(&m_pkCachePlayer->GetReligion());
}

// Linux XP2 RVA 0x2c8c860
const GameCore::Interfaces::IPlayerTechs1 * Player::GetTechs() const {
    if (m_pkPlayer != nullptr) return new GameCore::Exports::PlayerTechs(const_cast<GameCore::Player::Techs *>(&m_pkPlayer->GetTechs()));
    return new GameCore::Exports::PlayerTechs(&m_pkCachePlayer->GetTechs());
}

// Linux XP2 RVA 0x2c8caa0
const GameCore::Interfaces::IPlayerTrade1 * Player::GetTrade() const {
    if (m_pkPlayer != nullptr) return new GameCore::Exports::PlayerTrade(const_cast<GameCore::Player::Trade *>(&m_pkPlayer->GetTrade()));
    return new GameCore::Exports::PlayerTrade(&m_pkCachePlayer->GetTrade());
}

// Linux XP2 RVA 0x2c8cb60
const GameCore::Interfaces::IPlayerTreasury1 * Player::GetTreasury() const {
    if (m_pkPlayer != nullptr) return new GameCore::Exports::PlayerTreasury(const_cast<GameCore::Player::Treasury *>(&m_pkPlayer->GetTreasury()));
    return new GameCore::Exports::PlayerTreasury(&m_pkCachePlayer->GetTreasury());
}

// Linux XP2 RVA 0x2c8cce0
const GameCore::Interfaces::IPlayerUnits1 * Player::GetUnits() const {
    if (m_pkPlayer != nullptr) return new GameCore::Exports::PlayerUnits(const_cast<GameCore::Player::Units *>(&m_pkPlayer->GetUnits()));
    return new GameCore::Exports::PlayerUnits(&m_pkCachePlayer->GetUnits());
}

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameClimateManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameEras.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameHistoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameTechs.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapFeature.h"
#include "Civ6/Src/GameCore/Core/Exports/Export_MapImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitOperations.h"

namespace GameCore::Exports {

void Player::operator delete(void* p) { Context::Free(p); }

Player::~Player() {
    if (m_pkPlayer && GameCore::Context::Globals::GetEngineUtility())
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
}

// Linux XP2 RVA 0x2c8c2d0
void* Player::operator new(size_t bytes) { return Context::Allocate(bytes); }

} // namespace GameCore::Exports
