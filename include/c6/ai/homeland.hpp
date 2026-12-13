#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::Homeland
namespace GameCore::AI {
class Homeland {
public:
    // XP2 declaration 0x2134c00
    Homeland();
    // XP2 declaration 0x2134ea0
    ~Homeland();
    // XP2 declaration 0x2134f20
    bool Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2135460
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x21354c0
    bool IsInitialized() const;
    // XP2 declaration 0x21354d0
    void Uninitialize();
    // XP2 declaration 0x2135230
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x2135330
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x2135390
    void DoTurnEnd(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x213a5d0
    static GameCore::PlotCoord FindExplorationPoint(const GameCore::Unit::Instance * unit, uint moveFlags, const GameCore::Player::Instance & unitOwner, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> > & forbiddenLocations, bool isFirstExploreMove, GameCore::Interfaces::ILogFile1 * log);
private:
    using OrderList = Types::Vector<GameCore::AI::HomelandUnit, Types::LinearAlloc::Default<1, 0> >;
    // XP2 declaration 0x21351c0
    void InitArchive();
    // XP2 declaration 0x2134910
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2134880
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x21355c0
    void RecruitUnits();
    // XP2 declaration 0x21355a0
    void EstablishPriorities();
    // XP2 declaration 0x2135640
    void AssignMoves();
    // XP2 declaration 0x2139dd0
    void PlotBuilderResourceGrab();
    // XP2 declaration 0x2135f40
    void PlotEndTurnMoves();
    // XP2 declaration 0x2135c60
    void PlotExplorerMoves(bool hasBeenReleased);
    // XP2 declaration 0x2136150
    void PlotFirstTurnSettlerMoves();
    // XP2 declaration 0x21391d0
    void PlotFoundNationalPark();
    // XP2 declaration 0x2136de0
    void PlotGoodyHutMoves();
    // XP2 declaration 0x2136af0
    void PlotGreatPersonMoves();
    // XP2 declaration 0x2137110
    void PlotMissionaryMoves();
    // XP2 declaration 0x2138f60
    void PlotMoveToSafety();
    // XP2 declaration 0x21377e0
    void PlotPlunderTraderMoves();
    // XP2 declaration 0x2137b80
    void PlotPromotionMoves();
    // XP2 declaration 0x2138010
    void PlotReligiousCombatMoves();
    // XP2 declaration 0x21385c0
    void PlotReligiousHealMoves();
    // XP2 declaration 0x2139860
    void PlotSupportFormationMoves();
    // XP2 declaration 0x2138af0
    void PlotRockbandMoves();
    // XP2 declaration 0x21358a0
    void PlotUnescortedCivilianAttackMoves();
    // XP2 declaration 0x21394e0
    void PlotWanderMoves();
    // XP2 declaration 0x213a3a0
    void ExecuteCurrentMoves();
    // XP2 declaration 0x213b490
    static bool IsValidExplorerEndTurnPlot(const GameCore::Unit::Instance * unit, const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x213b6e0
    static int ExpectedNumRevealedTiles(const GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes player, int baseVisibility, bool & hasGoodyHut, bool & hasRoad);
    // XP2 declaration 0x213b8a0
    static int ExpectedNumUnseenTiles(const GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes player, int baseVisibility);
    // XP2 declaration 0x213b9f0
    static const GameCore::Map::Plot::Instance * GetClosestUnrevealedPlotInRegions(const GameCore::PlotCoord & origin, const GameCore::IdList & regionIds, const GameCore::Unit::Instance * unit);
    // XP2 declaration 0x213bc10
    static const GameCore::Map::Plot::Instance * GetClosestUnrevealedPlotInArea(const GameCore::PlotCoord & origin, GameCore::IDType areaId, const GameCore::Unit::Instance * unit);
    // XP2 declaration 0x213be90
    void MoveToSafestPoint(GameCore::Unit::Instance * unit, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> > & usedSafeyPoints);
    FAutoArchiveClassContainer<GameCore::AI::Homeland> m_syncArchive;  // offset 0x0
    bool m_Initialized;  // offset 0x98
    GameCore::Player::Instance * m_pPlayer;  // offset 0xa0
    FAutoVariable<unsigned int, GameCore::AI::Homeland> m_controlId;  // offset 0xa8
    GameCore::AI::HomelandAiControlCallbacks m_callbacks;  // offset 0xc0
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland> m_priority;  // offset 0xd0
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland> m_additionalPriority;  // offset 0xe8
    GameCore::Message::Handle m_turnActivatedSignal;  // offset 0x100
    GameCore::Message::Handle m_turnSignal;  // offset 0x110
    GameCore::Message::Handle m_turnEndSignal;  // offset 0x120
    GameCore::IdList m_CurrentTurnUnits;  // offset 0x130
    GameCore::AI::Homeland::OrderList m_currentMoves;  // offset 0x148
    FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Homeland> m_prioritizedMoves;  // offset 0x160
    static const uint AI_TACTICAL_LOGGING = 2776734332;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::HomelandAiControlCallbacks
namespace GameCore::AI {
class HomelandAiControlCallbacks : public GameCore::AI::Control::Callbacks {
public:
    // XP2 declaration 0x2134bd0
    HomelandAiControlCallbacks(GameCore::AI::Homeland * ai);
private:
    GameCore::AI::Homeland * m_parent;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::HomelandAiRecruiter
namespace GameCore::AI {
class HomelandAiRecruiter : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x213c9a0
    HomelandAiRecruiter();
    // XP2 declaration 0x213d510
    virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);  // virtual slot 0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::HomelandUnit
namespace GameCore::AI {
class HomelandUnit {
public:
    // XP2 declaration 0x213cc50
    ~HomelandUnit();
    // XP2 declaration 0x2140210
    HomelandUnit(const GameCore::AI::HomelandUnit &);
    // XP2 declaration 0x21402d0
    HomelandUnit(GameCore::AI::HomelandUnit &&);
    // XP2 declaration 0x2134b80
    HomelandUnit();
    // No separate body
    bool operator<(const GameCore::AI::HomelandUnit &) const;
    // XP2 declaration 0x213ca30
    void SetID(uint id);
    // XP2 declaration 0x213d0f0
    int GetID() const;
    // No separate body
    void SetMovesToTarget(int);
    // No separate body
    int GetMovesToTarget() const;
    // XP2 declaration 0x213ca40
    void SetMarkComplete(bool mark);
    // XP2 declaration 0x213d110
    bool MarkComplete() const;
    // XP2 declaration 0x213cd00
    void SetUnitCommand(const GameCore::Unit::Commands::Request & request);
    // XP2 declaration 0x213d1b0
    const GameCore::Unit::Commands::Request & GetUnitCommand() const;
    // XP2 declaration 0x213ca50
    void SetUnitOrder(const GameCore::Unit::Operations::Request & request);
    // XP2 declaration 0x213d100
    const GameCore::Unit::Operations::Request & GetUnitOrder() const;
private:
    uint m_id;  // offset 0x0
    int m_movesToTarget;  // offset 0x4
    bool m_markComplete;  // offset 0x8
    GameCore::Unit::Commands::Request m_command;  // offset 0x10
    GameCore::Unit::Operations::Request m_order;  // offset 0x30
};
}
#endif // XP2 scaffold
