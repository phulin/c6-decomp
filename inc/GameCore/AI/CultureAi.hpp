#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class CivicAnalysis; }
namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { struct ModifierAnalyzer; }
namespace GameCore::AI { class PolicyAnalysis; }
namespace GameCore::AI { class ResolutionAnalysis; }
namespace GameCore::AI { class RockBandAnalysis; }
namespace GameCore::Congress { class Manager; }
namespace GameCore::Player { class Culture; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/BoostManager.hpp"
#include "GameCore/AI/CivicAnalyzer.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/CultureAi_GreatWorks.hpp"
#include "GameCore/AI/OffTurnProcessingStatus.hpp"
#include "GameCore/AI/PolicyAnalyzer.hpp"
#include "GameCore/AI/ResolutionAnalyzer.hpp"
#include "GameCore/AI/RockBandAnalyzer.hpp"
#include "GameCore/AI/ShouldContinueFunction.hpp"
#include "GameCore/AgendaTypes.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/DiscussionTypes.hpp"
#include "GameCore/EmergencyTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/GovernmentSlotTypes.hpp"
#include "GameCore/GovernmentTypes.hpp"
#include "GameCore/GreatWorkListIndex.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/ParentPtr.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PolicyTypes.hpp"
#include "GameCore/PseudoYieldTypes.hpp"
#include "GameCore/ResolutionTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI { class CultureAi; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::CultureAi &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::CultureAi &);
}

namespace GameCore::AI {

class CultureAi {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::CultureAi &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::CultureAi &);
    static const int AI_GOVERNMENT_POLICIES = -1141586331;
    FAutoArchiveClassContainer<GameCore::AI::CultureAi> m_syncArchive;
    GameCore::ParentPtr<GameCore::Player::Instance> m_player;
    GameCore::Message::Handle m_turnActivatedSignal;
    GameCore::Message::Handle m_startTurnSignal;
    GameCore::Message::Handle m_offTurnSignal;
    GameCore::Message::Handle m_civicCompletedSignal;
    GameCore::Message::Handle m_policySlotsChangedSignal;
    GameCore::Message::Handle m_receivedContractSignal;
    GameCore::Message::Handle m_worldCongressResolutionVote;
    GameCore::Message::Handle m_worldCongressResolutionBid;
    GameCore::Message::Handle m_worldCongressChooseOption;
    GameCore::Message::Handle m_emergencyStarted;
    GameCore::Message::Handle m_emergencyEnded;
    FAutoVariable<bool, GameCore::AI::CultureAi> m_doneOffTurn;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CultureAi> m_priority;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_favoredCivics;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_favoredPolicies;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_favoredResolutions;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_favoredDiscussions;
    FAutoVariable<::Types::Vector<GameCore::AI::Control::Handle, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_managedContracts;
    FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::CultureAi> m_boostManager;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_congressPseudoYieldPreferences;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_pseudoYieldPreferences;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_bestSlotPolicyValues;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::AI::CultureAi> m_nationalParkSpots;
    FAutoVariable<int, GameCore::AI::CultureAi> m_numNaturalists;
    FAutoVariable<bool, GameCore::AI::CultureAi> m_mustChangePolicies;
    FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi> m_greatWorkManager;
    GameCore::AI::CivicAnalyzer m_threadedCivicAnalyzer;
    GameCore::AI::PolicyAnalyzer m_threadedPolicyAnalyzer;
    GameCore::AI::ResolutionAnalyzer m_threadedResolutionAnalyzer;
    GameCore::AI::RockBandAnalyzer m_threadedRockbandAnalyzer;
    bool m_changingGovernment;
    FAutoVariable<::Types::Vector<GameCore::AI::CivicAnalysis, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_civicAnalyzers;
    FAutoVariable<::Types::Vector<GameCore::AI::PolicyAnalysis, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_policyAnalyzers;
    FAutoVariable<::Types::Vector<GameCore::AI::ResolutionAnalysis, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_resolutionAnalyzers;
    FAutoVariable<::Types::Vector<GameCore::AI::RockBandAnalysis, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_rockbandAnalyzers;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_govtValues;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_civicModifiers;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_governmentModifiers;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_policyModifiers;
public:
    // XP2 declaration 0x202bd40
    CultureAi();
    // XP2 declaration 0x202c820
    ~CultureAi();
    // XP2 declaration 0x202ce70
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x20310b0
    void InitializePostLoad();
    // XP2 declaration 0x2031100
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x202cc00
    void Uninitialize();
    // XP2 declaration 0x202cf40
    GameCore::Player::Culture & GetCulture();
    // XP2 declaration 0x202cf60
    const GameCore::Player::Culture & GetCulture() const;
    // XP2 declaration 0x202cf80
    int EstimatedTimeToResearch(GameCore::CivicTypes civic) const;
    // XP2 declaration 0x202b230
    GameCore::FixedPoint CivicValue(GameCore::CivicTypes civic) const;
    // XP2 declaration 0x202d070
    void IncreasePriority(GameCore::CivicTypes civic, GameCore::FixedPoint amount);
    // XP2 declaration 0x203b850
    bool HasAnalyzedCivicTree() const;
    // XP2 declaration 0x1fe50e0
    bool HasAnalyzedPolicyTree() const;
    // XP2 declaration 0x202d110
    GameCore::FixedPoint GetValueOfPolicy(GameCore::PolicyTypes policy) const;
    // XP2 declaration 0x21d5580
    GameCore::FixedPoint GetValueOfGovt(GameCore::GovernmentTypes govt) const;
    // XP2 declaration 0x202d150
    int GetBestParkSpot() const;
    // XP2 declaration 0x202d180
    int GetBestParkTourism() const;
    // XP2 declaration 0x21d65a0
    bool HasNaturalist() const;
    // XP2 declaration 0x202ef80
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x202d1d0
    GameCore::FixedPoint GetGreatWorkValue(GameCore::GreatWorkListIndex gw, bool fromMe) const;
    GameCore::FixedPoint PseudoYieldBonus(GameCore::PseudoYieldTypes) const;
    // XP2 declaration 0x21d5bc0
    GameCore::FixedPoint BestPolicyValue(GameCore::GovernmentSlotTypes slotType) const;
    // XP2 declaration 0x2036770
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetCivicAnalyzers() const;
    // XP2 declaration 0x2036760
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetGovernmentAnalyzers() const;
    // XP2 declaration 0x2036750
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetPolicyAnalyzers() const;
    // XP2 declaration 0x213d030
    const ::Types::Vector<GameCore::AI::RockBandAnalysis, ::Types::LinearAlloc::Default<1, 0> > & GetRockBandDestinations() const;
    // XP2 declaration 0x202d250
    void VoteForWorldCongressResolution(GameCore::Congress::Manager & congress);
    // XP2 declaration 0x202de80
    void BidOnWorldCongressResolution(GameCore::Congress::Manager & congress);
    // XP2 declaration 0x202e530
    void ChooseWorldCongressResolutionOptions(GameCore::Congress::Manager & congress);
    // XP2 declaration 0x210e430
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & EditFavoredResolutions();
    // XP2 declaration 0x2036970
    bool IsResolutionFavored(GameCore::ResolutionTypes res) const;
    // XP2 declaration 0x2036990
    bool IsResolutionDisfavored(GameCore::ResolutionTypes res) const;
    // XP2 declaration 0x210e4c0
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & EditFavoredDiscussions();
    // XP2 declaration 0x2038e10
    bool IsDiscussionFavored(GameCore::DiscussionTypes res) const;
    // XP2 declaration 0x2038e30
    bool IsDiscussionDisfavored(GameCore::DiscussionTypes res) const;
    // XP2 declaration 0x202ecb0
    void GetBestCivicsToResearch(uint numCivics, GameCore::FixedPoint minScore, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & civics, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & scores) const;
private:
    CultureAi(const GameCore::AI::CultureAi &);
    GameCore::AI::CultureAi & operator=(const GameCore::AI::CultureAi &);
    // XP2 declaration 0x20292f0
    void InitArchive();
    // XP2 declaration 0x20293b0
    void InitializeLists();
    // XP2 declaration 0x2030810
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x20307c0
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x2031500
    void QueueNextCivic(GameCore::CivicTypes completedCivic);
    // XP2 declaration 0x20300c0
    void PurchaseAndSlotPolicies(GameCore::CivicTypes completedCivic);
    // XP2 declaration 0x2030df0
    void OnEmergencyStarts(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency, int startingTurn);
    // XP2 declaration 0x2030f50
    void OnEmergencyEnds(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency, int startingTurn);
    // XP2 declaration 0x2031270
    void LogPolicyScores();
};

} // namespace GameCore::AI
