#pragma once

#include <EASTL/vector.h>
#include "FixedPointT.hpp"
#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/BoostManager.hpp"
#include "GameCore/AI/CivicAnalyzer.hpp"
#include "GameCore/AI/CultureAi_GreatWorks.hpp"
#include "GameCore/AI/PolicyAnalyzer.hpp"
#include "GameCore/AI/ResolutionAnalyzer.hpp"
#include "GameCore/AI/RockBandAnalyzer.hpp"
#include "GameCore/ParentPtr.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include <vector>

namespace GameCore::AI {

class CultureAi {
    friend struct ImprovementTimingTest;
    friend struct CultureLifetimeTest;
    friend class Control::CivicResearchContract;
    const Game::Culture& civicRules() const;
public:
    bool HasAnalyzedPolicyTree() const;
    // Policy stage for hosts that have already completed the civic and tech analyses.
    void SubmitPolicyAnalysis(GlobalAi& ai);
private:
    void InitArchive();
    void InitializeLists();
public:
    GameCore::FixedPoint CivicValue(GameCore::CivicTypes civic) const;
    CultureAi();
    CultureAi_GreatWorks& greatWorkManager() { return m_greatWorkManager.m_value; }
    ~CultureAi();
    void Uninitialize();
    void Initialize(GameCore::Player::Instance * player);
    bool boundTo(const Player::Instance& player) const { return m_player.get() == &player; }
    GameCore::Player::Culture & GetCulture();
    const GameCore::Player::Culture & GetCulture() const;
    void BindAnalysis(Player::Instance& player, CivicAnalysis::Rows&& rows) {
        m_player = &player;
        m_civicAnalyzers.m_value = std::move(rows);
    }
    bool HasAnalysis(CivicTypes civic) const {
        return static_cast<unsigned>(civic) < m_civicAnalyzers.m_value.size();
    }
    int EstimatedTimeToResearch(GameCore::CivicTypes civic) const;
    void IncreasePriority(GameCore::CivicTypes civic, GameCore::FixedPoint amount);
    GameCore::FixedPoint GetValueOfPolicy(GameCore::PolicyTypes policy) const;
    // Park analysis stage of DoTurnActivate, also usable with a borrowed park manager.
    void RefreshParkSpots(const Game::NationalParks& parks);
    int GetBestParkSpot() const;
    // XP2 declaration 0x202d180
    int GetBestParkTourism() const;
    FixedPointT<8> GetGreatWorkValue(GameCore::GreatWorkListIndex gw, bool fromMe) const;
    // XP2 declaration 0x202d250
    void VoteForWorldCongressResolution(GameCore::Congress::Manager & congress);
    // XP2 declaration 0x202de80
    void BidOnWorldCongressResolution(GameCore::Congress::Manager & congress);
    // XP2 declaration 0x202e530
    void ChooseWorldCongressResolutionOptions(GameCore::Congress::Manager & congress);
    // XP2 declaration 0x202ecb0
    // DWARF: void GetBestCivicsToResearch(uint numCivics, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & civics, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const;
    void GetBestCivicsToResearch(unsigned int numCivics, GameCore::FixedPoint minScore, std::vector<unsigned int> & civics, std::vector<int> & scores) const;
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
private:
    // XP2 declaration 0x20300c0
    void PurchaseAndSlotPolicies(GameCore::CivicTypes completedCivic);
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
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
    void QueueNextCivic(GameCore::CivicTypes completedCivic);
public:
    const TreeModifierLists & GetPolicyAnalyzers() const;
    const TreeModifierLists & GetGovernmentAnalyzers() const;
    const TreeModifierLists & GetCivicAnalyzers() const;
    // XP2 declaration 0x2036970
    bool IsResolutionFavored(GameCore::ResolutionTypes res) const;
    // XP2 declaration 0x2036990
    bool IsResolutionDisfavored(GameCore::ResolutionTypes res) const;
    // XP2 declaration 0x2038e10
    bool IsDiscussionFavored(GameCore::DiscussionTypes res) const;
    // XP2 declaration 0x2038e30
    bool IsDiscussionDisfavored(GameCore::DiscussionTypes res) const;
    bool HasAnalyzedCivicTree() const;
    // XP2 declaration 0x210e430
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditFavoredResolutions();
    std::vector<int> & EditFavoredResolutions();
    // XP2 declaration 0x210e4c0
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditFavoredDiscussions();
    std::vector<int> & EditFavoredDiscussions();
    // XP2 declaration 0x213d030
    // DWARF: const Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1, 0> > & GetRockBandDestinations() const;
    const std::vector<GameCore::AI::RockBandAnalysis> & GetRockBandDestinations() const;
    GameCore::FixedPoint GetValueOfGovt(GameCore::GovernmentTypes govt) const;
    GameCore::FixedPoint BestPolicyValue(GameCore::GovernmentSlotTypes slotType) const;
    // XP2 declaration 0x21d65a0
    bool HasNaturalist() const;
private:
    static const int AI_GOVERNMENT_POLICIES = -1141586331;
    ::FAutoArchiveClassContainer<GameCore::AI::CultureAi> m_syncArchive{*this, "AI::CultureAi"};  // 0x0
    GameCore::ParentPtr<GameCore::Player::Instance> m_player;  // 0x98
    GameCore::Message::Handle m_turnActivatedSignal;  // 0xa0
    GameCore::Message::Handle m_startTurnSignal;  // 0xb0
    GameCore::Message::Handle m_offTurnSignal;  // 0xc0
    GameCore::Message::Handle m_civicCompletedSignal;  // 0xd0
    GameCore::Message::Handle m_policySlotsChangedSignal;  // 0xe0
    GameCore::Message::Handle m_receivedContractSignal;  // 0xf0
    GameCore::Message::Handle m_worldCongressResolutionVote;  // 0x100
    GameCore::Message::Handle m_worldCongressResolutionBid;  // 0x110
    GameCore::Message::Handle m_worldCongressChooseOption;  // 0x120
    GameCore::Message::Handle m_emergencyStarted;  // 0x130
    GameCore::Message::Handle m_emergencyEnded;  // 0x140
    ::FAutoVariable<bool, GameCore::AI::CultureAi> m_doneOffTurn;  // 0x150
    ::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CultureAi> m_priority;  // 0x168
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>, CultureAi> m_favoredCivics;  // 0x180
    FAutoVariable<eastl::vector<bool>, GameCore::AI::CultureAi> m_favoredPolicies;  // 0x1a8
    FAutoVariable<std::vector<int>, GameCore::AI::CultureAi> m_favoredResolutions;  // 0x1d0
    FAutoVariable<std::vector<int>, GameCore::AI::CultureAi> m_favoredDiscussions;  // 0x1f8
    FAutoVariable<::Types::Vector<Control::Handle, ::Types::LinearAlloc::Default<1, 0>>, CultureAi> m_managedContracts;  // 0x220
    FAutoVariable<BoostManager, CultureAi> m_boostManager;  // 0x248
    FAutoVariable<std::vector<FixedPointT<8>>, GameCore::AI::CultureAi> m_congressPseudoYieldPreferences;  // 0x298
    FAutoVariable<std::vector<FixedPointT<8>>, GameCore::AI::CultureAi> m_pseudoYieldPreferences;  // 0x2c0
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>, CultureAi> m_bestSlotPolicyValues;  // 0x2e8
    ::FAutoVariable<eastl::vector<int>, GameCore::AI::CultureAi> m_nationalParkSpots;  // 0x310
    ::FAutoVariable<int, GameCore::AI::CultureAi> m_numNaturalists;  // 0x340
    ::FAutoVariable<bool, GameCore::AI::CultureAi> m_mustChangePolicies;  // 0x358
    FAutoVariable<CultureAi_GreatWorks, CultureAi> m_greatWorkManager;  // 0x370
    CivicAnalyzer m_threadedCivicAnalyzer;  // 0x400
    PolicyAnalyzer m_threadedPolicyAnalyzer;  // 0x438
    ResolutionAnalyzer m_threadedResolutionAnalyzer;  // 0x470
    RockBandAnalyzer m_threadedRockbandAnalyzer;  // 0x4a8
    bool m_changingGovernment;  // 0x4e0
    FAutoVariable<CivicAnalysis::Rows, GameCore::AI::CultureAi> m_civicAnalyzers;  // 0x4e8
    FAutoVariable<PolicyAnalysis::Rows, GameCore::AI::CultureAi> m_policyAnalyzers;  // 0x510
    FAutoVariable<std::vector<GameCore::AI::ResolutionAnalysis>, GameCore::AI::CultureAi> m_resolutionAnalyzers;  // 0x538
    FAutoVariable<std::vector<GameCore::AI::RockBandAnalysis>, GameCore::AI::CultureAi> m_rockbandAnalyzers;  // 0x560
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>, CultureAi> m_govtValues;  // 0x588
    TreeModifierLists m_civicModifiers;  // 0x5b0
    TreeModifierLists m_governmentModifiers;  // 0x5c8
    TreeModifierLists m_policyModifiers;  // 0x5e0
};

} // namespace GameCore::AI
