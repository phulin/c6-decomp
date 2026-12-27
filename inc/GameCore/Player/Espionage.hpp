#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/ParentPtr.hpp"
#include "GameCore/Player/CapturedSpy.hpp"
#include "GameCore/Player/CapturedSpyList.hpp"
#include "GameCore/Player/CityWithSources.hpp"
#include "GameCore/Player/CounterSpyYieldAward.hpp"
#include "GameCore/Player/MissionHistoryList.hpp"
#include "GameCore/Player/MissionHistoryRecord.hpp"
#include "GameCore/Player/OffMapSpy.hpp"
#include "GameCore/Player/TargetCitySpyYieldPercent.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Rules/EspionageResultTypes.hpp"
#include "GameCore/UnitOperationTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "uint.hpp"

namespace GameCore::Player { class Espionage; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Espionage &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Espionage &);
}

namespace GameCore::Player {

class Espionage {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Espionage &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Espionage &);
    FAutoArchiveClassContainer<GameCore::Player::Espionage> m_syncArchive;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
    FAutoVariable<int, GameCore::Player::Espionage> m_iGlobalOffenseBonus;
    FAutoVariable<int, GameCore::Player::Espionage> m_iGlobalDefenseBonus;
    FAutoVariable<int, GameCore::Player::Espionage> m_iExtraStealTechBoosts;
    FAutoVariable<int, GameCore::Player::Espionage> m_iSpyCapacity;
    FAutoVariable<eastl::vector<GameCore::Player::CapturedSpy, eastl::allocator>, GameCore::Player::Espionage> m_CapturedSpies;
    FAutoVariable<eastl::vector<GameCore::Player::OffMapSpy, eastl::allocator>, GameCore::Player::Espionage> m_OffMapSpies;
    FAutoVariable<eastl::vector<GameCore::Player::CityWithSources, eastl::allocator>, GameCore::Player::Espionage> m_CitiesWithSources;
    FAutoVariable<eastl::vector<GameCore::Player::MissionHistoryRecord, eastl::allocator>, GameCore::Player::Espionage> m_MissionHistories;
    FAutoVariable<eastl::vector<GameCore::Player::CounterSpyYieldAward, eastl::allocator>, GameCore::Player::Espionage> m_aCounterSpyYieldAward;
    FAutoVariable<eastl::vector<GameCore::Player::TargetCitySpyYieldPercent, eastl::allocator>, GameCore::Player::Espionage> m_aTargetCitySpyYieldPercent;
    GameCore::Message::Handle m_cityOccupiedHandle;
    GameCore::Message::Handle m_playerDefeatedHandle;
    GameCore::Message::Handle m_spyDisruptRocketryHandle;
    GameCore::Message::Handle m_spyGreatWorkHeistHandle;
    GameCore::Message::Handle m_spyRecruitPartisansHandle;
    GameCore::Message::Handle m_spySabotageProductionHandle;
    GameCore::Message::Handle m_spySiphonFundsHandle;
    GameCore::Message::Handle m_spyStealTechBoostHandle;
    GameCore::Message::Handle m_spyFabricateScandalHandle;
    GameCore::Message::Handle m_spyFomentUnrestHandle;
    GameCore::Message::Handle m_spyNeutralizeGovernorHandle;
    GameCore::Message::Handle m_spyBreachDamHandle;
public:
    // XP2 declaration 0x2af0700
    Espionage();
    // XP2 declaration 0x2af0df0
    ~Espionage() = default;
    // XP2 declaration 0x2af0f20
    GameCore::Player::Espionage & operator=(const GameCore::Player::Espionage & rhs);
    // XP2 declaration 0x2af1000
    void Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2af19f0
    void Uninitialize();
    // XP2 declaration 0x2af0d00
    void Reset();
    // XP2 declaration 0x2af1ad0
    void DoTurn();
    // XP2 declaration 0x2af1ec0
    void CheckNotifications();
    // XP2 declaration 0x21d6390
    int GetSpyCapacity() const;
    // XP2 declaration 0x2af1f30
    void ChangeSpyCapacity(int iDelta);
    // XP2 declaration 0x2af1f90
    int GetSpyingOnLevel(GameCore::PlayerTypes eOpponent) const;
    // XP2 declaration 0x2af2440
    int GetSpyNameIndex(GameCore::PlayerTypes eOpponent) const;
    // XP2 declaration 0x2af2160
    int GetPromotionGlobalOffenseBonus() const;
    // XP2 declaration 0x2af22d0
    int GetPromotionGlobalDefenseBonus() const;
    // XP2 declaration 0x2bea380
    int GetGlobalOffenseBonus() const;
    // XP2 declaration 0x2421980
    void ChangeGlobalOffenseBonus(int iDelta);
    // XP2 declaration 0x2bea3c0
    int GetGlobalDefenseBonus() const;
    // XP2 declaration 0x24219a0
    void ChangeGlobalDefenseBonus(int iDelta);
    // XP2 declaration 0x2db58c0
    int GetExtraStealTechBoosts() const;
    // XP2 declaration 0x24219d0
    void ChangeExtraStealTechBoosts(int iDelta);
    // XP2 declaration 0x2af25f0
    void MoveSpyOffMap(GameCore::Unit::Instance * pkSpy, int iReturnTurn, GameCore::PlotCoord kReturnLocation);
    // XP2 declaration 0x21d63a0
    int GetNumSpiesOffMap() const;
    // XP2 declaration 0x2704950
    const GameCore::Player::OffMapSpy * GetNthOffMapSpy(int iIndex) const;
    // XP2 declaration 0x2af1bc0
    void TurnStartReturnSpies();
    // XP2 declaration 0x2af27b0
    GameCore::Unit::Instance * AddReturningSpy(GameCore::Player::OffMapSpy * pkSpy);
    // XP2 declaration 0x2af29b0
    void RemoveOffMapSpy(GameCore::Player::OffMapSpy * pkSpy);
    // XP2 declaration 0x2af2ac0
    void AddCapturedSpy(GameCore::Unit::Instance * pkSpy);
    // XP2 declaration 0x2af2c00
    void RemoveCapturedSpy(GameCore::PlayerTypes eOwner, int iNameIndex);
    // XP2 declaration 0x2c6e4a0
    const GameCore::Player::CapturedSpyList & GetCapturedSpies() const;
    // XP2 declaration 0x27cf200
    int GetNumSpiesCaptured() const;
    // XP2 declaration 0x27cf210
    const GameCore::Player::CapturedSpy * GetNthCapturedSpy(int iIndex) const;
    // XP2 declaration 0x2af2cc0
    const GameCore::Player::CapturedSpy * GetCapturedSpy(GameCore::PlayerTypes eOwner, int iNameIndex) const;
    // XP2 declaration 0x2af2d20
    void ReturnAllCapturedSpies();
    // XP2 declaration 0x2af2ea0
    void AddCityWithSources(GameCore::Player::CityID kID);
    // XP2 declaration 0x2af2f60
    bool IsCityWithSources(GameCore::Player::CityID kID) const;
    // XP2 declaration 0x2af1af0
    void TurnStartExpireSources();
    // XP2 declaration 0x2af2fd0
    int GetSourceTurnsRemaining(GameCore::City::Instance * pkCity) const;
    // XP2 declaration 0x2af3060
    void AddCounterSpyYieldAwardPerLevel(GameCore::YieldTypes eYield, int iAmount, int iPerXAmount);
    // XP2 declaration 0x2af3090
    void RemoveCounterSpyYieldAwardPerLevel(GameCore::YieldTypes eYield, int iAmount, int iPerXAmount);
    // XP2 declaration 0x2af3190
    GameCore::FixedPoint GetCounterSpyYieldAwardPerLevel(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2af3260
    void ChangeTargetCitySpyYieldPercent(GameCore::YieldTypes eYield, int iPercent);
    // XP2 declaration 0x2af3360
    int GetTargetCitySpyYieldPercent(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2af3420
    bool HasEscapingSpy() const;
    // XP2 declaration 0x2af3540
    bool IsTrackingSpy() const;
    // XP2 declaration 0x2af3700
    const GameCore::Unit::Instance * GetNextEscapingSpy() const;
    // XP2 declaration 0x2af3810
    const GameCore::Unit::Instance * GetNextPursuedSpy() const;
    // XP2 declaration 0x2af16b0
    void OnCityCaptured(GameCore::PlayerTypes prevOwner, const GameCore::City::Instance * city);
    // XP2 declaration 0x2af39e0
    void AddSpyMission(int iNameIndex, GameCore::UnitOperationTypes eOperation, GameCore::PlayerTypes eTarget, int iPlotIndex, uint cityID, GameCore::Rules::EspionageResultTypes eInitialResult, int iNewLevel, int iLootInfo);
    // XP2 declaration 0x2af3ae0
    void UpdateWithEscapeResult(int iNameIndex, GameCore::UnitOperationTypes eOperation, GameCore::PlayerTypes eTarget, uint cityID, GameCore::Rules::EspionageResultTypes eEscapeResult, int iNewLevel);
    // XP2 declaration 0x27cf250
    const GameCore::Player::MissionHistoryList & GetMissionHistories() const;
    GameCore::Player::MissionHistoryList & EditMissionHistories();
    // XP2 declaration 0x2af47c0
    const GameCore::Player::Instance & GetPlayer() const;
    // XP2 declaration 0x2af4be0
    GameCore::Player::Instance & EditPlayer();
private:
    // XP2 declaration 0x2af1870
    void OnPlayerDestroyed(GameCore::Player::Instance * destroyedPlayer);
    // XP2 declaration 0x2af18f0
    void OnSpySuccessful(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkCity, bool bDetected);
};

} // namespace GameCore::Player
