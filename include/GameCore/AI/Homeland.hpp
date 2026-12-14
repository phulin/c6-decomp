#pragma once

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "Types/Vector.hpp"
#include "GameCore/AI/MoveList.hpp"
#include "GameCore/AI/HomelandAiControlCallbacks.hpp"
#include "GameCore/AI/HomelandUnit.hpp"
#include "GameCore/Map/IInstance.hpp"
#include <span>
#include <vector>

namespace Simulation {
// The host may run several independent catalogs. Keep each set of resolved indices by value.
struct HomelandMoves {
    using MoveType = GameCore::AI::MoveType;
    MoveType attackCivilians{-1};
    MoveType explore{-1};
    MoveType endTurn{-1};
    MoveType firstTurnSettler{-1};
    MoveType greatPerson{-1};
    MoveType gatherGoodyHut{-1};
    MoveType missionaries{-1};
    MoveType plunderTrader{-1};
    MoveType promoteUnit{-1};
    MoveType religiousCombat{-1};
    MoveType religiousHeal{-1};
    MoveType rockband{-1};
    MoveType toSafety{-1};
    MoveType foundNationalPark{-1};
    MoveType wander{-1};
    MoveType attackSupportFormation{-1};
    MoveType builderOutsideRing{-1};
};
} // namespace Simulation

namespace GameCore::AI {

class Homeland {
    using OrderList = ::Types::Vector<HomelandUnit, ::Types::LinearAlloc::Default<1, 0>>;
    // XP2 declaration 0x2134880
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x2134910
    void Read(Serialization::IStream & stream);
public:
    Homeland();
    // Bind the existing controller and the result of the leader move query.
    void bindTurn(Player::Instance& player, unsigned controller, const Definition::AllowedMoveCollection& definitions,
                  std::span<const int> priorities);
    const MoveList& priorities() const { return m_prioritizedMoves.m_value; }
    const IdList& remainingUnits() const { return m_CurrentTurnUnits; }
    ~Homeland();
    // XP2 declaration 0x2134f20
    bool Initialize(GameCore::Player::Instance * pPlayer);
private:
    // XP2 declaration 0x21351c0
    void InitArchive();
public:
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
    void DoTurnEnd(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x2135460
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x21354c0
    bool IsInitialized() const;
    // XP2 declaration 0x21354d0
    void Uninitialize();
private:
    void EstablishPriorities();
    void RecruitUnits();
    void AssignMoves();
    // XP2 declaration 0x21358a0
    void PlotUnescortedCivilianAttackMoves();
    // XP2 declaration 0x2135c60
    void PlotExplorerMoves(bool hasBeenReleased);
    void PlotEndTurnMoves();
    // XP2 declaration 0x2136150
    void PlotFirstTurnSettlerMoves();
    // XP2 declaration 0x2136af0
    void PlotGreatPersonMoves();
    // XP2 declaration 0x2136de0
    void PlotGoodyHutMoves();
    // XP2 declaration 0x2137110
    void PlotMissionaryMoves();
    // XP2 declaration 0x21377e0
    void PlotPlunderTraderMoves();
    // XP2 declaration 0x2137b80
    void PlotPromotionMoves();
    // XP2 declaration 0x2138010
    void PlotReligiousCombatMoves();
    // XP2 declaration 0x21385c0
    void PlotReligiousHealMoves();
    // XP2 declaration 0x2138af0
    void PlotRockbandMoves();
    void PlotMoveToSafety();
    // XP2 declaration 0x21391d0
    void PlotFoundNationalPark();
    // XP2 declaration 0x21394e0
    void PlotWanderMoves();
    // XP2 declaration 0x2139860
    void PlotSupportFormationMoves();
    // XP2 declaration 0x2139dd0
    void PlotBuilderResourceGrab();
    void ExecuteCurrentMoves();
public:
    // XP2 declaration 0x213a5d0
    // DWARF: static GameCore::PlotCoord FindExplorationPoint(const GameCore::Unit::Instance * unit, uint moveFlags, const GameCore::Player::Instance & unitOwner, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> > & forbiddenLocations, bool isFirstExploreMove, GameCore::Interfaces::ILogFile1 * log);
    static GameCore::PlotCoord FindExplorationPoint(const GameCore::Unit::Instance * unit, unsigned int moveFlags, const GameCore::Player::Instance & unitOwner, std::vector<Simulation::PlotCoord> & forbiddenLocations, bool isFirstExploreMove, GameCore::Interfaces::ILogFile1 * log);
private:
    // XP2 declaration 0x213b490
    static bool IsValidExplorerEndTurnPlot(const GameCore::Unit::Instance * unit, const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x213b6e0
    static int ExpectedNumRevealedTiles(const GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes player, int baseVisibility, bool & hasGoodyHut, bool & hasRoad);
    // XP2 declaration 0x213b8a0
    static int ExpectedNumUnseenTiles(const GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes player, int baseVisibility);
    friend struct HomelandRegionTest;
    static const GameCore::Map::Plot::Instance * GetClosestUnrevealedPlotInRegions(const GameCore::PlotCoord & origin, const GameCore::IdList & regionIds, const GameCore::Unit::Instance * unit);
    // XP2 declaration 0x213bc10
    static const GameCore::Map::Plot::Instance * GetClosestUnrevealedPlotInArea(const GameCore::PlotCoord & origin, GameCore::IDType areaId, const GameCore::Unit::Instance * unit);
    // DWARF: void MoveToSafestPoint(GameCore::Unit::Instance * unit, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> > & usedSafeyPoints);
    using Locations = ::Types::Vector<PlotCoord, ::Types::LinearAlloc::Default<1, 0>>;
    void MoveToSafestPoint(Unit::Instance* unit, Locations& usedSafetyPoints);
    ::FAutoArchiveClassContainer<GameCore::AI::Homeland> m_syncArchive{*this, "AI::Homeland"};  // 0x0
    bool m_Initialized;  // 0x98
    GameCore::Player::Instance * m_pPlayer;  // 0xa0
    ::FAutoVariable<unsigned int, GameCore::AI::Homeland> m_controlId;  // 0xa8
    GameCore::AI::HomelandAiControlCallbacks m_callbacks{this};  // 0xc0
    ::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland> m_priority;  // 0xd0
    ::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland> m_additionalPriority;  // 0xe8
    GameCore::Message::Handle m_turnActivatedSignal;  // 0x100
    GameCore::Message::Handle m_turnSignal;  // 0x110
    GameCore::Message::Handle m_turnEndSignal;  // 0x120
    GameCore::IdList m_CurrentTurnUnits;  // 0x130
    OrderList m_currentMoves;  // 0x148
    FAutoVariable<MoveList, Homeland> m_prioritizedMoves;  // 0x160
    Simulation::HomelandMoves moveTypes_;
    static const unsigned int AI_TACTICAL_LOGGING = 2776734332U;
};

} // namespace GameCore::AI
