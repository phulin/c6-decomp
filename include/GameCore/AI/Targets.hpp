#pragma once

#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/TargetList.hpp"

namespace Simulation::Movement { struct Relations; }

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.hpp"

#include "GameCore/AI/ExplorationInfo.hpp"
#include <EASTL/map.h>
#include "GameCore/Map/IInstance.hpp"
#include <vector>

namespace GameCore {
template<class T>
using TargetTypeIndexList = IndexList<T, Definition::TargetTypeCollection, &Definitions::GetTargetTypeDefinitions>;
} // namespace GameCore

namespace GameCore::AI {

class Targets {
    using PrioritizeUnitsFcn = void (Targets::*)();
public:
    using const_iterator = TargetList::const_iterator;

    const Definition::TargetTypeCollection* targetTypes{};
    const Simulation::Movement::Relations* relations{};
    const GameCore::AI::TargetList & GetTargetList() const;
    // XP2 declaration 0x213c9c0
    int GetReleaseTurn() const;
    // XP2 declaration 0x213cc70
    // DWARF: GameCore::AI::Targets::const_iterator begin() const;
    const_iterator begin() const;
    // XP2 declaration 0x213cc80
    // DWARF: GameCore::AI::Targets::const_iterator end() const;
    const_iterator end() const;
    // XP2 declaration 0x213ce60
    static const char * TargetName(const GameCore::AI::AiTargetType & type);
    // DWARF: const Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> > & GetOperationStartPoints() const;
    const std::vector<Simulation::PlotCoord> & GetOperationStartPoints() const;
private:
    // XP2 declaration 0x21a7c00
    void PrioritizeUnitsNearCamps();
    // XP2 declaration 0x21a7d80
    void PrioritizeUnitsNearMyCities();
    // XP2 declaration 0x21a7f20
    void InitializeSignals();
    // XP2 declaration 0x21a8570
    void InitArchive();
public:
    Targets();
    ~Targets();
    // XP2 declaration 0x21a8e60
    bool Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x21a8f80
    bool IsInitialized() const;
    // XP2 declaration 0x21a8f90
    void Uninitialize();
    // XP2 declaration 0x21a9150
    void InitializePostLoad();
    // XP2 declaration 0x21a9160
    void CollectTargets();
    const GameCore::AI::CivKnowledge & GetKnowledgeBase() const;
private:
    // XP2 declaration 0x21aa8b0
    void PrioritizeCivilianEscorts();
public:
    void UpdateKnowledgeBase(GameCore::AI::Control::ControlPriority priority, GameCore::Player::Instance& player, Simulation::DistrictConstruction::World& sites, const Simulation::CityRangeAttack::DistrictStrength& strength);
    // XP2 declaration 0x21aaeb0
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x21aaf20
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
private:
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
public:
    GameCore::AI::CivKnowledge & EditKnowledgeBase();
    // XP2 declaration 0x21ab700
    float GetRegionPercentRevealed(GameCore::IDType regionId) const;
    // XP2 declaration 0x21ab790
    float GetAreaPercentRevealed(GameCore::IDType areaId) const;
    // XP2 declaration 0x21ab820
    int NumNotVisibleTiles() const;
    // XP2 declaration 0x21ab8b0
    int NumUnrevealedTiles() const;
private:
    static const int ESTIMATE_NUMBER_TARGETS = 25;
    ::FAutoArchiveClassContainer<GameCore::AI::Targets> m_syncArchive{*this, "AI::Targets"};  // 0x0
    bool m_Initialized{};  // 0x98
    GameCore::Player::Instance * m_player{};  // 0xa0
    PrioritizeUnitsFcn m_prioritizeUnits;  // 0xa8
    GameCore::TargetTypeIndexList<bool> m_desiredTargets;  // 0xb8
    ::FAutoVariable<int, GameCore::AI::Targets> m_releaseTurn;  // 0xd8
    ::FAutoVariable<bool, GameCore::AI::Targets> m_newWarStarted;  // 0xf0
    ::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Targets> m_priority;  // 0x108
    GameCore::Message::Handle m_turnActivatedSignal;  // 0x120
    GameCore::Message::Handle m_turnDeactivatedSignal;  // 0x130
    GameCore::Message::Handle m_plotVisibilitySignal;  // 0x140
    GameCore::Message::Handle m_cityDestroyedSignal;  // 0x150
    GameCore::Message::Handle m_playerDestroyedSignal;  // 0x160
    GameCore::Message::Handle m_playerMetSignal;  // 0x170
    GameCore::Message::Handle m_unitCapturedSignal;  // 0x180
    GameCore::Message::Handle m_unitKilledSignal;  // 0x190
    GameCore::Message::Handle m_unitCreatedSignal;  // 0x1a0
    GameCore::Message::Handle m_unitDamagedBySignal;  // 0x1b0
    GameCore::Message::Handle m_warStartedSignal;  // 0x1c0
    GameCore::Message::Handle m_playerIntroducedSignal;  // 0x1d0
    eastl::map<unsigned int, GameCore::AI::ExplorationInfo> m_mapVisibility;  // 0x1e0
    eastl::map<unsigned int, GameCore::AI::ExplorationInfo> m_mapAreaVisibility;  // 0x210
    TargetList m_targets;  // 0x240
    CivKnowledge m_knowledgeBase;  // 0x270
    std::vector<Simulation::PlotCoord> m_operationStartPoints;  // 0x9a0
};

} // namespace GameCore::AI
