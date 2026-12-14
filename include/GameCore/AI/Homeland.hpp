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
#include <vector>

namespace GameCore::AI {

class Homeland {
    using OrderList = ::Types::Vector<HomelandUnit, ::Types::LinearAlloc::Default<1, 0>>;
    // XP2 declaration 0x2134880
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x2134910
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x2134c00
    Homeland();
    // XP2 declaration 0x2134ea0
    ~Homeland();
    // XP2 declaration 0x2134f20
    bool Initialize(GameCore::Player::Instance * pPlayer);
private:
    // XP2 declaration 0x21351c0
    void InitArchive();
public:
    // XP2 declaration 0x2135230
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x2135330
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x2135390
    void DoTurnEnd(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x2135460
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x21354c0
    bool IsInitialized() const;
    // XP2 declaration 0x21354d0
    void Uninitialize();
private:
    // XP2 declaration 0x21355a0
    void EstablishPriorities();
    // XP2 declaration 0x21355c0
    void RecruitUnits();
    // XP2 declaration 0x2135640
    void AssignMoves();
    // XP2 declaration 0x21358a0
    void PlotUnescortedCivilianAttackMoves();
    // XP2 declaration 0x2135c60
    void PlotExplorerMoves(bool hasBeenReleased);
    // XP2 declaration 0x2135f40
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
    // XP2 declaration 0x2138f60
    void PlotMoveToSafety();
    // XP2 declaration 0x21391d0
    void PlotFoundNationalPark();
    // XP2 declaration 0x21394e0
    void PlotWanderMoves();
    // XP2 declaration 0x2139860
    void PlotSupportFormationMoves();
    // XP2 declaration 0x2139dd0
    void PlotBuilderResourceGrab();
    // XP2 declaration 0x213a3a0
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
    // XP2 declaration 0x213b9f0
    static const GameCore::Map::Plot::Instance * GetClosestUnrevealedPlotInRegions(const GameCore::PlotCoord & origin, const GameCore::IdList & regionIds, const GameCore::Unit::Instance * unit);
    // XP2 declaration 0x213bc10
    static const GameCore::Map::Plot::Instance * GetClosestUnrevealedPlotInArea(const GameCore::PlotCoord & origin, GameCore::IDType areaId, const GameCore::Unit::Instance * unit);
    // XP2 declaration 0x213be90
    // DWARF: void MoveToSafestPoint(GameCore::Unit::Instance * unit, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> > & usedSafeyPoints);
    void MoveToSafestPoint(GameCore::Unit::Instance * unit, std::vector<Simulation::PlotCoord> & usedSafeyPoints);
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
    static const unsigned int AI_TACTICAL_LOGGING = 2776734332U;
};

} // namespace GameCore::AI
