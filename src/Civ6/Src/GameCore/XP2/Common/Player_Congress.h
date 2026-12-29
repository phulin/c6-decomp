#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player {

struct ResolutionEffectRefund {
    GameCore::ResolutionTypes eResolution;
    int iWhichEffect;
    int iRefundPercent;
    // XP2 declaration 0x2a67840
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;
class GameAttribute;
namespace GameCore::Player { class IInstance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Player_ComponentAccessor.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Player { class Congress; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Congress &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Congress &);
}

namespace GameCore::Player {

class Congress : public GameCore::Player::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Congress &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Congress &);
protected:
    static uint ms_uiComponentIndex;
private:
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
    FAutoArchiveClassContainer<GameCore::Player::Congress> m_syncArchive;
    FAutoVariable<int, GameCore::Player::Congress> m_iPlayerFavor;
    FAutoVariable<int, GameCore::Player::Congress> m_iLifetimeFavor;
    FAutoVariable<int, GameCore::Player::Congress> m_iPlayerFavorEnteringCongress;
    FAutoVariable<int, GameCore::Player::Congress> m_iExtraFavorPerTurn;
    FAutoVariable<int, GameCore::Player::Congress> m_iSuzerainFavorMultiplier;
    FAutoVariable<int, GameCore::Player::Congress> m_iAllianceFavorMultiplier;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Congress> m_aiSuzerainFavorByType;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Congress> m_aiInfluenceTokenFavorByType;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Congress> m_aiTradeRouteFavorByType;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Congress> m_iFavorFromGovernmentSlots;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Congress> m_aiTradeRouteByTypeModifier;
    FAutoVariable<int, GameCore::Player::Congress> m_iEmergencyTargetFavorModifier;
    FAutoVariable<int, GameCore::Player::Congress> m_iEmergencyMemberFavorModifier;
    FAutoVariable<int, GameCore::Player::Congress> m_iGreatPersonFavorModifier;
    FAutoVariable<int, GameCore::Player::Congress> m_iBidCostModifier;
    FAutoVariable<eastl::vector<GameCore::Player::ResolutionEffectRefund, eastl::allocator>, GameCore::Player::Congress> m_vResolutionEffectRefunds;
    FAutoVariable<bool, GameCore::Player::Congress> m_bWantsCongresstoMeet;
    FAutoVariable<int, GameCore::Player::Congress> m_iDiploVPLastTurn;
    int m_iLastTurnConsideredCongress;
    int m_iCongressStageCompleted;
public:
    // XP2 declaration 0x2a65990
    static const GameCore::Player::Congress & Get(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a659c0
    static const GameCore::Player::Congress & Get(const GameCore::Player::IInstance * pkPlayer);
    // XP2 declaration 0x2a659e0
    static const GameCore::Player::Congress & Get(const GameCore::Player::IInstance & kPlayer);
    // XP2 declaration 0x2a65a00
    static GameCore::Player::Congress & Edit(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a65a30
    static GameCore::Player::Congress & Edit(GameCore::Player::IInstance * pkPlayer);
    // XP2 declaration 0x2a65a50
    static GameCore::Player::Congress & Edit(GameCore::Player::IInstance & kPlayer);
    // XP2 declaration 0x2a65a70
    static void Register(const char * pszComponentID, GameCore::Player::CreateComponentFunc kFunc);
    // XP2 declaration 0x2a65ae0
    static GameCore::Player::Congress * Create();
    // XP2 declaration 0x2a65b50
    Congress();
    // XP2 declaration 0x2a66320
    // XP2 declaration 0x2a66430
    virtual ~Congress();
    // XP2 declaration 0x2a66450
    virtual void Initialize(GameCore::Player::IInstance * pPlayer);
    // XP2 declaration 0x2a664f0
    virtual void Uninitialize();
    // XP2 declaration 0x2a66500
    virtual void Reset();
    // XP2 declaration 0x2a66690
    void DoTurn();
    // XP2 declaration 0x2037a80
    int GetDiplomaticFavor() const;
    // XP2 declaration 0x2a667f0
    void ChangeDiplomaticFavor(int iChange, GameCore::FavorChangeReason eChangeReason);
    // XP2 declaration 0x2a668c0
    GameAttribute GetDiplomaticFavorPerTurn(bool includeSteps) const;
    int GetLifetimeDiplomaticFavor() const;
    // XP2 declaration 0x27e3610
    int GetDiplomaticFavorEnteringCongress() const;
    // XP2 declaration 0x2c4f0d0
    void StoreDiplomaticFavorEnteringCongress();
    // XP2 declaration 0x2a677a0
    int GetExtraFavorPerTurn() const;
    // XP2 declaration 0x242c340
    void ChangeExtraFavorPerTurn(int iChange);
    // XP2 declaration 0x2ab88b0
    int GetAllianceFavorMultiplier() const;
    // XP2 declaration 0x242c010
    void ChangeAllianceFavorMultiplier(int iChange);
    // XP2 declaration 0x2c4f010
    int GetSuzerainFavorMultiplier() const;
    // XP2 declaration 0x242c930
    void ChangeSuzerainFavorMultiplier(int iChange);
    // XP2 declaration 0x2c4f020
    int GetSuzerainFavorByBonusType(GameCore::MinorCivBonusTypes eType) const;
    // XP2 declaration 0x242c8f0
    void ChangeSuzerainFavorByBonusType(GameCore::MinorCivBonusTypes eType, int iChange);
    // XP2 declaration 0x2b25b30
    int GetSendInfluenceTokenFavorByBonusType(GameCore::MinorCivBonusTypes eType) const;
    // XP2 declaration 0x242c830
    void ChangeSendInfluenceTokenFavorByBonusType(GameCore::MinorCivBonusTypes eType, int iChange);
    // XP2 declaration 0x2dc6c90
    int GetSendTradeRouteFavorByBonusType(GameCore::MinorCivBonusTypes eType) const;
    // XP2 declaration 0x242c870
    void ChangeSendTradeRouteFavorByBonusType(GameCore::MinorCivBonusTypes eType, int iChange);
    // XP2 declaration 0x2c0d770
    int GetSendTradeRouteByBonusTypeModifier(GameCore::MinorCivBonusTypes eType) const;
    // XP2 declaration 0x242c9b0
    void ChangeSendTradeRouteByBonusTypeModifier(GameCore::MinorCivBonusTypes eType, int iChange);
    // XP2 declaration 0x242ad30
    int GetEmergencyMemberFavorModifier() const;
    // XP2 declaration 0x242c2e0
    void ChangeEmergencyMemberFavorModifier(int iChange);
    // XP2 declaration 0x2be5c60
    int GetEmergencyTargetFavorModifier() const;
    // XP2 declaration 0x242c300
    void ChangeEmergencyTargetFavorModifier(int iChange);
    // XP2 declaration 0x2b352b0
    int GetGreatPersonFavorModifier() const;
    // XP2 declaration 0x242c4c0
    void ChangGreatPersonFavorModifier(int iChange);
    int GetBidCostModifier() const;
    // XP2 declaration 0x242c1b0
    void ChangeBidCostModifier(int iChange);
    // XP2 declaration 0x2a66e60
    int GetResolutionEffectRefundPercent(GameCore::ResolutionTypes eResolution, int iWhichEffect) const;
    // XP2 declaration 0x2a66ed0
    void ChangeResolutionEffectRefundPercent(GameCore::ResolutionTypes eResolution, int iWhichEffect, int iChange);
    bool GetWantsCongressToMeet() const;
    // XP2 declaration 0x2a67120
    void ChangeWantsCongressToMeet(bool ab);
    // XP2 declaration 0x2a677b0
    int GetFavorFromGovernmentSlots(GameCore::GovernmentSlotTypes eSlot) const;
    // XP2 declaration 0x242b8a0
    void ChangeFavorFromGovernmentSlots(int iChange, GameCore::GovernmentSlotTypes eSlot);
    // XP2 declaration 0x2d2b2d0
    int GetLastTurnConsideredCongress() const;
    // XP2 declaration 0x2b59780
    void SetLastTurnConsideredCongress(int newTurn);
    // XP2 declaration 0x2d2af20
    int GetCongressCompletedTurn() const;
    // XP2 declaration 0x2b59790
    void SetCongressCompletedTurn(int congressCompleted);
    // XP2 declaration 0x2a66f70
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
