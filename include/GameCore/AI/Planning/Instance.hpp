#pragma once

#include "FixedPointT.hpp"
#include "Simulation/Movement/Plot.hpp"
#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "Types/Vector.hpp"
#include "GameCore/Player/ComponentID.hpp"

#include <span>

namespace Simulation::Movement { struct Unit; }
namespace Simulation::DistrictConstruction { struct World; }
namespace Simulation::Initialization { struct StartingGrants; }

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::Planning::Instance&);
IStream& operator>>(IStream&, GameCore::AI::Planning::Instance&);
} // namespace Serialization

namespace GameCore::AI::Planning {

const Unit::Instance* targetUnit(Simulation::Initialization::StartingGrants&, const Player::ComponentID&);

class Instance {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const Instance&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Instance&);
public:
    class MoveInformation;
    struct TargetInformation;
    using SearchInformation = ::Types::Vector<MoveInformation, ::Types::LinearAlloc::Default<1, 0>>;
    using TargetPlanning = ::Types::Vector<TargetInformation, ::Types::LinearAlloc::Default<1, 0>>;
    using const_iterator = const MoveInformation*;
    const_iterator begin() const;
    const_iterator end() const;
    bool HasPotentialKill() const;
    const GameCore::AI::Planning::Instance::TargetPlanning & GetPotentialTargets() const;
    // XP2 declaration 0x21b7820
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    Instance();
    ~Instance();
    void Initialize(GameCore::Unit::Instance * unit, const GameCore::AI::Targets & targets, int numTurns);
private:
    void SetupTargets(const GameCore::AI::Targets & targets);
public:
    void Reinitialize(const GameCore::AI::Targets & targets, int numTurns);
private:
    void UpdateCachedValues();
public:
    void Execute();
    void DoCombatSimulations();
    void AddReachablePosition(const GameCore::PlotCoord & location, const GameCore::PlotCoord & parent, unsigned int numTurns, FixedPointT<8> movesRemaining, bool combatOnly);
    bool IsUnit(GameCore::IDType id) const;
    static void bindUnits(Simulation::Initialization::StartingGrants&, Rules::Players::Shared::Instance&);
    // Borrow the live map, rosters and placement rules for this unit's formation.
    void bindPlacement(Unit::Instance& unit, Simulation::Initialization::StartingGrants& grants,
                       Rules::Players::Shared::Instance& placement, std::span<const Simulation::Movement::Plot> plots);
    void bindCombat(const Game::DiplomaticRelations&, const Simulation::DistrictConstruction::World&);
    void bindSearch(Formation::Movement& pool, const Map::Player::Visibility::Instance& visibility,
                    Simulation::Movement::Parameters parameters);
    bool CanReach(const GameCore::PlotCoord & location, unsigned int numTurns, bool movesRemain, unsigned int distance, GameCore::PlotCoord * goodLocation) const;
    bool TurnsTo(const GameCore::PlotCoord & location, unsigned int & numTurns, FixedPointT<8> & movesLeft) const;
    // DWARF: const GameCore::AI::Planning::Instance::TargetInformation * TargetInfo(GameCore::Player::ComponentID id, GameCore::AI::AiTargetType targetType) const;
    const GameCore::AI::Planning::Instance::TargetInformation * TargetInfo(GameCore::Player::ComponentID id, GameCore::AI::AiTargetType targetType) const;
    const GameCore::Unit::Instance * GetUnit() const;
    size_t size() const;
    Instance(const GameCore::AI::Planning::Instance &);
    bool GetsCombatInfo() const;
private:
    GameCore::Unit::Instance * m_unit;  // 0x0
    int m_turnsToSearch{};  // 0x8
    int m_combatRange{};  // 0xc
    unsigned int m_uiUnitLayerID{};  // 0x10
    GameCore::DomainTypes m_eUnitDomain{};  // 0x14
    GameCore::PlotCoord m_kUnitLocation;  // 0x18
    GameCore::PlayerTypes m_eUnitOwner{};  // 0x20
    int m_iUnitRange{};  // 0x24
    bool m_bUnitCanAttackAfterMoving{};  // 0x28
    bool m_bUnitIsCombat{};  // 0x29
    bool m_bHasReligiousStrength{};  // 0x2a
    SearchInformation m_availablePlots;  // 0x30
    TargetPlanning m_availableTargets;  // 0x48
    bool m_hasKill;  // 0x60
    friend class Manager;
    friend struct Formation::Movement;
    friend class GameCore::AI::InfluenceMap;
    friend class GameCore::AI::Homeland;
    friend class GameCore::AI::Tactical;
    Simulation::Initialization::StartingGrants* grants_{};
    Rules::Players::Shared::Instance* placement_{};
    const Game::DiplomaticRelations* diplomacy_{};
    const Simulation::DistrictConstruction::World* districts_{};
    AiTargetType civilian_{-1}, religious_{-1}, trader_{-1}, lowPriority_{-1}, highPriority_{-1}, combatDistrict_{-1};
    Formation::Movement* pool_{};
    const Map::Player::Visibility::Instance* visibility_{};
    Simulation::Movement::Parameters parameters_{};
    const Simulation::Movement::Unit& movementUnit() const;
    const Formation::Instance* formation() const;
    void bindFinder(Formation::MovementPathFinder&) const;
};

class Instance::MoveInformation {
public:
    MoveInformation(Instance::MoveInformation &&);
    MoveInformation();
    MoveInformation(const Instance::MoveInformation &);
    GameCore::PlotCoord ReachablePosition;  // 0x0
    unsigned int NumTurns;  // 0x8
    FixedPointT<8> MovesRemaining;  // 0xc
};

struct Instance::TargetInformation {
    TargetInformation();
    TargetInformation(Instance::TargetInformation &&);
    TargetInformation(const Instance::TargetInformation &);
    static const int MAX_NUMBER_ATTACK_POSITIONS = 6;
    GameCore::AI::AiTargetType TargetType;  // 0x0
    GameCore::Player::ComponentID TargetId;  // 0x8
    GameCore::PlotCoord TargetLocation;  // 0x10
    int NumAttackPositions;  // 0x18
    GameCore::PlotCoord AttackPositions[MAX_NUMBER_ATTACK_POSITIONS];  // 0x1c
    int AttackTurn[6];  // 0x4c
    int ExpectedDamage[6];  // 0x64
    int ExpectedSelfDamage[6];  // 0x7c
    int ExpectedReturnDamage[6];  // 0x94
    int ExpectedTargetReturnDamage[6];  // 0xac
    bool IsKillAttack[6];  // 0xc4
};

} // namespace GameCore::AI::Planning
