#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AiTarget
namespace GameCore::AI {
struct AiTarget {
public:
    // XP2 declaration 0x20e2ed0
    AiTarget(const GameCore::AI::AiTarget &);
    // XP2 declaration 0x20e30d0
    AiTarget(GameCore::AI::AiTarget &&);
    // XP2 declaration 0x21a86f0
    AiTarget();
    GameCore::AI::AiTargetType TargetType;  // offset 0x0
    GameCore::PlotCoord Location;  // offset 0x4
    GameCore::Player::ComponentID TargetId;  // offset 0x10
    int TargetRange;  // offset 0x18
    int TargetPriority;  // offset 0x1c
    bool RefreshLocation;  // offset 0x20
    bool RefreshPriority;  // offset 0x21
    bool IsCurrentlyVisible;  // offset 0x22
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ExplorationInfo
namespace GameCore::AI {
struct ExplorationInfo {
public:
    uint NumCells;  // offset 0x0
    uint CellsRevealed;  // offset 0x4
    uint CellsVisible;  // offset 0x8
    // XP2 declaration 0x21ac7e0
    ExplorationInfo(uint cells);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TargetList
namespace GameCore::AI {
class TargetList {
public:
    // XP2 declaration 0x21a8c80
    TargetList();
    // XP2 declaration 0x21a8ce0
    TargetList(GameCore::AI::TargetList && rhs);
    // XP2 declaration 0x21a8d30
    GameCore::AI::TargetList & operator=(GameCore::AI::TargetList && rhs);
    // No separate body
    TargetList(const GameCore::AI::TargetList &);
    // XP2 declaration 0x21ad8c0
    GameCore::AI::TargetList & operator=(const GameCore::AI::TargetList & rhs);
    // XP2 declaration 0x21a8ca0
    // XP2 declaration 0x21a8cc0
    virtual ~TargetList();  // virtual slot 0
private:
    using AiTargets = Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1, 0> >;
    using iterator = Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1, 0> >::const_iterator;
public:
    // XP2 declaration 0x21acb30
    GameCore::AI::TargetList::iterator begin();
    // XP2 declaration 0x20e2eb0
    GameCore::AI::TargetList::const_iterator begin() const;
    // XP2 declaration 0x21acb40
    GameCore::AI::TargetList::iterator end();
    // XP2 declaration 0x20e2ec0
    GameCore::AI::TargetList::const_iterator end() const;
    // XP2 declaration 0x20def50
    unsigned int size() const;
    // XP2 declaration 0x21ac5f0
    void reserve(uint elements);
    // XP2 declaration 0x21ac690
    void clear();
    // XP2 declaration 0x21ac990
    void push_back(GameCore::AI::AiTarget & target);
    // No separate body
    void push_back(GameCore::AI::AiTarget &&);
    // XP2 declaration 0x26f4a90
    const GameCore::AI::AiTarget & operator[](unsigned int i) const;
    // XP2 declaration 0x21a8680
    AutoVariableString toString() const;
private:
    GameCore::AI::TargetList::AiTargets m_targets;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Targets
namespace GameCore::AI {
class Targets {
public:
    // XP2 declaration 0x21a8720
    Targets();
    // XP2 declaration 0x21a8d50
    ~Targets();
    // XP2 declaration 0x21a8e60
    bool Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x21a8f80
    bool IsInitialized() const;
    // XP2 declaration 0x21a8f90
    void Uninitialize();
    // XP2 declaration 0x21a9150
    void InitializePostLoad();
    // XP2 declaration 0x213c9c0
    int GetReleaseTurn() const;
    // XP2 declaration 0x21ab6f0
    GameCore::AI::CivKnowledge & EditKnowledgeBase();
    // XP2 declaration 0x21aa8a0
    const GameCore::AI::CivKnowledge & GetKnowledgeBase() const;
    // XP2 declaration 0x21ab700
    float GetRegionPercentRevealed(GameCore::IDType regionId) const;
    // XP2 declaration 0x21ab790
    float GetAreaPercentRevealed(GameCore::IDType areaId) const;
    // XP2 declaration 0x21ab820
    int NumNotVisibleTiles() const;
    // XP2 declaration 0x21ab8b0
    int NumUnrevealedTiles() const;
    // XP2 declaration 0x21a9160
    void CollectTargets();
    // XP2 declaration 0x21aa9b0
    void UpdateKnowledgeBase(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x21aaeb0
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x21aaf20
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x2171630
    const Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> > & GetOperationStartPoints() const;
    // XP2 declaration 0x20def40
    const GameCore::AI::TargetList & GetTargetList() const;
private:
    using const_iterator = GameCore::AI::TargetList::const_iterator;
public:
    // XP2 declaration 0x213cc70
    GameCore::AI::Targets::const_iterator begin() const;
    // XP2 declaration 0x213cc80
    GameCore::AI::Targets::const_iterator end() const;
    // XP2 declaration 0x213ce60
    static const char * TargetName(const GameCore::AI::AiTargetType & type);
private:
    // No separate body
    Targets(const GameCore::AI::Targets &);
    // No separate body
    GameCore::AI::Targets & operator=(const GameCore::AI::Targets &);
    using PrioritizeUnitsFcn = void (GameCore::AI::Targets::*)();
    static const int ESTIMATE_NUMBER_TARGETS = 25;
    // XP2 declaration 0x21aaf90
    void CityDestroyed(GameCore::City::Instance * city);
    // XP2 declaration 0x21ab060
    void UnitCaptured(GameCore::AI::AiEvent aiEvent, GameCore::AI::GameModifierAnalysis * trigger);
    // XP2 declaration 0x21ab1a0
    void UnitKilled(const GameCore::Combat::Results & results);
    // XP2 declaration 0x21ab510
    void UnitCreated(GameCore::Unit::Instance * unit, GameCore::IDType cityId);
    // XP2 declaration 0x21ab5a0
    void WarStarted(GameCore::Player::Instance * a, GameCore::Player::Instance * b, GameCore::WarTypes war, bool bIsJointWar);
    // XP2 declaration 0x21ab630
    void RevealedPlot(const GameCore::Unit::Instance * unit, const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x21ab6b0
    void PlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason);
    // XP2 declaration 0x21aa8b0
    void PrioritizeCivilianEscorts();
    // XP2 declaration 0x21a7d80
    void PrioritizeUnitsNearMyCities();
    // XP2 declaration 0x21a7c00
    void PrioritizeUnitsNearCamps();
    // XP2 declaration 0x21a8570
    void InitArchive();
    // XP2 declaration 0x21a7f20
    void InitializeSignals();
    FAutoArchiveClassContainer<GameCore::AI::Targets> m_syncArchive;  // offset 0x0
    bool m_Initialized;  // offset 0x98
    GameCore::Player::Instance * m_player;  // offset 0xa0
    GameCore::AI::Targets::PrioritizeUnitsFcn m_prioritizeUnits;  // offset 0xa8
    GameCore::TargetTypeIndexList<bool> m_desiredTargets;  // offset 0xb8
    FAutoVariable<int, GameCore::AI::Targets> m_releaseTurn;  // offset 0xd8
    FAutoVariable<bool, GameCore::AI::Targets> m_newWarStarted;  // offset 0xf0
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Targets> m_priority;  // offset 0x108
    GameCore::Message::Handle m_turnActivatedSignal;  // offset 0x120
    GameCore::Message::Handle m_turnDeactivatedSignal;  // offset 0x130
    GameCore::Message::Handle m_plotVisibilitySignal;  // offset 0x140
    GameCore::Message::Handle m_cityDestroyedSignal;  // offset 0x150
    GameCore::Message::Handle m_playerDestroyedSignal;  // offset 0x160
    GameCore::Message::Handle m_playerMetSignal;  // offset 0x170
    GameCore::Message::Handle m_unitCapturedSignal;  // offset 0x180
    GameCore::Message::Handle m_unitKilledSignal;  // offset 0x190
    GameCore::Message::Handle m_unitCreatedSignal;  // offset 0x1a0
    GameCore::Message::Handle m_unitDamagedBySignal;  // offset 0x1b0
    GameCore::Message::Handle m_warStartedSignal;  // offset 0x1c0
    GameCore::Message::Handle m_playerIntroducedSignal;  // offset 0x1d0
    eastl::map<unsigned int, GameCore::AI::ExplorationInfo, eastl::less<unsigned int>, eastl::allocator> m_mapVisibility;  // offset 0x1e0
    eastl::map<unsigned int, GameCore::AI::ExplorationInfo, eastl::less<unsigned int>, eastl::allocator> m_mapAreaVisibility;  // offset 0x210
    FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets> m_targets;  // offset 0x240
    FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets> m_knowledgeBase;  // offset 0x270
    FAutoVariable<Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Targets> m_operationStartPoints;  // offset 0x9a0
};
}
#endif // XP2 scaffold
