#pragma once

#include "c6/auto_archive.hpp"
#include "c6/auto_variable.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class Research {
public:
    // XP2 declaration 0x1fe50b0
    bool HasAnalyzedTechTree() const;
    // XP2 declaration 0x210ce40
    // DWARF: Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & EditFavoredTechs();
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & EditFavoredTechs();
private:
    // XP2 declaration 0x2183d20
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x2183e40
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x2184a60
    Research();
    // XP2 declaration 0x2184fa0
    ~Research();
    // XP2 declaration 0x2185090
    bool Initialize(GameCore::Player::Instance * pPlayer);
private:
    // XP2 declaration 0x2185100
    void InitArchive();
    // XP2 declaration 0x21851b0
    void InitializeLists(const GameCore::Player::Instance * player);
public:
    // XP2 declaration 0x2185920
    bool IsInitialized() const;
    // XP2 declaration 0x2185930
    void Uninitialize();
    // XP2 declaration 0x2185a70
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
private:
    // XP2 declaration 0x2186110
    void QueueNextTech(GameCore::TechTypes completedTech);
    // XP2 declaration 0x2186410
    void LogTechScores();
public:
    // XP2 declaration 0x2186670
    void DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority);
private:
    // XP2 declaration 0x21866c0
    void UpdateTreeSearchInfo();
public:
    // XP2 declaration 0x21867e0
    // DWARF: void GetBestTechsToResearch(uint numTechs, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & techs, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const;
    void GetBestTechsToResearch(unsigned int numTechs, GameCore::FixedPoint minScore, xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> & techs, xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & scores) const;
private:
    // XP2 declaration 0x2186aa0
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x2186af0
    void AnalyzeMilitaryTech();
public:
    // XP2 declaration 0x2186b40
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2186b50
    void OnResearchCompleted(GameCore::TechTypes completedTech);
    // XP2 declaration 0x2186d70
    GameCore::TechTypes GetCurrentResearch() const;
    // XP2 declaration 0x2186d90
    void SetResearchTarget(GameCore::TechTypes tech);
    // XP2 declaration 0x2186db0
    bool HasTech(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2186dd0
    GameCore::TechTypes GetBestResearchAgreementTech(GameCore::PlayerTypes partner) const;
private:
    // XP2 declaration 0x2186f00
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
public:
    // XP2 declaration 0x2186f60
    int EstimatedTurnsToResearch(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2187000
    GameCore::FixedPoint TechValue(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2187040
    bool HasTechBoostFor(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2187060
    void IncreasePriority(GameCore::TechTypes tech, GameCore::FixedPoint amount);
    // XP2 declaration 0x2187100
    void AddFavoredTech(GameCore::TechTypes tech, bool favored);
    // XP2 declaration 0x21871b0
    void InitializePostLoad();
    // XP2 declaration 0x2187200
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x2189660
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetTechModifierAnalyzers() const;
    const xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> & GetTechModifierAnalyzers() const;
    // XP2 declaration 0x21d6250
    bool IsFavoredTech(GameCore::TechTypes tech) const;
private:
    xp2::Type<"const int"> NUM_TECH_CONTRACTS;
    xp2::Type<"const uint"> AI_TECH_RESEARCH;
    ::c6::FAutoArchiveClassContainer<GameCore::AI::Research> m_syncArchive{*this, "AI::Research"};  // 0x0
    bool m_Initialized;  // 0x98
    GameCore::Player::Instance * m_pPlayer;  // 0xa0
    ::c6::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Research> m_priority;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_techAddedSignal;  // 0xc0
    xp2::Type<"GameCore::Message::Handle"> m_turnActivatedSignal;  // 0xd0
    xp2::Type<"GameCore::Message::Handle"> m_turnDeactivatedSignal;  // 0xe0
    xp2::Type<"GameCore::Message::Handle"> m_startNewTurnSignal;  // 0xf0
    xp2::Type<"GameCore::Message::Handle"> m_offTurnProcessingSignal;  // 0x100
    xp2::Type<"GameCore::Message::Handle"> m_receivedContractSignal;  // 0x110
    xp2::Type<"GameCore::Message::Handle"> m_getEfficiencySignal;  // 0x120
    ::c6::FAutoVariable<bool, GameCore::AI::Research> m_doneOffTurn;  // 0x130
    xp2::Type<"GameCore::AI::TechAnalyzer"> m_treeAnalyzer;  // 0x148
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Research>"> m_managedContracts;  // 0x180
    xp2::Type<"FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research>"> m_boostManager;  // 0x1a8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Research>"> m_treeAnalysis;  // 0x1f8
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Research>"> m_turnsToResearchUnit;  // 0x220
    ::c6::FAutoVariable<GameCore::TechTypes, GameCore::AI::Research> m_researchTarget;  // 0x248
    xp2::Type<"FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research>"> m_favoredTechs;  // 0x260
    ::c6::FAutoVariable<int, GameCore::AI::Research> m_turnsRemainingOnCurrentResearch;  // 0x290
    xp2::Type<"Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_techModifiers;  // 0x2a8
};

} // namespace GameCore::AI
