#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::Research
namespace GameCore::AI {
class Research {
public:
    // XP2 declaration 0x2184a60
    Research();
    // XP2 declaration 0x2184fa0
    ~Research();
    // XP2 declaration 0x2185090
    bool Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x21871b0
    void InitializePostLoad();
    // XP2 declaration 0x2187200
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x2185920
    bool IsInitialized() const;
    // XP2 declaration 0x2185930
    void Uninitialize();
    // XP2 declaration 0x2186b40
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2186b50
    void OnResearchCompleted(GameCore::TechTypes completedTech);
    // XP2 declaration 0x2186d70
    GameCore::TechTypes GetCurrentResearch() const;
    // No separate body
    GameCore::TechTypes GetResearchTarget() const;
    // XP2 declaration 0x2186d90
    void SetResearchTarget(GameCore::TechTypes tech);
    // XP2 declaration 0x2186db0
    bool HasTech(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2186dd0
    GameCore::TechTypes GetBestResearchAgreementTech(GameCore::PlayerTypes partner) const;
    // No separate body
    const int * GetUnitResearchTimes() const;
    // XP2 declaration 0x2186f60
    int EstimatedTurnsToResearch(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2187000
    GameCore::FixedPoint TechValue(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2187060
    void IncreasePriority(GameCore::TechTypes tech, GameCore::FixedPoint amount);
    // XP2 declaration 0x1fe50b0
    bool HasAnalyzedTechTree() const;
    // XP2 declaration 0x2187040
    bool HasTechBoostFor(GameCore::TechTypes tech) const;
    // XP2 declaration 0x210ce40
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & EditFavoredTechs();
    // XP2 declaration 0x2187100
    void AddFavoredTech(GameCore::TechTypes tech, bool favored);
    // XP2 declaration 0x21d6250
    bool IsFavoredTech(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2185a70
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x2186670
    void DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x2189660
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetTechModifierAnalyzers() const;
    // XP2 declaration 0x21867e0
    void GetBestTechsToResearch(uint numTechs, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & techs, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const;
private:
    static const int NUM_TECH_CONTRACTS = 15;
    // XP2 declaration 0x21851b0
    void InitializeLists(const GameCore::Player::Instance * player);
    // XP2 declaration 0x2186110
    void QueueNextTech(GameCore::TechTypes completedTech);
    // XP2 declaration 0x2186aa0
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x2186f00
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x2186af0
    void AnalyzeMilitaryTech();
    // XP2 declaration 0x21866c0
    void UpdateTreeSearchInfo();
    // XP2 declaration 0x2186410
    void LogTechScores();
    // XP2 declaration 0x2185100
    void InitArchive();
    // XP2 declaration 0x2183e40
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2183d20
    void Write(Serialization::OStream & stream) const;
    static const uint AI_TECH_RESEARCH = 2757883973;
    FAutoArchiveClassContainer<GameCore::AI::Research> m_syncArchive;  // offset 0x0
    bool m_Initialized;  // offset 0x98
    GameCore::Player::Instance * m_pPlayer;  // offset 0xa0
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Research> m_priority;  // offset 0xa8
    GameCore::Message::Handle m_techAddedSignal;  // offset 0xc0
    GameCore::Message::Handle m_turnActivatedSignal;  // offset 0xd0
    GameCore::Message::Handle m_turnDeactivatedSignal;  // offset 0xe0
    GameCore::Message::Handle m_startNewTurnSignal;  // offset 0xf0
    GameCore::Message::Handle m_offTurnProcessingSignal;  // offset 0x100
    GameCore::Message::Handle m_receivedContractSignal;  // offset 0x110
    GameCore::Message::Handle m_getEfficiencySignal;  // offset 0x120
    FAutoVariable<bool, GameCore::AI::Research> m_doneOffTurn;  // offset 0x130
    GameCore::AI::TechAnalyzer m_treeAnalyzer;  // offset 0x148
    FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Research> m_managedContracts;  // offset 0x180
    FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research> m_boostManager;  // offset 0x1a8
    FAutoVariable<Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Research> m_treeAnalysis;  // offset 0x1f8
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Research> m_turnsToResearchUnit;  // offset 0x220
    FAutoVariable<GameCore::TechTypes, GameCore::AI::Research> m_researchTarget;  // offset 0x248
    FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research> m_favoredTechs;  // offset 0x260
    FAutoVariable<int, GameCore::AI::Research> m_turnsRemainingOnCurrentResearch;  // offset 0x290
    Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > m_techModifiers;  // offset 0x2a8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TechAnalyzer
namespace GameCore::AI {
class TechAnalyzer : public Platform::Job {
public:
    // XP2 declaration 0x218a5d0
    virtual ~TechAnalyzer();  // virtual slot 0
    // XP2 declaration 0x21849d0
    TechAnalyzer();
    // XP2 declaration 0x2184a00
    void Initialize(Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers);
    // XP2 declaration 0x2184a10
    virtual void Execute(const uint32 nThreadID);  // virtual slot 2
    // XP2 declaration 0x2191740
    void ResetTurn();
    // XP2 declaration 0x218a3f0
    void SetUpdated();
    // XP2 declaration 0x1fe7210
    bool IsUpdated() const;
private:
    Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> > * m_analyzers;  // offset 0x28
    bool m_isUpdated;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TechTreeAnalysis
namespace GameCore::AI {
class TechTreeAnalysis {
public:
    // XP2 declaration 0x218d860
    TechTreeAnalysis(const GameCore::AI::TechTreeAnalysis &);
    // XP2 declaration 0x2190b20
    GameCore::AI::TechTreeAnalysis & operator=(const GameCore::AI::TechTreeAnalysis &);
    // XP2 declaration 0x2184100
    TechTreeAnalysis();
    // XP2 declaration 0x2184170
    ~TechTreeAnalysis();
    // XP2 declaration 0x2184190
    void Initialize(GameCore::TechTypes tech, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21843a0
    void Reset();
    // XP2 declaration 0x21843d0
    void Evaluate();
    // XP2 declaration 0x218a000
    void Increase(GameCore::FixedPoint amount);
    // XP2 declaration 0x2184770
    void CalculateFullValue(const Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> > & techAnalysis, bool isFavored);
    // XP2 declaration 0x2189f60
    bool HasTech() const;
    // XP2 declaration 0x2189dc0
    bool HasBoost() const;
    // XP2 declaration 0x218a5f0
    bool IsLeaf() const;
    // XP2 declaration 0x2189d00
    GameCore::TechTypes GoalTech() const;
    // XP2 declaration 0x2189d70
    GameCore::TechTypes NextTech() const;
    // XP2 declaration 0x2189db0
    int GetNumTurns() const;
    // XP2 declaration 0x2189fb0
    int GetNumUnits() const;
    // XP2 declaration 0x2189fc0
    GameCore::UnitTypes GetUnit(int i) const;
    // XP2 declaration 0x2190b00
    GameCore::FixedPoint SoloValue() const;
    // XP2 declaration 0x2189d20
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2184070
    AutoVariableString toString() const;
private:
    static const int MAX_UNITS_PER_TECH = 3;
    static const int MAX_BUILDINGS_PER_TECH = 5;
    GameCore::TechTypes m_tech;  // offset 0x0
    GameCore::TechTypes m_nextTech;  // offset 0x4
    const GameCore::Player::Instance * m_player;  // offset 0x8
    static const int ALLOWED_DEPTH = 3;
    GameCore::FixedPoint m_value;  // offset 0x10
    GameCore::FixedPoint m_fullValue;  // offset 0x14
    bool m_hasTech;  // offset 0x18
    bool m_hasBoost;  // offset 0x19
    bool m_isLeaf;  // offset 0x1a
    bool m_isRepeatable;  // offset 0x1b
    int m_turnsToResearch;  // offset 0x1c
    Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1, 0> > m_units;  // offset 0x20
    Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1, 0> > m_buildings;  // offset 0x38
};
}
#endif // XP2 scaffold
