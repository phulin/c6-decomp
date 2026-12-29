#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Game {

struct GrievanceLogItem {
    GameCore::PlayerTypes m_eTarget;
    GameCore::PlayerTypes m_eInitiator;
    int m_iGameTurn;
    int m_iAmount;
    ::String::Basic m_szDescriptionKey;
    ::String::Basic m_szDescArgKey;
    // XP2 declaration 0x2988a30
    AutoVariableString toString() const;
};

template<class T>
struct DiplomaticRelationship {
    T Value;
    int GameTurn;
    // XP2 declaration 0x29874b0
    // XP2 declaration 0x2987c40
    // XP2 declaration 0x2987cb0
    // XP2 declaration 0x2987d60
    // XP2 declaration 0x2987dd0
    // XP2 declaration 0x2987e80
    DiplomaticRelationship();
};

} // namespace GameCore::Game

namespace GameCore::City { class Instance; }
namespace GameCore::Diplomacy::Deal { class Instance; }
namespace GameCore::Game { struct GrievanceLogItem; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game { class DiplomaticRelations; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::DiplomaticRelations &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::DiplomaticRelations &);
}

namespace GameCore::Game {

class DiplomaticRelations : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::DiplomaticRelations &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::DiplomaticRelations &);
    using HasMetRelationshipArray = ::Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, ::Types::LinearAlloc::Default<1, 0> >;
    using DeclaredFriendshipRelationshipArray = ::Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, ::Types::LinearAlloc::Default<1, 0> >;
    using IsAlliedRelationshipArray = ::Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, ::Types::LinearAlloc::Default<1, 0> >;
    using AtWarRelationshipArray = ::Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, ::Types::LinearAlloc::Default<1, 0> >;
    using WarInitiatorRelationshipArray = ::Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, ::Types::LinearAlloc::Default<1, 0> >;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    static const uint DIPLOMATIC_SUMMARY = 3120315950;
    FAutoArchiveClassContainer<GameCore::Game::DiplomaticRelations> m_syncArchive;
    FAutoVariable<int, GameCore::Game::DiplomaticRelations> m_maxNumPlayers;
    FAutoVariable<::Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations> m_hasMet;
    FAutoVariable<::Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations> m_hasDeclaredFriendship;
    FAutoVariable<::Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations> m_isPermanentlyAllied;
    FAutoVariable<::Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations> m_isInDefensivePact;
    FAutoVariable<::Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations> m_researchAgreementTech;
    FAutoVariable<::Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations> m_atWar;
    FAutoVariable<::Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations> m_warInitiator;
    FAutoVariable<::Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations> m_jointWarTarget;
    FAutoVariable<::Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations> m_TypeofAlliance;
    FAutoVariable<::Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations> m_SharesSuzerain;
    FAutoVariable<::Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations> m_AmountOfAlliance;
    FAutoVariable<::Types::Vector<GameCore::Game::DiplomaticRelationship<int>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations> m_numGrievances;
    FAutoVariable<::Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations> m_grievanceHolder;
    FAutoVariable<::Types::Vector<GameCore::Game::DiplomaticRelationship<int>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations> m_TensionScore;
    FAutoVariable<::Types::Vector<GameCore::Game::GrievanceLogItem, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations> m_GrievanceLog;
    FAutoVariable<bool, GameCore::Game::DiplomaticRelations> m_alliesShareVis;
    GameCore::Message::Handle m_allianceStartsHandle;
    GameCore::Message::Handle m_allianceEndsHandle;
    GameCore::Message::Handle m_gaveInfluenceHandle;
    GameCore::Message::Handle m_dealOfferedHandle;
    GameCore::Message::Handle m_denouncedHandle;
    GameCore::Message::Handle m_cityConqueredHandle;
    GameCore::Message::Handle m_delegationHandle;
    GameCore::Message::Handle m_embassyHandle;
public:
    // XP2 declaration 0x2980f10
    static const GameCore::Game::DiplomaticRelations & Get();
    // XP2 declaration 0x2980f30
    static GameCore::Game::DiplomaticRelations & Edit();
    // XP2 declaration 0x2980f50
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2980fd0
    static GameCore::Game::DiplomaticRelations * CreateComponent();
    // XP2 declaration 0x2981040
    DiplomaticRelations();
    // XP2 declaration 0x2981860
    // XP2 declaration 0x29819b0
    virtual ~DiplomaticRelations();
    // XP2 declaration 0x29819d0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2982610
    virtual void Uninitialize();
    // XP2 declaration 0x2982690
    virtual void Reset();
    // XP2 declaration 0x29826a0
    virtual void DoTurn();
    // XP2 declaration 0x2983c70
    void SetHasMet(GameCore::PlayerTypes a, GameCore::PlayerTypes b);
    // XP2 declaration 0x2983bc0
    bool HasMet(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x2983e70
    int GetMetTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x29838e0
    void SetHasDeclaredFriendship(GameCore::PlayerTypes a, GameCore::PlayerTypes b, bool friendship);
    // XP2 declaration 0x29838a0
    bool HasDeclaredFriendship(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x29838c0
    int GetDeclaredFriendshipTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x2983e90
    void SetIsAllied(GameCore::PlayerTypes a, GameCore::PlayerTypes b, GameCore::AllianceTypes allied);
    // XP2 declaration 0x2984420
    void ResetAllianceDuration(GameCore::PlayerTypes a, GameCore::PlayerTypes b);
    // XP2 declaration 0x2984470
    void SetPermanentAlliance(GameCore::PlayerTypes a, GameCore::PlayerTypes b);
    // XP2 declaration 0x2983170
    bool IsAllied(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x2983880
    bool IsPermanentlyAllied(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x2983b60
    int GetDeclaredAllianceTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x2983b80
    GameCore::AllianceTypes GetAllianceType(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x2983190
    int GetAlliancePointsPerTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b, ::String::Basic * TooltipString) const;
    // XP2 declaration 0x2985050
    void SetAllianceModifierAmount(GameCore::PlayerTypes a, GameCore::PlayerTypes b, GameCore::AllianceTypes eAlliance, int Amount);
    // XP2 declaration 0x29850a0
    int GetAllianceModifierAmount(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x29850c0
    GameCore::AllianceTypes GetAllianceModifierType(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x2984270
    void SetIsInDefensivePact(GameCore::PlayerTypes a, GameCore::PlayerTypes b, bool pact);
    // XP2 declaration 0x2984670
    bool IsInDefensivePact(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x2984690
    void SetResearchAgreementTech(GameCore::PlayerTypes a, GameCore::PlayerTypes b, GameCore::TechTypes eTech);
    // XP2 declaration 0x2984840
    GameCore::TechTypes GetResearchAgreementTech(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x2984860
    void SetAtWar(GameCore::PlayerTypes a, GameCore::PlayerTypes b, GameCore::WarTypes war);
    // XP2 declaration 0x2983ba0
    bool IsAtWar(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x2984e60
    bool StartedWarWith(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x2980ea0
    GameCore::WarTypes GetWarType(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x2984e80
    int GetWarChangedTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x2984ea0
    int & EditWarChangedTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b);
    // XP2 declaration 0x2980ec0
    void SetJointWarTarget(GameCore::PlayerTypes initiator, GameCore::PlayerTypes partner, GameCore::PlayerTypes target);
    // XP2 declaration 0x2984ed0
    GameCore::PlayerTypes GetJointWarTarget(GameCore::PlayerTypes initiator, GameCore::PlayerTypes partner) const;
    // XP2 declaration 0x24290f0
    bool GetAlliesShareVisFlag() const;
    // XP2 declaration 0x2cb7a20
    void SetAlliesShareVisFlag(bool bFlag);
    // XP2 declaration 0x2984ee0
    void SetSharesSuzerain(GameCore::PlayerTypes a, GameCore::PlayerTypes b, bool c);
    // XP2 declaration 0x2985010
    bool SharesSuzerain(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x2985030
    int GetSharesSuzerainTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x29820f0
    void LogAllianceMade(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, uint alliance);
    // XP2 declaration 0x2982190
    void LogAllianceEnded(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, uint alliance);
    // XP2 declaration 0x2985c70
    void LogGaveInfluence(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2, int iNumTokens);
    // XP2 declaration 0x2982250
    void LogDeal(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::Diplomacy::Deal::ProposalAction status, const GameCore::Diplomacy::Deal::Instance & deal);
    // XP2 declaration 0x2985d10
    void LogDenouncement(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2);
    // XP2 declaration 0x2985db0
    void LogCityConquered(GameCore::PlayerTypes ePrevOwner, const GameCore::City::Instance * pkNewCity);
    // XP2 declaration 0x2985e40
    void LogDelegation(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2);
    // XP2 declaration 0x2985ee0
    void LogEmbassy(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2);
    // XP2 declaration 0x2985f80
    void LogPromiseMade(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise);
    // XP2 declaration 0x2986070
    void LogPromiseRefused(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise);
    // XP2 declaration 0x2986160
    void LogPromiseKept(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise);
    // XP2 declaration 0x2986250
    void LogPromiseBroken(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise, bool bPromiseMade);
    // XP2 declaration 0x29863a0
    void LogTeamWarDeclaration(const GameCore::Player::Instance * initiator, GameCore::TeamTypes eTargetTeam, GameCore::WarTypes warType, bool start) const;
    // XP2 declaration 0x29850e0
    void ChangeGrievanceAndTension(GameCore::PlayerTypes a, GameCore::PlayerTypes b, int iNumGrievances);
    // XP2 declaration 0x2985120
    void ChangeGrievanceScore(GameCore::PlayerTypes a, GameCore::PlayerTypes b, int iNumGrievances);
    // XP2 declaration 0x2983be0
    void DecayGrievanceScore(GameCore::PlayerTypes a, GameCore::PlayerTypes b);
    // XP2 declaration 0x2985b00
    int GetGrievanceScore(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x29851e0
    void ChangeTensionScore(GameCore::PlayerTypes a, GameCore::PlayerTypes b, int iChangeinTension);
    // XP2 declaration 0x2985b70
    int GetTensionScore(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x2985b90
    int GetLastTensionIncreaseTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const;
    // XP2 declaration 0x2986760
    int GetLastTurnPlayerWasOfferedDeal(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2985bb0
    void AddGrievanceLogEntry(GameCore::Game::GrievanceLogItem & kItem, bool bAppend);
    // XP2 declaration 0x2985bd0
    const GameCore::Game::GrievanceLogItem * GetGrievanceLogEntryByIndex(int iIndex) const;
    // XP2 declaration 0x2985c00
    int GetNumGrievanceLogEntries() const;
    // XP2 declaration 0x2985c10
    int GetGrievanceChangePerTurn(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eInitiator);
    // XP2 declaration 0x2985c20
    ::String::Basic GetGrievanceChangeTooltip(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eInitiator);
    // XP2 declaration 0x2986500
    void GetAllianceTypeLevelEffectText(::String::Basic & sText, GameCore::AllianceTypes eAllianceType, int iAllianceLevel, bool bIncludePrevious) const;
private:
    // XP2 declaration 0x2985240
    int ComputeGrievanceChangePerTurn(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eInitiator, ::String::Basic * szString);
    // XP2 declaration 0x2983d30
    void LogDiplomaticEvent(GameCore::PlayerTypes eInitiator, GameCore::PlayerTypes eRecipient, ::String::Basic szEvent, ::String::Basic szDetails);
    // XP2 declaration 0x2984c20
    ::String::Basic GetWarTypeString(GameCore::WarTypes war) const;
    // XP2 declaration 0x2988140
    // XP2 declaration 0x2988430
    // XP2 declaration 0x2988530
    // XP2 declaration 0x29885d0
    // XP2 declaration 0x2988610
    // XP2 declaration 0x2988810
    template<class MethodT0>
    const MethodT0 GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const ::Types::Vector<GameCore::Game::DiplomaticRelationship<MethodT0>, ::Types::LinearAlloc::Default<1, 0> > & vector) const;
    // XP2 declaration 0x2988180
    // XP2 declaration 0x2988470
    // XP2 declaration 0x2988650
    // XP2 declaration 0x2988850
    template<class MethodT0>
    int GetSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const ::Types::Vector<GameCore::Game::DiplomaticRelationship<MethodT0>, ::Types::LinearAlloc::Default<1, 0> > & vector) const;
    // XP2 declaration 0x29886e0
    template<class MethodT0>
    int & EditSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, ::Types::Vector<GameCore::Game::DiplomaticRelationship<MethodT0>, ::Types::LinearAlloc::Default<1, 0> > & vector);
    // XP2 declaration 0x2988110
    // XP2 declaration 0x2988350
    // XP2 declaration 0x2988500
    // XP2 declaration 0x2988570
    // XP2 declaration 0x29885a0
    // XP2 declaration 0x29887e0
    template<class MethodT0>
    GameCore::Game::DiplomaticRelationship<MethodT0> & GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, ::Types::Vector<GameCore::Game::DiplomaticRelationship<MethodT0>, ::Types::LinearAlloc::Default<1, 0> > & vector);
};

} // namespace GameCore::Game

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Game {
inline AutoVariableString GrievanceLogItem::toString() const {
    AutoVariableString text;
    text.sprintf("m_eTarget=%i, m_eInitiator=%i, m_iGameTurn=%i, m_iAmount=%i, m_szDescriptionKey=%s, m_szDescArgKey=%s",
        m_eTarget, m_eInitiator, m_iGameTurn, m_iAmount, m_szDescriptionKey.c_str(),
        m_szDescArgKey.c_str());
    return text;
}
}

namespace GameCore::Game {

// Linux XP2 template DiplomaticRelationship.DiplomaticRelationship
template<class T>
DiplomaticRelationship<T>::DiplomaticRelationship() : GameTurn(-1) {}

inline void DiplomaticRelations::SetAlliesShareVisFlag(bool flag) {
    m_alliesShareVis = flag;
}
}
namespace GameCore::Game {
inline bool DiplomaticRelations::GetAlliesShareVisFlag() const {
    return m_alliesShareVis.get();
}
}
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x2988140
// Linux XP2 RVA 0x2988430
// Linux XP2 RVA 0x2988530
// Linux XP2 RVA 0x29885d0
// Linux XP2 RVA 0x2988610
// Linux XP2 RVA 0x2988810
template<class T>
const T DiplomaticRelations::GetSymmetricDealValue(
    PlayerTypes playerA, PlayerTypes playerB,
    const ::Types::Vector<DiplomaticRelationship<T>, ::Types::LinearAlloc::Default<1, 0> > & vector) const {
    const int count = m_maxNumPlayers.get();
    const int symmetricDealCount = (count * (count - 1)) >> 1;
    const int a = int(playerA);
    const int b = int(playerB);
    if (a < b)
        return vector[symmetricDealCount - ((b * (b + 1)) >> 1) + a].Value;
    return vector[symmetricDealCount - ((a * (a + 1)) >> 1) + b].Value;
}

// Linux XP2 RVA 0x2988180
// Linux XP2 RVA 0x2988470
// Linux XP2 RVA 0x2988650
// Linux XP2 RVA 0x2988850
template<class T>
int DiplomaticRelations::GetSymmetricDealGameTurn(
    PlayerTypes playerA, PlayerTypes playerB,
    const ::Types::Vector<DiplomaticRelationship<T>, ::Types::LinearAlloc::Default<1, 0> > & vector) const {
    const int count = m_maxNumPlayers.get();
    const int symmetricDealCount = (count * (count - 1)) >> 1;
    const int a = int(playerA);
    const int b = int(playerB);
    if (!Player::Manager::GetInstance().IsValid(playerA) ||
        !Player::Manager::GetInstance().IsValid(playerB)) return -1;
    if (a < b)
        return vector[symmetricDealCount - ((b * (b + 1)) >> 1) + a].GameTurn;
    return vector[symmetricDealCount - ((a * (a + 1)) >> 1) + b].GameTurn;
}

// Linux XP2 RVA 0x29886e0
template<class T>
int & DiplomaticRelations::EditSymmetricDealGameTurn(
    PlayerTypes playerA, PlayerTypes playerB,
    ::Types::Vector<DiplomaticRelationship<T>, ::Types::LinearAlloc::Default<1, 0> > & vector) {
    const int count = m_maxNumPlayers.get();
    const int symmetricDealCount = (count * (count - 1)) >> 1;
    if (!Player::Manager::GetInstance().IsValid(playerA) ||
        !Player::Manager::GetInstance().IsValid(playerB)) return vector[0].GameTurn;
    const int a = int(playerA);
    const int b = int(playerB);
    if (a < b)
        return vector[symmetricDealCount - ((b * (b + 1)) >> 1) + a].GameTurn;
    return vector[symmetricDealCount - ((a * (a + 1)) >> 1) + b].GameTurn;
}

// Linux XP2 RVA 0x2988110
// Linux XP2 RVA 0x2988350
// Linux XP2 RVA 0x2988500
// Linux XP2 RVA 0x2988570
// Linux XP2 RVA 0x29885a0
// Linux XP2 RVA 0x29887e0
template<class T>
DiplomaticRelationship<T> & DiplomaticRelations::GetSymmetricDeal(
    PlayerTypes playerA, PlayerTypes playerB,
    ::Types::Vector<DiplomaticRelationship<T>, ::Types::LinearAlloc::Default<1, 0> > & vector) {
    const int count = m_maxNumPlayers.get();
    const int symmetricDealCount = (count * (count - 1)) >> 1;
    const int a = int(playerA);
    const int b = int(playerB);
    if (a < b)
        return vector[symmetricDealCount - ((b * (b + 1)) >> 1) + a];
    return vector[symmetricDealCount - ((a * (a + 1)) >> 1) + b];
}

} // namespace GameCore::Game

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

// Linux XP2 RVA 0x298bff0
// Linux XP2 RVA 0x298d070
template<class T>
AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::Game::DiplomaticRelationship<T>& readFrom) {
    String::Basic text;
    text.Format("%d:%d", readFrom.Value, readFrom.GameTurn);
    saveTo.append(text.c_str());
    return saveTo;
}

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

namespace Serialization {

// Linux XP2 RVA 0x2988c70
template<class T>
IStream& operator>>(IStream& stream, GameCore::Game::DiplomaticRelationship<T>& value) {
    stream >> value.Value;
    stream >> value.GameTurn;
    return stream;
}

// Linux XP2 RVA 0x298beb0
template<class T>
OStream& operator<<(OStream& stream, const GameCore::Game::DiplomaticRelationship<T>& value) {
    stream << value.Value;
    stream << value.GameTurn;
    return stream;
}

} // namespace Serialization
