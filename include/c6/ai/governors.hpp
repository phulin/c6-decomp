#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GovernorAnalysis
namespace GameCore::AI {
class GovernorAnalysis {
public:
    // XP2 declaration 0x211c280
    ~GovernorAnalysis();
    // XP2 declaration 0x211c6f0
    GameCore::AI::GovernorAnalysis & operator=(GameCore::AI::GovernorAnalysis &&);
    // XP2 declaration 0x211c8e0
    GovernorAnalysis(GameCore::AI::GovernorAnalysis &&);
    // XP2 declaration 0x211def0
    GameCore::AI::GovernorAnalysis & operator=(const GameCore::AI::GovernorAnalysis &);
    // XP2 declaration 0x211df30
    GovernorAnalysis(const GameCore::AI::GovernorAnalysis &);
    // XP2 declaration 0x2116270
    GovernorAnalysis();
    // XP2 declaration 0x21162c0
    void Initialize(GameCore::GovernorTypes governor, const GameCore::Player::Instance * player);
    // XP2 declaration 0x21162e0
    void Evaluate();
    // XP2 declaration 0x21167b0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2116850
    GameCore::FixedPoint Value(GameCore::Player::CityID cityId) const;
    // XP2 declaration 0x2116130
    AutoVariableString toString() const;
private:
    const GameCore::Player::Instance * m_player;  // offset 0x0
    GameCore::GovernorTypes m_governor;  // offset 0x8
    Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1, 0> > m_cityIds;  // offset 0x10
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > m_values;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GovernorAnalyzer
namespace GameCore::AI {
class GovernorAnalyzer : public Platform::Job {
public:
    // XP2 declaration 0x2119530
    virtual ~GovernorAnalyzer();  // virtual slot 0
    // XP2 declaration 0x2116ad0
    GovernorAnalyzer();
    // XP2 declaration 0x2116b00
    void Initialize(GameCore::GovernorIndexList<GameCore::AI::GovernorAnalysis> & analyzers, GameCore::GovernorPromotionIndexList<GameCore::AI::GovernorPromotionAnalysis> & promotionAnalyzers, bool canUseGovs);
    // XP2 declaration 0x2116b10
    virtual void Execute(const uint32 nThreadID);  // virtual slot 2
    // XP2 declaration 0x211dd70
    void ResetTurn();
    // No separate body
    bool IsUpdated() const;
private:
    GameCore::GovernorIndexList<GameCore::AI::GovernorAnalysis> * m_analyses;  // offset 0x28
    GameCore::GovernorPromotionIndexList<GameCore::AI::GovernorPromotionAnalysis> * m_promotionAnalyses;  // offset 0x30
    bool m_canUseGovernors;  // offset 0x38
    bool m_isUpdated;  // offset 0x39
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GovernorPromotionAnalysis
namespace GameCore::AI {
class GovernorPromotionAnalysis {
public:
    // XP2 declaration 0x211a090
    GameCore::AI::GovernorPromotionAnalysis & operator=(GameCore::AI::GovernorPromotionAnalysis &&);
    // XP2 declaration 0x211a0d0
    ~GovernorPromotionAnalysis();
    // XP2 declaration 0x211a520
    GovernorPromotionAnalysis(GameCore::AI::GovernorPromotionAnalysis &&);
    // XP2 declaration 0x211a690
    GameCore::AI::GovernorPromotionAnalysis & operator=(const GameCore::AI::GovernorPromotionAnalysis &);
    // XP2 declaration 0x211a6d0
    GovernorPromotionAnalysis(const GameCore::AI::GovernorPromotionAnalysis &);
    // XP2 declaration 0x21168f0
    GovernorPromotionAnalysis();
    // XP2 declaration 0x2116940
    void Initialize(GameCore::GovernorPromotionTypes promotion, const GameCore::Player::Instance * player);
    // XP2 declaration 0x21169f0
    void Evaluate();
    // XP2 declaration 0x2119370
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2118030
    bool HasGovernor(GameCore::GovernorTypes eGovernor) const;
    // XP2 declaration 0x2116210
    AutoVariableString toString() const;
private:
    const GameCore::Player::Instance * m_player;  // offset 0x0
    GameCore::GovernorPromotionTypes m_promotion;  // offset 0x8
    eastl::vector<GameCore::GovernorTypes, eastl::allocator> m_forGovernors;  // offset 0x10
    GameCore::FixedPoint m_value;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Governors
namespace GameCore::AI {
class Governors : public GameCore::AI::PlayerComponent {
public:
    // XP2 declaration 0x2116bb0
    static const GameCore::AI::Governors & Get(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2116be0
    static const GameCore::AI::Governors & Get(const GameCore::Player::IInstance * pkPlayer);
    // XP2 declaration 0x2116c00
    static const GameCore::AI::Governors & Get(const GameCore::Player::IInstance & kPlayer);
    // XP2 declaration 0x2116c20
    static GameCore::AI::Governors & Edit(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2116c50
    static GameCore::AI::Governors & Edit(GameCore::Player::IInstance * pkPlayer);
    // XP2 declaration 0x2116c70
    static GameCore::AI::Governors & Edit(GameCore::Player::IInstance & kPlayer);
protected:
    static uint ms_uiComponentIndex;
public:
    // XP2 declaration 0x2116c90
    static void Register(const char * pszComponentID, GameCore::Player::CreateAIComponentFunc kFunc);
    // XP2 declaration 0x2116d00
    static GameCore::AI::Governors * Create();
    // XP2 declaration 0x2116d70
    Governors();
    // XP2 declaration 0x2116fb0
    // XP2 declaration 0x2117040
    virtual ~Governors();  // virtual slot 0
    // No separate body
    Governors(const GameCore::AI::Governors &);
    // No separate body
    GameCore::AI::Governors & operator=(const GameCore::AI::Governors &);
    // XP2 declaration 0x2117060
    virtual void Initialize(GameCore::Player::IInstance * player);  // virtual slot 2
    // XP2 declaration 0x21170b0
    virtual void Uninitialize();  // virtual slot 3
    // XP2 declaration 0x2117120
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x2117eb0
    GameCore::FixedPoint BestGovernorValue() const;
private:
    static const uint AI_GOVERNOR_LOGGING = 3225979038;
    // XP2 declaration 0x2115d40
    void InitArchive();
    // XP2 declaration 0x2115e10
    void InitializeLists();
    // XP2 declaration 0x2117660
    void LogGovernorAnalysis() const;
    // XP2 declaration 0x2118080
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x2118170
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x21178e0
    void DoKnapsackAssignments();
    FAutoArchiveClassContainer<GameCore::AI::Governors> m_syncArchive;  // offset 0x8
    GameCore::ParentPtr<GameCore::Player::Instance> m_player;  // offset 0xa0
    GameCore::Message::Handle m_offTurnSignal;  // offset 0xa8
    GameCore::Message::Handle m_receivedContractSignal;  // offset 0xb8
    GameCore::Message::Handle m_startTurnSignal;  // offset 0xc8
    GameCore::AI::GovernorAnalyzer m_governorAnalyzer;  // offset 0xd8
    FAutoVariable<bool, GameCore::AI::Governors> m_doneOffTurn;  // offset 0x118
    FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>, GameCore::AI::Governors> m_governorAnalyzers;  // offset 0x130
    FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>, GameCore::AI::Governors> m_governorPromotionAnalyzers;  // offset 0x198
};
}
#endif // XP2 scaffold
