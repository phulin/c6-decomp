#pragma once
#include "Serialization/EconomicAIStream.hpp"

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/BoostManager.hpp"
#include "GameCore/AI/TechAnalyzer.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include <vector>

namespace GameCore {
template<>
struct IndexListStorage<bool, Definition::TechnologyCollection> {
    using type = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>;
};
}

namespace GameCore::AI {

class Research {
    // The Diplomatic managed-contract variable also uses Research as its XP2 owner tag.
    friend struct Diplomatic;
    using ContractList = ::Types::Vector<Control::Handle, ::Types::LinearAlloc::Default<1, 0>>;
    static FAutoVariable<ContractList, Research> diplomaticContracts(FAutoArchive&);
    static ContractList& contracts(FAutoVariable<ContractList, Research>&);
    static const ContractList& contracts(const FAutoVariable<ContractList, Research>&);
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const Research&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Research&);
    friend struct ImprovementTimingTest;
    friend class Control::TechResearchContract;
public:
    bool HasAnalyzedTechTree() const;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>& EditFavoredTechs();
private:
    void Write(Serialization::OStream & stream) const;
    void Read(Serialization::IStream & stream);
public:
    Research();
    ~Research();
    bool Initialize(GameCore::Player::Instance * pPlayer);
private:
    void InitArchive();
    void InitializeLists(const GameCore::Player::Instance * player);
public:
    bool IsInitialized() const;
    bool readyForAgendas(const Player::Instance& player) const;
    void Uninitialize();
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
private:
    void QueueNextTech(GameCore::TechTypes completedTech);
    // XP2 declaration 0x2186410
    void LogTechScores();
public:
    void DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority);
private:
    void UpdateTreeSearchInfo();
public:
    // XP2 declaration 0x21867e0
    // DWARF: void GetBestTechsToResearch(uint numTechs, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & techs, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const;
    void GetBestTechsToResearch(unsigned int numTechs, GameCore::FixedPoint minScore, std::vector<unsigned int> & techs, std::vector<int> & scores) const;
private:
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    void AnalyzeMilitaryTech();
public:
    GameCore::PlayerTypes GetOwner() const;
    void OnResearchCompleted(GameCore::TechTypes completedTech);
    GameCore::TechTypes GetCurrentResearch() const;
    void SetResearchTarget(GameCore::TechTypes tech);
    bool HasTech(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2186dd0
    GameCore::TechTypes GetBestResearchAgreementTech(GameCore::PlayerTypes partner) const;
private:
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
public:
    // Standalone valuation checks can also supply completed rows.
    void BindAnalysis(Player::Instance& player, TechTreeAnalysis::Rows&& rows, int remaining);
    bool HasAnalysis(TechTypes tech) const;
    int EstimatedTurnsToResearch(GameCore::TechTypes tech) const;
    GameCore::FixedPoint TechValue(GameCore::TechTypes tech) const;
    bool HasTechBoostFor(GameCore::TechTypes tech) const;
    void IncreasePriority(GameCore::TechTypes tech, GameCore::FixedPoint amount);
    void AddFavoredTech(GameCore::TechTypes tech, bool favored);
    void InitializePostLoad();
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    const TreeModifierLists & GetTechModifierAnalyzers() const;
    bool IsFavoredTech(GameCore::TechTypes tech) const;
private:
    static const int NUM_TECH_CONTRACTS = 15;
    static const unsigned int AI_TECH_RESEARCH = 2757883973U;
    ::FAutoArchiveClassContainer<GameCore::AI::Research> m_syncArchive{*this, "AI::Research"};  // 0x0
    bool m_Initialized;  // 0x98
    GameCore::Player::Instance * m_pPlayer;  // 0xa0
    ::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Research> m_priority;  // 0xa8
    GameCore::Message::Handle m_techAddedSignal;  // 0xc0
    GameCore::Message::Handle m_turnActivatedSignal;  // 0xd0
    GameCore::Message::Handle m_turnDeactivatedSignal;  // 0xe0
    GameCore::Message::Handle m_startNewTurnSignal;  // 0xf0
    GameCore::Message::Handle m_offTurnProcessingSignal;  // 0x100
    GameCore::Message::Handle m_receivedContractSignal;  // 0x110
    GameCore::Message::Handle m_getEfficiencySignal;  // 0x120
    ::FAutoVariable<bool, GameCore::AI::Research> m_doneOffTurn;  // 0x130
    TechAnalyzer m_treeAnalyzer;  // 0x148
    FAutoVariable<::Types::Vector<Control::Handle, ::Types::LinearAlloc::Default<1, 0>>, GameCore::AI::Research> m_managedContracts;  // 0x180
    FAutoVariable<BoostManager, Research> m_boostManager;  // 0x1a8
    FAutoVariable<TechTreeAnalysis::Rows, GameCore::AI::Research> m_treeAnalysis;  // 0x1f8
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>, GameCore::AI::Research> m_turnsToResearchUnit;  // 0x220
    ::FAutoVariable<GameCore::TechTypes, GameCore::AI::Research> m_researchTarget;  // 0x248
    FAutoVariable<IndexList<bool, Definition::TechnologyCollection, &Definitions::GetTechnologyDefinitions>, Research> m_favoredTechs;  // 0x260
    ::FAutoVariable<int, GameCore::AI::Research> m_turnsRemainingOnCurrentResearch;  // 0x290
    TreeModifierLists m_techModifiers;  // 0x2a8
};

} // namespace GameCore::AI
