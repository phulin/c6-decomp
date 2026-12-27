#pragma once

#include "Libraries.hpp"

namespace GameCore::Congress { class Discussion; }
namespace GameCore::Congress { class Policy; }
namespace GameCore::Definition { class Resolution; }
namespace GameCore::Emergency { class Instance; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Congress/Resolution.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetResolutionDefinitions.hpp"
#include "GameCore/DiscussionTypes.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/CreateComponentFunc.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ProposalRestrictionReasons.hpp"
#include "GameCore/ResolutionTypes.hpp"
#include "GameCore/VotingRestrictionReasons.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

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
    virtual ~Manager() = default;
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
