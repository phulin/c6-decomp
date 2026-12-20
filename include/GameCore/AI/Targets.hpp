#pragma once

#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/TargetList.hpp"

namespace Simulation::Movement { struct Relations; }

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "Serialization/TargetsStream.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.hpp"

#include "GameCore/AI/ExplorationInfo.hpp"
#include <EASTL/map.h>
#include "GameCore/Map/IInstance.hpp"
#include <memory>
#include "Types/Vector.hpp"

namespace Simulation { struct TargetSignals; }
namespace GameCore::FreeCities { struct Instance; }

namespace GameCore {
template<>
struct IndexListStorage<bool, Definition::TargetTypeCollection> {
    using type = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>;
};

template<class T>
using TargetTypeIndexList = IndexList<T, Definition::TargetTypeCollection, &Definitions::GetTargetTypeDefinitions>;
} // namespace GameCore

namespace GameCore::AI {

class Targets {
    using PrioritizeUnitsFcn = void (Targets::*)();
public:
    using OperationStartPoints = ::Types::Vector<Simulation::PlotCoord, ::Types::LinearAlloc::Default<1, 0>>;
    using const_iterator = TargetList::const_iterator;

    const Definition::TargetTypeCollection* targetTypes{};
    const Simulation::Movement::Relations* relations{};
    const GameCore::AI::TargetList & GetTargetList() const;
    int GetReleaseTurn() const;
    const_iterator begin() const;
    const_iterator end() const;
    static const char * TargetName(const GameCore::AI::AiTargetType & type);
    const OperationStartPoints& GetOperationStartPoints() const;
private:
    void PrioritizeUnitsNearCamps();
    void PrioritizeUnitsNearMyCities();
    void InitializeSignals();
    void InitArchive();
public:
    Targets();
    ~Targets();
    // DWARF: bool Initialize(GameCore::Player::Instance* player);
    bool Initialize(GameCore::Player::Instance* player, Simulation::DistrictConstruction::World& sites,
                    const Simulation::CityRangeAttack::DistrictStrength& strength);
    // Supply the same borrowed world used by Initialize before reading a fresh owner.
    void bindServices(Simulation::DistrictConstruction::World& sites,
                      const Simulation::CityRangeAttack::DistrictStrength& strength);
    bool IsInitialized() const;
    bool boundTo(const Player::Instance& player) const;
    void Uninitialize();
    void InitializePostLoad();
    void CollectTargets();
    const GameCore::AI::CivKnowledge & GetKnowledgeBase() const;
private:
    void PrioritizeCivilianEscorts();
public:
    void UpdateKnowledgeBase(GameCore::AI::Control::ControlPriority priority, GameCore::Player::Instance& player, Simulation::DistrictConstruction::World& sites, const Simulation::CityRangeAttack::DistrictStrength& strength);
    // DWARF: void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation, GameCore::Player::Instance& player, Simulation::DistrictConstruction::World& sites, const Simulation::CityRangeAttack::DistrictStrength& strength);
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
private:
    void CityDestroyed(GameCore::City::Instance * city);
    void UnitCaptured(GameCore::AI::AiEvent aiEvent, GameCore::AI::GameModifierAnalysis * trigger);
    void UnitKilled(const GameCore::Combat::Results & results);
    void UnitCreated(GameCore::Unit::Instance * unit, GameCore::IDType cityId);
    void WarStarted(GameCore::Player::Instance * a, GameCore::Player::Instance * b, GameCore::WarTypes war, bool bIsJointWar);
    void RevealedPlot(const GameCore::Unit::Instance * unit, const GameCore::Map::Plot::Instance * plot);
    void PlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason);
public:
    GameCore::AI::CivKnowledge & EditKnowledgeBase();
    float GetRegionPercentRevealed(GameCore::IDType regionId) const;
    float GetAreaPercentRevealed(GameCore::IDType areaId) const;
    int NumNotVisibleTiles() const;
    int NumUnrevealedTiles() const;
private:
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const Targets&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Targets&);
    friend struct TargetsTest;
    friend struct Control::Manager;
    friend struct CityBuild;
    friend struct Diplomatic;
    friend struct FreeCities::Instance;
    friend class Tactical;
    friend class Homeland;
    friend class BehaviorTree::OperationAttackCityNode;
    friend class BehaviorTree::OperationPillageCityNode;
    friend class BehaviorTree::OperationAttackUnits;
    friend class BehaviorTree::NavalChooseTargetDecorator;
    friend class BehaviorTree::NavalPillageNode;
    friend class BehaviorTree::CityAttackUnitsNode;
    friend class BehaviorTree::CanAlphaStrikeCityNode;
    friend class Operation::OperationTeam;
    friend class Operation::Operation;
    friend class Operation::OperationEvaluator;
    AiTargetType resolve(const char* name) const;
    void bindOwner(Player::Instance& player, bool barbarian);
    // XP2 stream loads write the value directly without marking a gameplay edit.
    template<class T>
    T& forLoad(::FAutoVariable<T, Targets>& field) { return field.m_value; }
    bool newWarStarted() const;
    void setNewWarStarted(bool value);
    OperationStartPoints& editOperationStartPoints();
    TargetList& editTargets();
    void configureOwner(GameCore::Player::Instance& player, bool barbarian);
    std::unique_ptr<Simulation::TargetSignals> signals_;
    Simulation::DistrictConstruction::World* sites_{};
    const Simulation::CityRangeAttack::DistrictStrength* strength_{};
    static const int ESTIMATE_NUMBER_TARGETS = 25;
    ::FAutoArchiveClassContainer<GameCore::AI::Targets> m_syncArchive;  // 0x0
    bool m_Initialized{};  // 0x98
    GameCore::Player::Instance * m_player{};  // 0xa0
    PrioritizeUnitsFcn m_prioritizeUnits{};  // 0xa8
    GameCore::TargetTypeIndexList<bool> m_desiredTargets;  // 0xb8
    ::FAutoVariable<int, GameCore::AI::Targets> m_releaseTurn;  // 0xd8
    ::FAutoVariable<bool, Targets> m_newWarStarted;  // 0xf0
    ::FAutoVariable<Control::ControlPriority, Targets> m_priority;  // 0x108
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
    ::FAutoVariable<TargetList, Targets> m_targets;  // 0x240
    ::FAutoVariable<CivKnowledge, Targets> m_knowledgeBase;  // 0x270
    ::FAutoVariable<OperationStartPoints, Targets> m_operationStartPoints;  // 0x9a0
};

} // namespace GameCore::AI
