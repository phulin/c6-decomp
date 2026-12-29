#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Congress {

enum class CongressPolicyTypes : int { NO_POLICYTYPE = -1, RESOLUTION = 0, DISCUSSION = 1, INTERVENTION = 2, };

} // namespace GameCore::Congress

namespace GameCore::Congress { class Manager; }
namespace GameCore::Interfaces { class ILogFile1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Array.h"

namespace GameCore::Congress {

class Policy {
    friend class Manager;
protected:
    int iActivatedTurn;
    int eTargetItem;
    ::Types::StaticArray<int, 64> iPlayerVotes;
    int ePassed;
public:
    // XP2 declaration 0x2c4e2a0
    Policy();
    // XP2 declaration 0x2038df0
    int GetTarget() const;
    // XP2 declaration 0x280cf20
    int GetPlayerVotes(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c4e310
    virtual bool HasPlayerInteractedWith(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c4e360
    virtual bool IsNew() const;
    virtual void LogVotes(GameCore::Interfaces::ILogFile1 *, GameCore::PlayerTypes, int) = 0;
    virtual void LogOptionsChosen(GameCore::Interfaces::ILogFile1 *, GameCore::PlayerTypes, int, int) = 0;
protected:
    // XP2 declaration 0x2c4e380
    virtual bool SetPlayerVotes(GameCore::PlayerTypes voter, int newVotes);
    // XP2 declaration 0x2c4fee0
    virtual GameCore::Congress::CongressPolicyTypes GetPolicyType() const;
    // XP2 declaration 0x2c4fef0
    virtual bool IsVotingAllowed() const;
};

} // namespace GameCore::Congress

namespace GameCore::Congress { class Manager; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Congress { class Discussion; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Congress::Discussion &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Congress::Discussion &);
}

namespace GameCore::Congress {

class Discussion : public GameCore::Congress::Policy {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Congress::Discussion &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Congress::Discussion &);
    friend class Manager;
    GameCore::PlayerTypes eProposingPlayer;
    ::Types::Vector<GameCore::DiscussionTypes, ::Types::LinearAlloc::Default<1, 0> > vPossibleDiscussions;
    GameCore::DiscussionTypes eDiscussionPoint;
public:
    // XP2 declaration 0x2c4e3c0
    Discussion();
    // XP2 declaration 0x2c4e410
    Discussion(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eProposer);
    // XP2 declaration 0x280cec0
    GameCore::PlayerTypes GetRequestingPlayer() const;
    // XP2 declaration 0x2038dc0
    GameCore::DiscussionTypes GetDiscussionType() const;
    // XP2 declaration 0x2c4e480
    bool IsDiscussionAvailable(GameCore::DiscussionTypes eDiscussionPoint) const;
    ::Types::Vector<GameCore::DiscussionTypes, ::Types::LinearAlloc::Default<1, 0> > GetAvailableActions() const;
    // XP2 declaration 0x2c4e4d0
    virtual void LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes);
    // XP2 declaration 0x2c4fec0
    virtual void LogOptionsChosen(GameCore::Interfaces::ILogFile1 *, GameCore::PlayerTypes, int, int);
private:
    // XP2 declaration 0x2c4fed0
    virtual GameCore::Congress::CongressPolicyTypes GetPolicyType() const;
    // XP2 declaration 0x2c4e570
    virtual bool IsVotingAllowed() const;
};

} // namespace GameCore::Congress

namespace GameCore::Congress { class Discussion; }
namespace GameCore::Congress { class Policy; }
namespace GameCore::Definition { class Resolution; }
namespace GameCore::Emergency { class Instance; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetResolutionDefinitions.hpp"

#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Congress { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Congress::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Congress::Manager &);
}

namespace GameCore::Congress {

class Manager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Congress::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Congress::Manager &);
    using ResolutionVector = ::Types::Vector<GameCore::ResolutionTypes, ::Types::LinearAlloc::Default<1, 0> >;
    using DiscussionVector = ::Types::Vector<const GameCore::Congress::Discussion *, ::Types::LinearAlloc::Default<1, 0> >;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
public:
    static const uint GAME_WORLD_CONGRESS_LOGGING = 2876651106;
private:
    FAutoArchiveClassContainer<GameCore::Congress::Manager> m_syncArchive;
    FAutoVariable<int, GameCore::Congress::Manager> m_iAccumulateStartVotes;
    FAutoVariable<int, GameCore::Congress::Manager> m_iLastNormalSession;
    FAutoVariable<int, GameCore::Congress::Manager> m_iLastSpecialSession;
    FAutoVariable<int, GameCore::Congress::Manager> m_iEstablishedTurns;
    FAutoVariable<::Types::Vector<GameCore::Congress::Resolution, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Congress::Manager> m_Resolutions;
    FAutoVariable<::Types::Vector<GameCore::Congress::Resolution, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Congress::Manager> m_ResolutionsForInjection;
    FAutoVariable<::Types::Vector<GameCore::Congress::Discussion, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Congress::Manager> m_Discussions;
    FAutoVariable<GameCore::IndexList<GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void>, GameCore::Congress::Manager> m_LastResolutionsOfTypes;
    GameCore::Message::Handle m_OnPlayerTurnStart;
    GameCore::Message::Handle m_OnNewPhaseStarted;
    GameCore::Message::Handle m_OnPhaseEnded;
public:
    // XP2 declaration 0x2c49cc0
    static const GameCore::Congress::Manager & Get();
    // XP2 declaration 0x2c49ce0
    static GameCore::Congress::Manager & Edit();
    // XP2 declaration 0x2c49d00
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2c49d80
    static GameCore::Congress::Manager * CreateComponent();
    // XP2 declaration 0x2c49df0
    Manager();
    // XP2 declaration 0x2c4a260
    // XP2 declaration 0x2c4a310
    virtual ~Manager();
    // XP2 declaration 0x2c4a330
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2c4a590
    virtual void Uninitialize();
    // XP2 declaration 0x2c4a5c0
    virtual void Reset();
    // XP2 declaration 0x2c4a600
    virtual void DoTurn();
    // XP2 declaration 0x2c4d370
    bool GetResolutionsToDecideOn(GameCore::Congress::Manager::ResolutionVector & outputVec, GameCore::PlayerTypes choosingPlayer) const;
    // XP2 declaration 0x2c4d420
    bool GetResolutionsToVoteOn(GameCore::Congress::Manager::ResolutionVector & outputVec, GameCore::PlayerTypes choosingPlayer) const;
    // XP2 declaration 0x2c4d4c0
    bool GetActiveResolutions(GameCore::Congress::Manager::ResolutionVector & outputVec) const;
    // XP2 declaration 0x2c4d010
    bool SubmitResolutionVotes(GameCore::PlayerTypes votingPlayer, GameCore::ResolutionTypes votedOption, int numVotes);
    // XP2 declaration 0x2c4d1b0
    bool SubmitVotes(GameCore::PlayerTypes votingPlayer, const GameCore::Congress::Policy & rvotedOption, int numVotes);
    // XP2 declaration 0x2c4b1c0
    bool GetDiscussionsToDecideOn(::Types::Vector<GameCore::DiscussionTypes, ::Types::LinearAlloc::Default<1, 0> > & outputVec, ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> > & targetsVec, ::Types::Vector<GameCore::ProposalRestrictionReasons, ::Types::LinearAlloc::Default<1, 0> > & alreadySuggested, GameCore::PlayerTypes choosingPlayer) const;
    // XP2 declaration 0x2c4db40
    bool CanCallSpecialSession() const;
    // XP2 declaration 0x2c4da20
    bool SubmitDiscussionDecision(GameCore::PlayerTypes eSubmitted, GameCore::PlayerTypes eTarget, GameCore::DiscussionTypes chosenType);
    // XP2 declaration 0x2c4dc20
    bool GetDiscussionsToVoteOn(GameCore::Congress::Manager::DiscussionVector & outputVec, ::Types::Vector<GameCore::VotingRestrictionReasons, ::Types::LinearAlloc::Default<1, 0> > & eVotingRestrictions, GameCore::PlayerTypes choosingPlayer) const;
    // XP2 declaration 0x2c4dec0
    bool GetActiveDiscussions(GameCore::Congress::Manager::DiscussionVector & outputVec) const;
    // XP2 declaration 0x2c4dbc0
    const GameCore::Congress::Discussion * FindDiscussion(GameCore::PlayerTypes sendingPlayer, GameCore::PlayerTypes receiver) const;
    // XP2 declaration 0x2c4df90
    const GameCore::Congress::Resolution * FindResolution(GameCore::ResolutionTypes eRes) const;
    // XP2 declaration 0x2c4e260
    const GameCore::Congress::Resolution * FindOldResolution(GameCore::ResolutionTypes eRes) const;
    // XP2 declaration 0x2c4e000
    const char * GetResolutionTypeString(GameCore::ResolutionTypes chosenResolution) const;
    // XP2 declaration 0x2c4a900
    const bool GetWorldCongressHasDiscussions() const;
    // XP2 declaration 0x2c4e060
    int GetTurnsUntilNextNormalSession() const;
    // XP2 declaration 0x280cf60
    const int GetLastCongressTurn() const;
    const int GetTurnsSinceEstablished() const;
    // XP2 declaration 0x280d0c0
    const int GetLastSpecialCongressTurn() const;
    // XP2 declaration 0x2c4e0e0
    void GetItemsFromLastSession(GameCore::Congress::Manager::DiscussionVector & outputDiscussions, GameCore::Congress::Manager::ResolutionVector & outputResolutions) const;
    // XP2 declaration 0x2c4a980
    int CalculateSuzerainFavor(GameCore::PlayerTypes eMajorCivID) const;
    // XP2 declaration 0x2c4aa80
    int CalculateGrievancesFavor(GameCore::PlayerTypes eMajorCivID) const;
    // XP2 declaration 0x2c4ab50
    int CalculateCO2Favor(GameCore::PlayerTypes eMajorCivID) const;
    // XP2 declaration 0x2c4abd0
    int CalculateOriginalCapitalFavor(GameCore::PlayerTypes eMajorCivID) const;
    // XP2 declaration 0x2c4ad00
    void StoreFavorEnteringCongress();
    // XP2 declaration 0x2c4e240
    const bool IsInSession() const;
    // XP2 declaration 0x2c4a5f0
    const GameCore::Game::Instance * GetParent() const;
    // XP2 declaration 0x2c4a520
    GameCore::Game::Instance * EditParent();
private:
    // XP2 declaration 0x2c4d2f0
    GameCore::Congress::Policy * EditPolicy(const GameCore::Congress::Policy & PolicyToEdit);
    // XP2 declaration 0x2c4a830
    void AwardFavor();
    // XP2 declaration 0x2c4c480
    void FindResolutionOptions();
    // XP2 declaration 0x2c4d6e0
    void FindDiscussionOptions(GameCore::PlayerTypes sendingPlayer, GameCore::PlayerTypes targetPlayer, ::Types::Vector<GameCore::DiscussionTypes, ::Types::LinearAlloc::Default<1, 0> > & outputDiscussions) const;
    // XP2 declaration 0x2c4d880
    void FilterDiscussionOptions();
    // XP2 declaration 0x2c4c2c0
    void FindDiscussionInjections();
    // XP2 declaration 0x2c4b400
    const GameCore::Emergency::Instance * DiscussionToEmergency(const GameCore::DiscussionTypes eDiscussion, GameCore::PlayerTypes receivingPlayer) const;
    // XP2 declaration 0x2c4c250
    const GameCore::Emergency::Instance * DiscussionToEmergency(const GameCore::Congress::Discussion & inputDiscussion) const;
    // XP2 declaration 0x2c4ccc0
    GameCore::Emergency::Instance * EditDiscussionToEmergency(const GameCore::Congress::Discussion & inputDiscussion) const;
    // XP2 declaration 0x2c4cbd0
    void GetDiscussionsToApplyThisTurn(::Types::Vector<GameCore::Congress::Discussion *, ::Types::LinearAlloc::Default<1, 0> > & outputDiscussions);
    // XP2 declaration 0x2c4c9b0
    void RefundVotes(GameCore::Congress::Resolution & resolution);
    // XP2 declaration 0x2c4cf40
    void RefundVotes(GameCore::Congress::Discussion & pPolicy);
    // XP2 declaration 0x2c4c750
    void ApplyResolution(GameCore::Congress::Resolution & resolution);
    // XP2 declaration 0x2c4cd30
    void ApplyDiscussion(GameCore::Congress::Discussion & pPolicy);
    // XP2 declaration 0x2c4ad50
    void RemoveEffects();
    // XP2 declaration 0x2c4adb0
    void OnPlayerTurnStarted(GameCore::PlayerTypes pP);
    // XP2 declaration 0x2c4b460
    void OnNewPhaseStarted(int iPreviousPhase);
    // XP2 declaration 0x2c4c4d0
    void OnPhaseEnded();
public:
    // XP2 declaration 0x204b880
    // XP2 declaration 0x204bf20
    // XP2 declaration 0x204c4b0
    // XP2 declaration 0x204c760
    // XP2 declaration 0x204cd20
    // XP2 declaration 0x204d2e0
    // XP2 declaration 0x204d870
    // XP2 declaration 0x204ddc0
    // XP2 declaration 0x204e070
    // XP2 declaration 0x204e630
    // XP2 declaration 0x204ebf0
    // XP2 declaration 0x204f1b0
    // XP2 declaration 0x204f770
    // XP2 declaration 0x204fe50
    // XP2 declaration 0x2050310
    // XP2 declaration 0x20508d0
    // XP2 declaration 0x2c4d580
    template<class MethodT0>
    void GetPossibleResolutionTargets(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, ::Types::Vector<MethodT0, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x204b950
    // XP2 declaration 0x204bff0
    // XP2 declaration 0x204c580
    // XP2 declaration 0x204c830
    // XP2 declaration 0x204cdf0
    // XP2 declaration 0x204d3b0
    // XP2 declaration 0x204d940
    // XP2 declaration 0x204de90
    // XP2 declaration 0x204e140
    // XP2 declaration 0x204e700
    // XP2 declaration 0x204ecc0
    // XP2 declaration 0x204f280
    // XP2 declaration 0x204f840
    // XP2 declaration 0x204fef0
    // XP2 declaration 0x20503e0
    // XP2 declaration 0x20509a0
    template<class MethodT0>
    bool SubmitResolutionDecision(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, const MethodT0 & targetChosen, int optionChosen);
    // XP2 declaration 0x2038f50
    // XP2 declaration 0x20390c0
    // XP2 declaration 0x2039230
    // XP2 declaration 0x20393a0
    // XP2 declaration 0x2039510
    // XP2 declaration 0x2039670
    // XP2 declaration 0x20397e0
    // XP2 declaration 0x2039950
    // XP2 declaration 0x2039ac0
    // XP2 declaration 0x2039c30
    // XP2 declaration 0x2039da0
    // XP2 declaration 0x2039f10
    // XP2 declaration 0x203a080
    // XP2 declaration 0x203a1f0
    // XP2 declaration 0x203a360
    // XP2 declaration 0x2050a90
    template<class MethodT0>
    bool SubmitResolutionDecisionFromUi(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, const MethodT0 & targetChosen, int optionChosen);
    // XP2 declaration 0x2c4d630
    template<class MethodT0>
    void GetPossibleResolutionTargetsForUI(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, ::Types::Vector<MethodT0, ::Types::LinearAlloc::Default<1, 0> > & output) const;
};

} // namespace GameCore::Congress

// Linux XP2 RVA 0x2038df0
inline int GameCore::Congress::Policy::GetTarget() const { return eTargetItem; }

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
namespace GameCore::Congress {
inline Policy::Policy() : iActivatedTurn(-1), eTargetItem(-1), ePassed(-1) {
    (void)Player::Manager::GetInstance();
    if (Player::Manager::HasInstance())
        std::fill(iPlayerVotes.begin(), iPlayerVotes.end(), 0);
}
}
namespace GameCore::Congress {
inline int Policy::GetPlayerVotes(PlayerTypes player) const {
    const int index = static_cast<int>(player);
    if (index < 0 || index >= static_cast<int>(iPlayerVotes.size())) return 0;
    return iPlayerVotes[index];
}
}
namespace GameCore::Congress {
inline CongressPolicyTypes Policy::GetPolicyType() const { return CongressPolicyTypes::NO_POLICYTYPE; }
}

namespace GameCore::Congress {

// Linux XP2 RVA 0x280cec0
inline GameCore::PlayerTypes Discussion::GetRequestingPlayer() const { return eProposingPlayer; }

// Linux XP2 RVA 0x2038dc0
inline GameCore::DiscussionTypes Discussion::GetDiscussionType() const { return eDiscussionPoint; }

} // namespace GameCore::Congress

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"

namespace GameCore::Congress {
inline CongressPolicyTypes Discussion::GetPolicyType() const { return CongressPolicyTypes::DISCUSSION; }
}
namespace GameCore::Congress {
inline void Discussion::LogOptionsChosen(Interfaces::ILogFile1*, PlayerTypes, int, int) {}
}

namespace GameCore::Congress {
inline const int Manager::GetLastCongressTurn() const { return m_iLastNormalSession.get(); }
}
namespace GameCore::Congress {
inline const int Manager::GetLastSpecialCongressTurn() const { return m_iLastSpecialSession.get(); }
}
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include <algorithm>
namespace GameCore::Congress {

template<class T>
inline void Resolution::GetResolutionTargets(PlayerTypes player, PossibleResolutionVector<T>& output) const {
    if (m_target && static_cast<uint>(player) <= 63) output = m_target->GetPossibleResolutionTargetsFor(player, T{});
}
template<>
inline void Resolution::GetResolutionTargets<String::Basic>(PlayerTypes player, PossibleResolutionVector<String::Basic>& output) const {
    if (m_target && static_cast<uint>(player) <= 63) m_target->GetPossibleResolutionTargetStrings(player, output);
}

template<class T>
inline void Resolution::SubmitTargetAndOption(PlayerTypes player, const T& target, int option) {
    if (static_cast<uint>(player) <= 63) iSelectedOption[static_cast<int>(player)] = option;
    if (m_target) m_target->SubmitTarget(player, target);
}

template<class T>
inline void Manager::GetPossibleResolutionTargets(PlayerTypes player, ResolutionTypes type, ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>& output) const {
    type = ::GameCore::Types::GetIndex(type);
    const Resolution* it = std::find_if(m_Resolutions.get().begin(), m_Resolutions.get().end(), [type](const Resolution& entry) { return entry.GetResolutionType() == type; });
    if (it != m_Resolutions.get().end() && it) it->GetResolutionTargets(player, output);
}

template<class T>
bool Manager::SubmitResolutionDecision(PlayerTypes player, ResolutionTypes type, const T& choice, int option) {
    type = ::GameCore::Types::GetIndex(type);
    Resolution* it = std::find_if(m_Resolutions.edit().begin(), m_Resolutions.edit().end(), [type](const Resolution& entry) { return entry.GetResolutionType() == type; });
    if (it != m_Resolutions.edit().end() && it && choice >= T{}) {
        it->SubmitTargetAndOption(player, choice, option);
        it->LogOptionsChosen(player, option, static_cast<int>(choice));
        return true;
    }
    return false;
}

template<class T>
bool Manager::SubmitResolutionDecisionFromUi(PlayerTypes player, ResolutionTypes type, const T& choice, int option) {
    type = ::GameCore::Types::GetIndex(type);
    Resolution* it = std::find_if(m_Resolutions.edit().begin(), m_Resolutions.edit().end(), [type](const Resolution& entry) { return entry.GetResolutionType() == type; });
if (it == m_Resolutions.edit().end() || !it) return false;
    if (choice >= T{}) { ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>> pt;
    it->GetResolutionTargets(player, pt);
    if (choice < static_cast<T>(pt.size())) { const T a = pt[static_cast<int>(choice)];
    it->SubmitTargetAndOption(player, a, option);
    it->LogOptionsChosen(player, option, static_cast<int>(a));
    return true; } } return false;
}

} // namespace GameCore::Congress

// Linux XP2 RVA 0x2c4fef0
inline bool GameCore::Congress::Policy::IsVotingAllowed() const { return false; }
