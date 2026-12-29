#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Player {

struct CapturedSpy {
    GameCore::PlayerTypes m_eOwningPlayer;
    uint m_eUnitTypeHash;
    int m_iNameIndex;
    int m_iLevel;
    GameCore::UnitPromotionTypes m_ePromotion;
    ::Types::Vector<GameCore::UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0> > m_ePromotions;
    // XP2 declaration 0x2af4c80
    CapturedSpy();
    // XP2 declaration 0x2af5290
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Player { struct CapturedSpy; }

namespace GameCore::Player {

using CapturedSpyList = eastl::vector<GameCore::Player::CapturedSpy, eastl::allocator>;

} // namespace GameCore::Player

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

namespace GameCore::Player {

struct OffMapSpy {
    uint m_eUnitTypeHash;
    int m_iNameIndex;
    int m_iLevel;
    int m_iExperiencePoints;
    int m_iReturnTurn;
    uint m_aiController;
    GameCore::PlotCoord m_kReturnLocation;
    GameCore::PlayerTypes m_eReturnCityOwner;
    ::Types::Vector<GameCore::UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0> > m_ePromotions;
    GameCore::IDType m_iOldUnitID;
    // XP2 declaration 0x2af4a50
    OffMapSpy();
    // XP2 declaration 0x2af5340
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Player { struct OffMapSpy; }

namespace GameCore::Player {

using OffMapSpyList = eastl::vector<GameCore::Player::OffMapSpy, eastl::allocator>;

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct CityWithSources {
    GameCore::PlayerTypes m_ePlayer;
    uint m_uiID;
    int m_iExpireTurn;
    // XP2 declaration 0x2af4de0
    CityWithSources();
    // XP2 declaration 0x2af5400
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Player { struct CityWithSources; }

namespace GameCore::Player {

using CityWithSourcesList = eastl::vector<GameCore::Player::CityWithSources, eastl::allocator>;

} // namespace GameCore::Player

class AutoVariableString;

#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"

namespace GameCore::Player {

struct MissionHistoryRecord {
    int m_iNameIndex;
    GameCore::UnitOperationTypes m_eOperation;
    uint m_uiTargetCityID;
    GameCore::PlayerTypes m_eTargetPlayer;
    int m_iTargetPlotIndex;
    int m_iCompletionTurn;
    GameCore::Rules::EspionageResultTypes m_eInitialResult;
    GameCore::Rules::EspionageResultTypes m_eEscapeResult;
    int m_iLevelAfterMission;
    int m_iLootInfo;
    // XP2 declaration 0x2af5120
    MissionHistoryRecord();
    // XP2 declaration 0x2af5460
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Player { struct MissionHistoryRecord; }

namespace GameCore::Player {

using MissionHistoryList = eastl::vector<GameCore::Player::MissionHistoryRecord, eastl::allocator>;

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct CounterSpyYieldAward {
    GameCore::YieldTypes m_eYieldType;
    int m_iAmount;
    int m_iPerXLevel;
    // XP2 declaration 0x2af54f0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct TargetCitySpyYieldPercent {
    GameCore::YieldTypes m_eYieldType;
    int m_iPercent;
    // XP2 declaration 0x2af5550
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::City { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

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
    ~Espionage();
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

inline CapturedSpy::CapturedSpy()
    : m_eOwningPlayer(PlayerTypes(-1)), m_eUnitTypeHash(0), m_iNameIndex(-1), m_iLevel(1),
      m_ePromotion(UnitPromotionTypes(-1)) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString CapturedSpy::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eOwningPlayer=%i, m_eUnitTypeHash=%i m_iNameIndex=%i, m_iLevel=%i",
        m_eOwningPlayer, m_eUnitTypeHash, m_iNameIndex, m_iLevel);
    for (const auto & promotion : m_ePromotions) text.append_sprintf(", promotion=%i", promotion);
    return text;
}
}

namespace GameCore::Player {
inline AutoVariableString OffMapSpy::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iNameIndex=%i, m_iLevel=%i, m_iExperiencePoints=%i, m_iReturnTurn=%i, m_aiController=%i, m_iOldUnitID=%i",
        m_iNameIndex, m_iLevel, m_iExperiencePoints, m_iReturnTurn, m_aiController, m_iOldUnitID);
    for (const auto & promotion : m_ePromotions) text.append_sprintf(", promotion=%i", promotion);
    return text;
}
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2af4a50
inline OffMapSpy::OffMapSpy()
    : m_eUnitTypeHash(0), m_iNameIndex(-1), m_iLevel(1), m_iExperiencePoints(0),
      m_iReturnTurn(0), m_aiController(UINT32_MAX),
      m_kReturnLocation(PlotCoord::INVALID_COORD, PlotCoord::INVALID_COORD),
      m_eReturnCityOwner(PlayerTypes::NO_PLAYER) {}

inline CityWithSources::CityWithSources()
    : m_ePlayer(PlayerTypes(-1)), m_uiID(0), m_iExpireTurn(0) {}
}
namespace GameCore::Player {
inline AutoVariableString CityWithSources::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlayer=%i, m_uiID=%i, m_iExpireTurn=%i", m_ePlayer, m_uiID, m_iExpireTurn);
    return text;
}
}

namespace GameCore::Player {
inline MissionHistoryRecord::MissionHistoryRecord()
    : m_iNameIndex(-1), m_eOperation(UnitOperationTypes::NO_OPERATION), m_uiTargetCityID(0),
      m_eTargetPlayer(PlayerTypes::NO_PLAYER), m_iTargetPlotIndex(-1), m_iCompletionTurn(-1),
      m_eInitialResult(Rules::EspionageResultTypes::NO_ESPIONAGE_RESULT),
      m_eEscapeResult(Rules::EspionageResultTypes::NO_ESPIONAGE_RESULT),
      m_iLevelAfterMission(1), m_iLootInfo(-1) {}
}
namespace GameCore::Player {
inline AutoVariableString MissionHistoryRecord::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iNameIndex=%i, m_eOperation=%i, m_uiTargetCityID=%i, m_eTargetPlayer=%i, m_iTargetPlotIndex=%i, m_iCompletionTurn=%i, m_eInitialResult=%i, m_eEscapeResult=%i, m_iLevelAfterMission=%i, m_iLootInfo=%i",
        m_iNameIndex, m_eOperation, m_uiTargetCityID, m_eTargetPlayer, m_iTargetPlotIndex,
        m_iCompletionTurn, m_eInitialResult, m_eEscapeResult, m_iLevelAfterMission, m_iLootInfo);
    return text;
}
}

namespace GameCore::Player {
inline AutoVariableString CounterSpyYieldAward::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYieldType=%i, m_iAmount=%i, m_iPerXLevel=%i",
        m_eYieldType, m_iAmount, m_iPerXLevel);
    return text;
}
}

namespace GameCore::Player {
inline AutoVariableString TargetCitySpyYieldPercent::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYieldType=%i, m_iPercent=%i", m_eYieldType, m_iPercent);
    return text;
}
}

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
namespace GameCore::Player {
inline int Espionage::GetNumSpiesOffMap() const {
    return m_OffMapSpies.get().size();
}
}
namespace GameCore::Player {
inline void Espionage::ChangeGlobalOffenseBonus(int iDelta) {
    m_iGlobalOffenseBonus += iDelta;
}
}
namespace GameCore::Player {
inline void Espionage::ChangeGlobalDefenseBonus(int iDelta) {
    m_iGlobalDefenseBonus += iDelta;
}
}
namespace GameCore::Player {
inline void Espionage::ChangeExtraStealTechBoosts(int iDelta) {
    m_iExtraStealTechBoosts += iDelta;
}
}
namespace GameCore::Player {
inline int Espionage::GetGlobalOffenseBonus() const {
    return m_iGlobalOffenseBonus.get();
}
}
namespace GameCore::Player {
inline int Espionage::GetGlobalDefenseBonus() const {
    return m_iGlobalDefenseBonus.get();
}
}
namespace GameCore::Player {
inline int Espionage::GetExtraStealTechBoosts() const {
    return m_iExtraStealTechBoosts.get();
}
}
namespace GameCore::Player {
inline const GameCore::Player::OffMapSpy * Espionage::GetNthOffMapSpy(int iIndex) const {
    return &m_OffMapSpies.get()[iIndex];
}
}
namespace GameCore::Player {
inline int Espionage::GetSpyCapacity() const {
    return m_iSpyCapacity.get();
}
}
namespace GameCore::Player {
inline const GameCore::Player::CapturedSpyList & Espionage::GetCapturedSpies() const {
    return m_CapturedSpies.get();
}
}
namespace GameCore::Player {
inline const GameCore::Player::CapturedSpy * Espionage::GetNthCapturedSpy(int iIndex) const {
    if (iIndex < 0 || iIndex >= GetNumSpiesCaptured()) return nullptr;
    return &m_CapturedSpies.get()[iIndex];
}
}
namespace GameCore::Player {
inline const GameCore::Player::Instance & Espionage::GetPlayer() const {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline GameCore::Player::Instance & Espionage::EditPlayer() {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline const GameCore::Player::MissionHistoryList & Espionage::GetMissionHistories() const {
    return m_MissionHistories.get();
}
}
namespace GameCore::Player {
inline int Espionage::GetNumSpiesCaptured() const {
    return m_CapturedSpies.get().size();
}
}
