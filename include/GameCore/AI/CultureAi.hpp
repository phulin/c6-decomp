#pragma once

#include <EASTL/vector.h>
#include "c6/fixed_point.hpp"
#include "c6/auto_archive.hpp"
#include "c6/auto_variable.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class CultureAi {
public:
    // XP2 declaration 0x1fe50e0
    bool HasAnalyzedPolicyTree() const;
private:
    // XP2 declaration 0x20292f0
    void InitArchive();
    // XP2 declaration 0x20293b0
    void InitializeLists();
public:
    // XP2 declaration 0x202b230
    GameCore::FixedPoint CivicValue(GameCore::CivicTypes civic) const;
    // XP2 declaration 0x202bd40
    CultureAi();
    // XP2 declaration 0x202c820
    ~CultureAi();
    // XP2 declaration 0x202cc00
    void Uninitialize();
    // XP2 declaration 0x202ce70
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x202cf40
    GameCore::Player::Culture & GetCulture();
    // XP2 declaration 0x202cf60
    const GameCore::Player::Culture & GetCulture() const;
    // XP2 declaration 0x202cf80
    int EstimatedTimeToResearch(GameCore::CivicTypes civic) const;
    // XP2 declaration 0x202d070
    void IncreasePriority(GameCore::CivicTypes civic, GameCore::FixedPoint amount);
    // XP2 declaration 0x202d110
    GameCore::FixedPoint GetValueOfPolicy(GameCore::PolicyTypes policy) const;
    // XP2 declaration 0x202d150
    int GetBestParkSpot() const;
    // XP2 declaration 0x202d180
    int GetBestParkTourism() const;
    // XP2 declaration 0x202d1d0
    GameCore::FixedPoint GetGreatWorkValue(GameCore::GreatWorkListIndex gw, bool fromMe) const;
    // XP2 declaration 0x202d250
    void VoteForWorldCongressResolution(GameCore::Congress::Manager & congress);
    // XP2 declaration 0x202de80
    void BidOnWorldCongressResolution(GameCore::Congress::Manager & congress);
    // XP2 declaration 0x202e530
    void ChooseWorldCongressResolutionOptions(GameCore::Congress::Manager & congress);
    // XP2 declaration 0x202ecb0
    // DWARF: void GetBestCivicsToResearch(uint numCivics, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & civics, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const;
    void GetBestCivicsToResearch(unsigned int numCivics, GameCore::FixedPoint minScore, xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> & civics, xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & scores) const;
    // XP2 declaration 0x202ef80
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
private:
    // XP2 declaration 0x20300c0
    void PurchaseAndSlotPolicies(GameCore::CivicTypes completedCivic);
    // XP2 declaration 0x20307c0
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x2030810
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x2030df0
    void OnEmergencyStarts(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency, int startingTurn);
    // XP2 declaration 0x2030f50
    void OnEmergencyEnds(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency, int startingTurn);
public:
    // XP2 declaration 0x20310b0
    void InitializePostLoad();
    // XP2 declaration 0x2031100
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
private:
    // XP2 declaration 0x2031270
    void LogPolicyScores();
    // XP2 declaration 0x2031500
    void QueueNextCivic(GameCore::CivicTypes completedCivic);
public:
    // XP2 declaration 0x2036750
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetPolicyAnalyzers() const;
    const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & GetPolicyAnalyzers() const;
    // XP2 declaration 0x2036760
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetGovernmentAnalyzers() const;
    const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & GetGovernmentAnalyzers() const;
    // XP2 declaration 0x2036770
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetCivicAnalyzers() const;
    const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & GetCivicAnalyzers() const;
    // XP2 declaration 0x2036970
    bool IsResolutionFavored(GameCore::ResolutionTypes res) const;
    // XP2 declaration 0x2036990
    bool IsResolutionDisfavored(GameCore::ResolutionTypes res) const;
    // XP2 declaration 0x2038e10
    bool IsDiscussionFavored(GameCore::DiscussionTypes res) const;
    // XP2 declaration 0x2038e30
    bool IsDiscussionDisfavored(GameCore::DiscussionTypes res) const;
    // XP2 declaration 0x203b850
    bool HasAnalyzedCivicTree() const;
    // XP2 declaration 0x210e430
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditFavoredResolutions();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & EditFavoredResolutions();
    // XP2 declaration 0x210e4c0
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditFavoredDiscussions();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & EditFavoredDiscussions();
    // XP2 declaration 0x213d030
    // DWARF: const Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1, 0> > & GetRockBandDestinations() const;
    const xp2::Type<"Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1, 0> >"> & GetRockBandDestinations() const;
    // XP2 declaration 0x21d5580
    GameCore::FixedPoint GetValueOfGovt(GameCore::GovernmentTypes govt) const;
    // XP2 declaration 0x21d5bc0
    GameCore::FixedPoint BestPolicyValue(GameCore::GovernmentSlotTypes slotType) const;
    // XP2 declaration 0x21d65a0
    bool HasNaturalist() const;
private:
    xp2::Type<"const int"> AI_GOVERNMENT_POLICIES;
    ::c6::FAutoArchiveClassContainer<GameCore::AI::CultureAi> m_syncArchive{*this, "AI::CultureAi"};  // 0x0
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_player;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_turnActivatedSignal;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_startTurnSignal;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_offTurnSignal;  // 0xc0
    xp2::Type<"GameCore::Message::Handle"> m_civicCompletedSignal;  // 0xd0
    xp2::Type<"GameCore::Message::Handle"> m_policySlotsChangedSignal;  // 0xe0
    xp2::Type<"GameCore::Message::Handle"> m_receivedContractSignal;  // 0xf0
    xp2::Type<"GameCore::Message::Handle"> m_worldCongressResolutionVote;  // 0x100
    xp2::Type<"GameCore::Message::Handle"> m_worldCongressResolutionBid;  // 0x110
    xp2::Type<"GameCore::Message::Handle"> m_worldCongressChooseOption;  // 0x120
    xp2::Type<"GameCore::Message::Handle"> m_emergencyStarted;  // 0x130
    xp2::Type<"GameCore::Message::Handle"> m_emergencyEnded;  // 0x140
    ::c6::FAutoVariable<bool, GameCore::AI::CultureAi> m_doneOffTurn;  // 0x150
    ::c6::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CultureAi> m_priority;  // 0x168
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi>"> m_favoredCivics;  // 0x180
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi>"> m_favoredPolicies;  // 0x1a8
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi>"> m_favoredResolutions;  // 0x1d0
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi>"> m_favoredDiscussions;  // 0x1f8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi>"> m_managedContracts;  // 0x220
    xp2::Type<"FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::CultureAi>"> m_boostManager;  // 0x248
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi>"> m_congressPseudoYieldPreferences;  // 0x298
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi>"> m_pseudoYieldPreferences;  // 0x2c0
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi>"> m_bestSlotPolicyValues;  // 0x2e8
    ::c6::FAutoVariable<eastl::vector<int>, GameCore::AI::CultureAi> m_nationalParkSpots;  // 0x310
    ::c6::FAutoVariable<int, GameCore::AI::CultureAi> m_numNaturalists;  // 0x340
    ::c6::FAutoVariable<bool, GameCore::AI::CultureAi> m_mustChangePolicies;  // 0x358
    xp2::Type<"FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi>"> m_greatWorkManager;  // 0x370
    xp2::Type<"GameCore::AI::CivicAnalyzer"> m_threadedCivicAnalyzer;  // 0x400
    xp2::Type<"GameCore::AI::PolicyAnalyzer"> m_threadedPolicyAnalyzer;  // 0x438
    xp2::Type<"GameCore::AI::ResolutionAnalyzer"> m_threadedResolutionAnalyzer;  // 0x470
    xp2::Type<"GameCore::AI::RockBandAnalyzer"> m_threadedRockbandAnalyzer;  // 0x4a8
    bool m_changingGovernment;  // 0x4e0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi>"> m_civicAnalyzers;  // 0x4e8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi>"> m_policyAnalyzers;  // 0x510
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi>"> m_resolutionAnalyzers;  // 0x538
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi>"> m_rockbandAnalyzers;  // 0x560
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi>"> m_govtValues;  // 0x588
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_civicModifiers;  // 0x5b0
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_governmentModifiers;  // 0x5c8
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_policyModifiers;  // 0x5e0
};

} // namespace GameCore::AI
