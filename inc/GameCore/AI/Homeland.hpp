#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class HomelandUnit; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/HomelandAiControlCallbacks.hpp"
#include "GameCore/AI/MoveList.hpp"
#include "GameCore/AgendaTypes.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI { class Homeland; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Homeland &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Homeland &);
}

namespace GameCore::AI {

class Homeland {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Homeland &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Homeland &);
    using OrderList = ::Types::Vector<GameCore::AI::HomelandUnit, ::Types::LinearAlloc::Default<1, 0> >;
    FAutoArchiveClassContainer<GameCore::AI::Homeland> m_syncArchive;
    bool m_Initialized;
    GameCore::Player::Instance * m_pPlayer;
    FAutoVariable<unsigned int, GameCore::AI::Homeland> m_controlId;
    GameCore::AI::HomelandAiControlCallbacks m_callbacks;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland> m_priority;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Homeland> m_additionalPriority;
    GameCore::Message::Handle m_turnActivatedSignal;
    GameCore::Message::Handle m_turnSignal;
    GameCore::Message::Handle m_turnEndSignal;
    GameCore::IdList m_CurrentTurnUnits;
    GameCore::AI::Homeland::OrderList m_currentMoves;
    FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Homeland> m_prioritizedMoves;
    static const uint AI_TACTICAL_LOGGING = 2776734332;
public:
    // XP2 declaration 0x2134c00
    Homeland();
    // XP2 declaration 0x2134ea0
    ~Homeland() = default;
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
    static GameCore::PlotCoord FindExplorationPoint(const GameCore::Unit::Instance * unit, uint moveFlags, const GameCore::Player::Instance & unitOwner, ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > & forbiddenLocations, bool isFirstExploreMove, GameCore::Interfaces::ILogFile1 * log);
private:
    // XP2 declaration 0x21351c0
    void InitArchive();
    // XP2 declaration 0x2134910
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2134880
    void Write(::Serialization::OStream & stream) const;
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
    void MoveToSafestPoint(GameCore::Unit::Instance * unit, ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > & usedSafeyPoints);
};

} // namespace GameCore::AI
