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
#include <memory>
#include <span>
#include <vector>

namespace Simulation {
template<class Receiver> struct UnitAiTurns;
} // namespace Simulation

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::Homeland&);
IStream& operator>>(IStream&, GameCore::AI::Homeland&);
} // namespace Serialization

namespace GameCore::AI {

class Homeland {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const Homeland&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Homeland&);
    using OrderList = ::Types::Vector<HomelandUnit, ::Types::LinearAlloc::Default<1, 0>>;
    void Write(Serialization::OStream & stream) const;
    void Read(Serialization::IStream & stream);
public:
    Homeland();
    // Bind the existing controller and the result of the leader move query.
    void bindTurn(Player::Instance& player, unsigned controller, std::span<const int> priorities);
    const MoveList& priorities() const;
    const IdList& remainingUnits() const;
    ~Homeland();
    bool Initialize(GameCore::Player::Instance * pPlayer);
private:
    void InitArchive();
public:
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
    void DoTurnEnd(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x2135460
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    bool boundTo(const Player::Instance& player) const;
    bool IsInitialized() const;
    void Uninitialize();
private:
    void EstablishPriorities();
    void RecruitUnits();
    void AssignMoves();
    // XP2 declaration 0x21358a0
    void PlotUnescortedCivilianAttackMoves();
    void PlotExplorerMoves(bool hasBeenReleased);
    void PlotEndTurnMoves();
    void PlotFirstTurnSettlerMoves();
    // XP2 declaration 0x2136af0
    void PlotGreatPersonMoves();
    // XP2 declaration 0x2136de0
    void PlotGoodyHutMoves();
    // XP2 declaration 0x2137110
    void PlotMissionaryMoves();
    void PlotPlunderTraderMoves();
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
    void PlotBuilderResourceGrab();
    void ExecuteCurrentMoves();
public:
    using Locations = ::Types::Vector<PlotCoord, ::Types::LinearAlloc::Default<1, 0>>;
    // DWARF: static GameCore::PlotCoord FindExplorationPoint(const GameCore::Unit::Instance * unit, uint moveFlags, const GameCore::Player::Instance & unitOwner, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> > & forbiddenLocations, bool isFirstExploreMove, GameCore::Interfaces::ILogFile1 * log);
    static GameCore::PlotCoord FindExplorationPoint(const GameCore::Unit::Instance * unit, unsigned int moveFlags, const GameCore::Player::Instance & unitOwner, Locations & forbiddenLocations, bool isFirstExploreMove, GameCore::Interfaces::ILogFile1 * log);
private:
    static bool IsValidExplorerEndTurnPlot(const GameCore::Unit::Instance * unit, const GameCore::Map::Plot::Instance * plot);
    static int ExpectedNumRevealedTiles(const GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes player, int baseVisibility, bool & hasGoodyHut, bool & hasRoad);
    static int ExpectedNumUnseenTiles(const GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes player, int baseVisibility);
    friend struct HomelandRegionTest;
    friend struct HomelandExplorerTest;
    static const GameCore::Map::Plot::Instance * GetClosestUnrevealedPlotInRegions(const GameCore::PlotCoord & origin, const GameCore::IdList & regionIds, const GameCore::Unit::Instance * unit);
    static const GameCore::Map::Plot::Instance * GetClosestUnrevealedPlotInArea(const GameCore::PlotCoord & origin, GameCore::IDType areaId, const GameCore::Unit::Instance * unit);
    // DWARF: void MoveToSafestPoint(GameCore::Unit::Instance * unit, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> > & usedSafeyPoints);
    void MoveToSafestPoint(Unit::Instance* unit, Locations& usedSafetyPoints);
    ::FAutoArchiveClassContainer<GameCore::AI::Homeland> m_syncArchive{*this, "AI::Homeland"};  // 0x0
    bool m_Initialized;  // 0x98
    GameCore::Player::Instance * m_pPlayer;  // 0xa0
    ::FAutoVariable<unsigned int, GameCore::AI::Homeland> m_controlId;  // 0xa8
    GameCore::AI::HomelandAiControlCallbacks m_callbacks{this};  // 0xc0
    ::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland> m_priority;  // 0xd0
    ::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland> m_additionalPriority;  // 0xe8
    std::unique_ptr<Simulation::UnitAiTurns<Homeland>> turns_;
    GameCore::Message::Handle m_turnActivatedSignal;  // 0x100
    GameCore::Message::Handle m_turnSignal;  // 0x110
    GameCore::Message::Handle m_turnEndSignal;  // 0x120
    GameCore::IdList m_CurrentTurnUnits;  // 0x130
    OrderList m_currentMoves;  // 0x148
    FAutoVariable<MoveList, Homeland> m_prioritizedMoves;  // 0x160
    static const unsigned int AI_TACTICAL_LOGGING = 2776734332U;
};

} // namespace GameCore::AI
