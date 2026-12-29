#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Barbarian {

class UniqueUnitClaimData {
public:
    GameCore::UnitTypes m_eUnitType;
    int m_iTribeIndex;
    int m_iTurnClaimed;
    // XP2 declaration 0x263d6b0
    UniqueUnitClaimData();
    // XP2 declaration 0x263c800
    AutoVariableString toString() const;
};

} // namespace GameCore::Barbarian

namespace GameCore::Barbarian { class UniqueUnitClaimData; }

namespace GameCore::Barbarian {

using UniqueUnitClaimList = eastl::vector<GameCore::Barbarian::UniqueUnitClaimData, eastl::allocator>;

} // namespace GameCore::Barbarian

class AutoVariableString;
namespace GameCore::Barbarian { class Instance; }
namespace GameCore::Barbarian { class Manager; }
namespace GameCore::City { class Instance; }
namespace GameCore::Definition { class BarbarianTribe_MapConditionSet; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"

#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Barbarian { class ClansManager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Barbarian::ClansManager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Barbarian::ClansManager &);
}

namespace GameCore::Barbarian {

class ClansManager {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Barbarian::ClansManager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Barbarian::ClansManager &);
public:
    static const int BARBARIAN_CLANSMANAGER_LOGGING_CLANSTATS = -1115437972;
    static const int BARBARIAN_CLANSMANAGER_LOGGING_PLAYERSTATS = -280271758;
    static const int BARBARIAN_CLANSMANAGER_LOGGING_EVENTS = -847619471;
private:
    GameCore::Message::Handle m_kOnTribeCreated;
    GameCore::Message::Handle m_kOnTribeDestroyed;
    GameCore::Message::Handle m_kOnTribeStoleTech;
    GameCore::Message::Handle m_kOnTribeClaimedUniqueUnit;
    GameCore::Message::Handle m_kOnTribeConvertedToCiv;
    GameCore::Message::Handle m_kOnTribeRaided;
    GameCore::Message::Handle m_kOnTribeHired;
    GameCore::Message::Handle m_kOnTribeBribed;
    GameCore::Message::Handle m_kOnTribeBribeExpired;
    GameCore::Message::Handle m_kOnTribeRansomed;
    GameCore::Message::Handle m_kOnTribeIncited;
    GameCore::Message::Handle m_kOnCityBuilt;
    GameCore::Message::Handle m_kOnGameTurnEnded;
    GameCore::ParentPtr<GameCore::Barbarian::Manager> m_pBarbarianManager;
    GameCore::Barbarian::UniqueUnitClaimList m_aUniqueUnitClaims;
    int m_iUniqueUnitClaimCounter;
    int m_iConversionPointThreshold;
public:
    // XP2 declaration 0x2636e20
    ClansManager() = default;
    // XP2 declaration 0x2637020
    virtual void Initialize(GameCore::Barbarian::Manager * pkParent);
    // XP2 declaration 0x26377a0
    virtual void Uninitialize();
    // XP2 declaration 0x2637840
    virtual void Reset();
    // XP2 declaration 0x2637890
    static bool IsActive();
    // XP2 declaration 0x26378b0
    void DoTurnActivate(bool bFirstActivation);
    // XP2 declaration 0x2638980
    void OnGameStarted();
    // XP2 declaration 0x2638b80
    void InitializePostLoad();
    // XP2 declaration 0x263c5c0
    void LogEvent(int iTribeIndex, ::String::Basic sEvent);
    // XP2 declaration 0x2638c40
    GameCore::BarbarianTribeTypes SelectTribeTypeForPlot(GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2638d60
    int GetTribePriorityForPlot(GameCore::BarbarianTribeTypes eTribeType, GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2638ec0
    static bool TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet * pkSetInfo, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2639230
    void OnUnitEnterBarbarianCamp(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2639430
    void ClearCamp(GameCore::PlotCoord kCampLocation, GameCore::PlayerTypes ePlayer, GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2639930
    void OnViewForeignUnit(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkFromPlot);
    // XP2 declaration 0x2639ab0
    void OnForeignUnitMovedNearCamp(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkCampPlot);
    // XP2 declaration 0x2639b50
    bool CanTribeTrainUnit(const GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnitType) const;
    // XP2 declaration 0x2639f60
    bool IsClanExcludeUnitType(GameCore::UnitTypes eUnitType) const;
    // XP2 declaration 0x26380f0
    int SelectNextTribeToClaimUniqueUnit();
    // XP2 declaration 0x2639ff0
    bool CanTribeClaimUniqueUnit(GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnitType) const;
    // XP2 declaration 0x2638250
    bool AttemptTribeClaimUniqueUnit(GameCore::Barbarian::Instance * pkTribe);
    // XP2 declaration 0x2639bb0
    int GetUniqueUnitClaimTribe(GameCore::UnitTypes eUnitType) const;
    // XP2 declaration 0x2639fa0
    int CountTribeUniqueUnitClaims(int iTribeIndex) const;
    // XP2 declaration 0x2639c20
    bool IsUnitAllowedByTribeData(const GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnitType) const;
    // XP2 declaration 0x263a260
    GameCore::TechTypes GetBestTechStealForTribe(GameCore::Barbarian::Instance * pkTribe) const;
    // XP2 declaration 0x2639870
    void GrantBoostsFromStolenTechs(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2708f40
    int GetConversionPointThreshold() const;
    // XP2 declaration 0x2638ba0
    void RefreshAllTribeConversionValidity();
    // XP2 declaration 0x2637a90
    bool CanTribeConvertToMinorCivNow(GameCore::Barbarian::Instance * pkTribe) const;
    // XP2 declaration 0x2637ad0
    void ConvertTribeToMinorCiv(GameCore::Barbarian::Instance * pkTribe);
    // XP2 declaration 0x263a460
    int CountConversionCandidatesAvailable() const;
    // XP2 declaration 0x263a4e0
    bool IsTribeValidCityLocation(const GameCore::Barbarian::Instance * pkTribe) const;
    // XP2 declaration 0x263a7f0
    int GetOperationInterval(const GameCore::Barbarian::Instance & kTribe, GameCore::Player::Operations::Types::TypeHash eOperationTypeHash) const;
    // XP2 declaration 0x263a880
    int GetOperationConversionPointChange(const GameCore::Barbarian::Instance & kTribe, GameCore::Player::Operations::Types::TypeHash eOperationTypeHash) const;
    // XP2 declaration 0x263a9b0
    GameCore::UnitTypes SelectBestTribeHireUnit(const GameCore::Barbarian::Instance & kTribe) const;
    // XP2 declaration 0x263a910
    int GetRaidClanGoldReward(int iTribeIndex, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x263abe0
    int GetHireClanGoldCost(int iTribeIndex, GameCore::PlayerTypes ePlayer, GameCore::UnitTypes eUnitType) const;
    // XP2 declaration 0x263ac70
    int GetBribeClanGoldCost(int iTribeIndex, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x263ad80
    int GetRansomClanGoldCost(int iTribeIndex, GameCore::PlayerTypes ePlayer, GameCore::Unit::Instance * pkTargetUnit) const;
    // XP2 declaration 0x263ae10
    int GetInciteClanGoldCost(int iTribeIndex, GameCore::PlayerTypes eByPlayer, GameCore::PlayerTypes eAgainstPlayer) const;
    void LogClanSpawned(GameCore::Barbarian::Instance &);
    void LogClanDestroyed(GameCore::Barbarian::Instance &);
    // XP2 declaration 0x263c7a0
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x26389a0
    void RebuildUniqueUnitClaimList();
    // XP2 declaration 0x263a1c0
    void TribeClaimUniqueUnit(int iTribeIndex, int iClaimIndex);
    // XP2 declaration 0x263a510
    void ClearTribeUniqueUnitClaim(GameCore::UnitTypes eUnitType);
    // XP2 declaration 0x263a560
    void PopulatePlayerStatsFromTribe(GameCore::Player::Instance & kPlayer, GameCore::Barbarian::Instance * pkTribe) const;
    // XP2 declaration 0x263a190
    GameCore::EraTypes GetCurrentEra() const;
    // XP2 declaration 0x2637070
    void SubscribeToSignals();
    // XP2 declaration 0x26377b0
    void UnsubscribeFromSignals();
    // XP2 declaration 0x263aea0
    void OnTribeCreated(GameCore::Barbarian::Instance * pkTribe);
    // XP2 declaration 0x263af10
    void OnTribeDestroyed(GameCore::Barbarian::Instance * pkTribe);
    // XP2 declaration 0x263b250
    void OnTribeClaimedUniqueUnit(GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnit);
    // XP2 declaration 0x263b140
    void OnTribeStoleTech(GameCore::Barbarian::Instance * pkTribe, GameCore::TechTypes eTech);
    // XP2 declaration 0x263b360
    void OnTribeConvertedToCiv(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x263b470
    void OnTribeRaided(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer);
    // XP2 declaration 0x263b580
    void OnTribeHired(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer, GameCore::UnitTypes eHiredUnit);
    // XP2 declaration 0x263b8b0
    void OnTribeBribed(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer);
    // XP2 declaration 0x263bb20
    void OnTribeBribeExpired(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer);
    // XP2 declaration 0x263bca0
    void OnTribeRansomed(GameCore::Barbarian::Instance * pkTribe, GameCore::Unit::Instance * pkUnit, GameCore::PlayerTypes eByPlayer);
    // XP2 declaration 0x263c040
    void OnTribeIncited(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer, GameCore::PlayerTypes eAgainstPlayer);
    // XP2 declaration 0x263c710
    void OnCityBuilt(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x263c460
    void OnGameTurnEnded(uint uiCurrentTurn);
    // XP2 declaration 0x26376a0
    void InitializeLogging();
    // XP2 declaration 0x2638560
    void LogStats();
};

inline UniqueUnitClaimData::UniqueUnitClaimData()
    : m_eUnitType(static_cast<UnitTypes>(-1)), m_iTribeIndex(-1), m_iTurnClaimed(-1) {}
}

inline int GameCore::Barbarian::ClansManager::GetConversionPointThreshold() const {
    return m_iConversionPointThreshold;
}
