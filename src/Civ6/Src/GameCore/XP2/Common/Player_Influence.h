#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

namespace GameCore::Player { class Influence; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Influence &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Influence &);
}

namespace GameCore::Player {

class Influence {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Influence &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Influence &);
    static const int GAME_INFLUENCE_LOGGING = -1926703983;
    FAutoArchiveClassContainer<GameCore::Player::Influence> m_syncArchive;
    FAutoVariable<bool, GameCore::Player::Influence> m_isInitialized;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Influence> m_xPointsEarned;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Influence> m_xBasePointsPerTurn;
    FAutoVariable<bool, GameCore::Player::Influence> m_bNotEarningPoints;
    FAutoVariable<int, GameCore::Player::Influence> m_iPointsThreshold;
    FAutoVariable<int, GameCore::Player::Influence> m_iTokensPerThreshold;
    FAutoVariable<int, GameCore::Player::Influence> m_iTokensToGive;
    FAutoVariable<int, GameCore::Player::Influence> m_iDuplicateFirstTokens;
    FAutoVariable<int, GameCore::Player::Influence> m_iTokensOnFirstToMeet;
    FAutoVariable<int, GameCore::Player::Influence> m_iTokensOnTradeRouteStarted;
    FAutoVariable<int, GameCore::Player::Influence> m_iDuplicateTokensWhenRivalGovernment;
    FAutoVariable<int, GameCore::Player::Influence> m_iDuplicateTokensWhenTradeRouteTo;
    FAutoVariable<int, GameCore::Player::Influence> m_iDuplicateTokensWhenSameReligion;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence> m_aiTokensReceived;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence> m_aiVirtualTokensReceived;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence> m_aiTokensReceivedModifier;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence> m_aiMaxTokensReceived;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence> m_aiOpenBordersCount;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence> m_aiLevyDiscountPercent;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence> m_aiCopyLuxuriesCount;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence> m_aiCopyStrategicsCount;
    FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Influence> m_disallowTokensFrom;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Influence> m_axYieldPerGivenToken;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Influence> m_axYieldPerTributary;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Influence> m_axYieldModifierPerTributary;
    FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence> m_eSuzerain;
    FAutoVariable<int, GameCore::Player::Influence> m_iSuzerainChangedCount;
    FAutoVariable<int, GameCore::Player::Influence> m_iSuzerainUniqueBonusDisabledCount;
    FAutoVariable<int, GameCore::Player::Influence> m_iLevyTurnCounter;
    FAutoVariable<int, GameCore::Player::Influence> m_iSuzerainVisibilityCounter;
    FAutoVariable<int, GameCore::Player::Influence> m_iLevyDiscountPercent;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
    bool m_bGivingTokensConsidered;
public:
    // XP2 declaration 0x2b1f5f0
    Influence();
    // XP2 declaration 0x2b1f540
    void Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2b206f0
    void Uninitialize();
    // XP2 declaration 0x2b202b0
    void Reset();
    // XP2 declaration 0x2b25010
    const GameCore::Player::Instance & GetPlayer() const;
    // XP2 declaration 0x2b25870
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2b207a0
    void DoTurn();
    // XP2 declaration 0x2b20960
    bool CanGiveInfluence() const;
    // XP2 declaration 0x2b20f90
    bool CanGiveTokensToAnyPlayer() const;
    // XP2 declaration 0x2b21000
    bool CanGiveTokensToPlayer(GameCore::PlayerTypes toPlayer) const;
    // XP2 declaration 0x2b21140
    bool GiveTokenToPlayer(GameCore::PlayerTypes toPlayer);
    // XP2 declaration 0x2b21180
    bool GiveFreeTokenToPlayer(GameCore::PlayerTypes toPlayer);
    // XP2 declaration 0x2b215d0
    int CountTokensGivenToAnyPlayer() const;
    // XP2 declaration 0x2b21660
    int CountTributaries() const;
    // XP2 declaration 0x27de9c0
    GameCore::FixedPoint GetPointsEarned() const;
    // XP2 declaration 0x2b20a00
    GameCore::FixedPoint GetPointsPerTurn() const;
    // XP2 declaration 0x24287f0
    void SetNotEarningPoints(bool bNewValue);
    bool IsNotEarningPoints() const;
    // XP2 declaration 0x2b216f0
    void SetBasePointsPerTurn(GameCore::FixedPoint value);
    // XP2 declaration 0x2421460
    void ChangeBasePointsPerTurn(GameCore::FixedPoint change);
    // XP2 declaration 0x20dec50
    int GetPointsThreshold() const;
    // XP2 declaration 0x208ec50
    int GetTokensPerThreshold() const;
    // XP2 declaration 0x208ec40
    int GetTokensToGive() const;
    // XP2 declaration 0x2b21770
    void SetTokensToGive(int value);
    // XP2 declaration 0x2423e90
    void ChangeTokensToGive(int change);
    // XP2 declaration 0x243ada0
    int GetDuplicateFirstTokens() const;
    // XP2 declaration 0x2b21830
    void SetDuplicateFirstTokens(int value);
    // XP2 declaration 0x2420f40
    void ChangeDuplicateFirstTokens(int change);
    // XP2 declaration 0x243b470
    int GetTokensOnFirstToMeet() const;
    // XP2 declaration 0x2b21870
    void SetTokensOnFirstToMeet(int value);
    // XP2 declaration 0x2421aa0
    void ChangeTokensOnFirstToMeet(int change);
    // XP2 declaration 0x243b480
    int GetTokensOnTradeRouteStarted() const;
    // XP2 declaration 0x2b218b0
    void SetTokensOnTradeRouteStarted(int value);
    // XP2 declaration 0x2421ae0
    void ChangeTokensOnTradeRouteStarted(int change);
    // XP2 declaration 0x243adb0
    int GetDuplicateTokensWhenRivalGovernment() const;
    // XP2 declaration 0x2b218f0
    void SetDuplicateTokensWhenRivalGovernment(int value);
    // XP2 declaration 0x2420f80
    void ChangeDuplicateTokensWhenRivalGovernment(int change);
    // XP2 declaration 0x243adc0
    int GetDuplicateTokensWhenTradeRouteTo() const;
    // XP2 declaration 0x2b21930
    void SetDuplicateTokensWhenTradeRouteTo(int value);
    // XP2 declaration 0x2420fc0
    void ChangeDuplicateTokensWhenTradeRouteTo(int change);
    // XP2 declaration 0x208ec70
    int GetDuplicateTokensWhenSameReligion() const;
    // XP2 declaration 0x2b21970
    void SetDuplicateTokensWhenSameReligion(int value);
    // XP2 declaration 0x2428900
    void ChangeDuplicateTokensWhenSameReligion(int change);
    // XP2 declaration 0x2b219b0
    GameCore::FixedPoint GetYieldFromGivenTokens(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2b21a40
    GameCore::FixedPoint GetYieldPerGivenToken(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2b21a90
    void SetYieldPerGivenToken(GameCore::YieldTypes yield, GameCore::FixedPoint value);
    // XP2 declaration 0x2422030
    void ChangeYieldPerGivenToken(GameCore::YieldTypes yield, GameCore::FixedPoint change);
    // XP2 declaration 0x2b21ae0
    GameCore::FixedPoint GetYieldFromTributaries(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2b21b70
    GameCore::FixedPoint GetYieldPerTributary(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2b21bc0
    void SetYieldPerTributary(GameCore::YieldTypes yield, GameCore::FixedPoint value);
    // XP2 declaration 0x2421fc0
    void ChangeYieldPerTributary(GameCore::YieldTypes yield, GameCore::FixedPoint change);
    // XP2 declaration 0x2b21c10
    GameCore::FixedPoint GetYieldModifierFromTributaries(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2b21ca0
    GameCore::FixedPoint GetYieldModifierPerTributary(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2b21cf0
    void SetYieldModifierPerTributary(GameCore::YieldTypes yield, GameCore::FixedPoint value);
    // XP2 declaration 0x2422110
    void ChangeYieldModifierPerTributary(GameCore::YieldTypes yield, GameCore::FixedPoint change);
    // XP2 declaration 0x2b21d40
    bool CanLevyMilitary(GameCore::PlayerTypes subjectPlayer) const;
    // XP2 declaration 0x2b21f60
    int GetLevyMilitaryCost(GameCore::PlayerTypes subjectPlayer) const;
    // XP2 declaration 0x2b221d0
    void LevyMilitary(GameCore::PlayerTypes subjectPlayer);
    // XP2 declaration 0x2b22430
    void ReturnLeviedMilitary(GameCore::PlayerTypes subjectPlayer);
    // XP2 declaration 0x2b22680
    bool IsGivingTokensConsidered() const;
    // XP2 declaration 0x2b217f0
    void SetGivingTokensConsidered(bool considered);
    // XP2 declaration 0x2b21ec0
    bool CanReceiveInfluence() const;
    // XP2 declaration 0x2b210a0
    bool CanReceiveInfluenceFrom(GameCore::PlayerTypes fromPlayer) const;
    // XP2 declaration 0x2b22690
    void BlockInfluenceFrom(GameCore::PlayerTypes fromPlayer);
    // XP2 declaration 0x2b22a20
    void UnblockInfluenceFrom(GameCore::PlayerTypes fromPlayer);
    // XP2 declaration 0x2b21450
    int GetTokensReceived(GameCore::PlayerTypes fromPlayer) const;
    // XP2 declaration 0x2b24e60
    int GetMaxTokensReceived(GameCore::PlayerTypes fromPlayer) const;
    // XP2 declaration 0x2b21510
    void ChangeTokensReceived(GameCore::PlayerTypes fromPlayer, int iDelta);
    int GetTokensReceivedModifier(GameCore::PlayerTypes) const;
    // XP2 declaration 0x2b22aa0
    void ChangeVirtualTokensReceived(GameCore::PlayerTypes fromPlayer, int iDelta);
    // XP2 declaration 0x2b21490
    int GetVirtualTokensReceived(GameCore::PlayerTypes fromPlayer) const;
    // XP2 declaration 0x2b24b50
    void ChangeTokensReceivedModifier(GameCore::PlayerTypes fromPlayer, int iDelta);
    // XP2 declaration 0x2b22c70
    int GetMostTokensReceived() const;
    // XP2 declaration 0x2b22ce0
    int GetTotalTokensReceived() const;
    // XP2 declaration 0x2b22d50
    int GetEnemyNonVirtualTokensReceived(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b20950
    GameCore::PlayerTypes GetSuzerain() const;
    // XP2 declaration 0x208ec60
    bool HasSuzerain() const;
    // XP2 declaration 0x29eb580
    int GetSuzerainChangedCount() const;
    // XP2 declaration 0x2b22de0
    bool IsSuzerainUniqueBonusDisabled() const;
    // XP2 declaration 0x2b22df0
    void ChangeSuzerainUniqueBonusDisabledCount(int iChange);
    // XP2 declaration 0x2b22e70
    int GetLevyTurnCounter() const;
    // XP2 declaration 0x2b22e80
    int GetLevyTurnLimit() const;
    // XP2 declaration 0x29eb570
    bool HasLevyActive() const;
    // XP2 declaration 0x2b22ea0
    void IncrementOpenBordersCount(GameCore::PlayerTypes toPlayer);
    // XP2 declaration 0x2b22fa0
    void DecrementOpenBordersCount(GameCore::PlayerTypes toPlayer);
    // XP2 declaration 0x2b231c0
    void IncrementCopyLuxuriesCount(GameCore::PlayerTypes toPlayer);
    // XP2 declaration 0x2b23330
    void DecrementCopyLuxuriesCount(GameCore::PlayerTypes toPlayer);
    // XP2 declaration 0x2b230a0
    void IncrementCopyStrategicsCount(GameCore::PlayerTypes toPlayer);
    // XP2 declaration 0x2b23120
    void DecrementCopyStrategicsCount(GameCore::PlayerTypes toPlayer);
    // XP2 declaration 0x2b231a0
    int GetCopyStrategicsCount(GameCore::PlayerTypes toPlayer) const;
    // XP2 declaration 0x2b24ed0
    void GrantPlayerSuzerainship(GameCore::PlayerTypes fromPlayer);
    // XP2 declaration 0x2b24f90
    void RemoveNonSuzerainTokens();
    // XP2 declaration 0x2b234a0
    void OnGovernmentEnacted(GameCore::Player::Instance * player, GameCore::GovernmentTypes newGovernment);
    // XP2 declaration 0x2b23570
    void OnGovernmentRetracted(GameCore::Player::Instance * player, GameCore::GovernmentTypes oldGovernment);
    // XP2 declaration 0x2b23640
    void OnPlayerResourcesChanged(GameCore::Player::Instance * player, GameCore::ResourceTypes resource, GameCore::ResourceOwnershipTypes ownershipType, int amountChanged);
    // XP2 declaration 0x2b238e0
    void OnPlayersMet(GameCore::Player::Instance * firstPlayer, GameCore::Player::Instance * secondPlayer);
    // XP2 declaration 0x2b23d00
    void OnWarDeclared(GameCore::Player::Instance * offender, GameCore::Player::Instance * defender, GameCore::WarTypes warType);
    // XP2 declaration 0x2b23e20
    void OnPeaceDeclared(GameCore::Player::Instance * offender, GameCore::Player::Instance * defender);
    // XP2 declaration 0x2b23f30
    void OnPlayerDestroyed(GameCore::Player::Instance * player);
    // XP2 declaration 0x2b24030
    void OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance * city);
    // XP2 declaration 0x2b24160
    void OnTradeRouteStarted(GameCore::Player::CityID origin, GameCore::Player::CityID destination);
    // XP2 declaration 0x2b22120
    GameCore::FixedPoint GetLevyDiscountPercent(GameCore::FixedPoint iOldValue) const;
    // XP2 declaration 0x2b24290
    void AddLevyDiscountPercent(int iNewValue);
    // XP2 declaration 0x2b242b0
    void RemoveLevyDiscountPercent(int iRemoveValue);
private:
    // XP2 declaration 0x2b20220
    void InitializeLogging() const;
    // XP2 declaration 0x2b21550
    void LogTokenGiven(GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver, bool hadUnique) const;
    // XP2 declaration 0x2b24cc0
    void LogEvent(const char * sEvent, GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver) const;
    // XP2 declaration 0x2b24dc0
    void LogUnique(GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver, bool hadUnique) const;
    // XP2 declaration 0x2b20ae0
    void CheckForTokensEarned();
    // XP2 declaration 0x2b24310
    void SetPointsEarned(GameCore::FixedPoint value);
    // XP2 declaration 0x2b25800
    void ChangePointsEarned(GameCore::FixedPoint change);
    // XP2 declaration 0x2b243a0
    void SetPointsThreshold(int value);
    // XP2 declaration 0x2b25a60
    void ChangePointsThreshold(int change);
    // XP2 declaration 0x2b24400
    void SetTokensPerThreshold(int value);
    // XP2 declaration 0x2b25a90
    void ChangeTokensPerThreshold(int change);
    // XP2 declaration 0x2b23fb0
    void ClearAllTokensReceived();
    // XP2 declaration 0x2b22710
    void SetTokensReceived(GameCore::PlayerTypes fromPlayer, int value);
    // XP2 declaration 0x2b22ae0
    void SetVirtualTokensReceived(GameCore::PlayerTypes fromPlayer, int value);
    // XP2 declaration 0x2b24460
    void UpdateSuzerain();
    // XP2 declaration 0x2b20ec0
    void IncrementLevyTurnCounter();
    // XP2 declaration 0x2b22610
    void ResetLevyTurnCounter();
    // XP2 declaration 0x2b20c20
    void ManageIndividualLevies();
    // XP2 declaration 0x2b20be0
    void CheckSendTokenNotification();
    void InitializeSignals();
    void UninitializeSignals();
};

inline bool Influence::HasSuzerain() const {
    return GetSuzerain() != PlayerTypes::NO_PLAYER;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b25010
inline const GameCore::Player::Instance & Influence::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b25870
inline GameCore::Player::Instance & Influence::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
namespace GameCore::Player {
inline int Influence::GetTokensToGive() const {
    return m_iTokensToGive.get();
}
}
namespace GameCore::Player {
inline int Influence::GetTokensPerThreshold() const {
    return m_iTokensPerThreshold.get();
}
}
namespace GameCore::Player {
inline int Influence::GetDuplicateTokensWhenSameReligion() const {
    return m_iDuplicateTokensWhenSameReligion.get();
}
}
namespace GameCore::Player {
inline int Influence::GetPointsThreshold() const {
    return m_iPointsThreshold.get();
}
}
namespace GameCore::Player {
inline void Influence::ChangeDuplicateFirstTokens(int change) {
    SetDuplicateFirstTokens(GetDuplicateFirstTokens() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeDuplicateTokensWhenRivalGovernment(int change) {
    SetDuplicateTokensWhenRivalGovernment(GetDuplicateTokensWhenRivalGovernment() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeDuplicateTokensWhenTradeRouteTo(int change) {
    SetDuplicateTokensWhenTradeRouteTo(GetDuplicateTokensWhenTradeRouteTo() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeTokensOnFirstToMeet(int change) {
    SetTokensOnFirstToMeet(GetTokensOnFirstToMeet() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeTokensOnTradeRouteStarted(int change) {
    SetTokensOnTradeRouteStarted(GetTokensOnTradeRouteStarted() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeTokensToGive(int change) {
    SetTokensToGive(GetTokensToGive() + change);
}
}
namespace GameCore::Player {
inline void Influence::SetNotEarningPoints(bool bNewValue) {
    m_bNotEarningPoints = bNewValue;
}
}
namespace GameCore::Player {
inline void Influence::ChangeDuplicateTokensWhenSameReligion(int change) {
    SetDuplicateTokensWhenSameReligion(GetDuplicateTokensWhenSameReligion() + change);
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Influence::GetPointsEarned() const {
    return m_xPointsEarned.get();
}
}

inline int GameCore::Player::Influence::GetSuzerainChangedCount() const { return m_iSuzerainChangedCount.get(); }
namespace GameCore::Player {
inline bool Influence::HasLevyActive() const {
    return GetLevyTurnCounter() >= 0;
}
}
namespace GameCore::Player {
inline void Influence::ChangeYieldPerGivenToken(YieldTypes yield, FixedPoint change) {
    SetYieldPerGivenToken(yield, GetYieldPerGivenToken(yield) + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeYieldPerTributary(YieldTypes yield, FixedPoint change) {
    SetYieldPerTributary(yield, GetYieldPerTributary(yield) + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeYieldModifierPerTributary(YieldTypes yield, FixedPoint change) {
    SetYieldModifierPerTributary(yield, GetYieldModifierPerTributary(yield) + change);
}
}

namespace GameCore::Player {
inline int Influence::GetDuplicateFirstTokens() const {
    return m_iDuplicateFirstTokens.get();
}
}
namespace GameCore::Player {
inline int Influence::GetDuplicateTokensWhenRivalGovernment() const {
    return m_iDuplicateTokensWhenRivalGovernment.get();
}
}
namespace GameCore::Player {
inline int Influence::GetDuplicateTokensWhenTradeRouteTo() const {
    return m_iDuplicateTokensWhenTradeRouteTo.get();
}
}
namespace GameCore::Player {
inline int Influence::GetTokensOnFirstToMeet() const {
    return m_iTokensOnFirstToMeet.get();
}
}
namespace GameCore::Player {
inline int Influence::GetTokensOnTradeRouteStarted() const {
    return m_iTokensOnTradeRouteStarted.get();
}
}
namespace GameCore::Player {
inline void Influence::ChangePointsThreshold(int change) {
    SetPointsThreshold(GetPointsThreshold() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeTokensPerThreshold(int change) {
    SetTokensPerThreshold(GetTokensPerThreshold() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeBasePointsPerTurn(FixedPoint change) {
    SetBasePointsPerTurn(m_xBasePointsPerTurn.get() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangePointsEarned(FixedPoint change) {
    SetPointsEarned(GetPointsEarned() + change);
}
}
