#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { class Targets; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/AI/AiTargetType.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI::Planning { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Planning::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Planning::Instance &);
}

namespace GameCore::AI::Planning {

class Instance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Planning::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Planning::Instance &);
public:
    struct MoveInformation;
    struct TargetInformation;
private:
    using SearchInformation = ::Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, ::Types::LinearAlloc::Default<1, 0> >;
    using iterator = ::Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, ::Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = ::Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, ::Types::LinearAlloc::Default<1, 0> >::const_iterator;
    using TargetPlanning = ::Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, ::Types::LinearAlloc::Default<1, 0> >;
public:
    struct MoveInformation {
        GameCore::PlotCoord ReachablePosition;
        uint NumTurns;
        GameCore::FixedPoint MovesRemaining;
    };
    struct TargetInformation {
        static const int MAX_NUMBER_ATTACK_POSITIONS = 6;
        GameCore::AI::AiTargetType TargetType;
        GameCore::Player::ComponentID TargetId;
        GameCore::PlotCoord TargetLocation;
        int NumAttackPositions;
        GameCore::PlotCoord AttackPositions[6];
        int AttackTurn[6];
        int ExpectedDamage[6];
        int ExpectedSelfDamage[6];
        int ExpectedReturnDamage[6];
        int ExpectedTargetReturnDamage[6];
        bool IsKillAttack[6];
        // XP2 declaration 0x21b9870
        TargetInformation();
    };
private:
    GameCore::Unit::Instance * m_unit;
    int m_turnsToSearch;
    int m_combatRange;
    uint m_uiUnitLayerID;
    GameCore::DomainTypes m_eUnitDomain;
    GameCore::PlotCoord m_kUnitLocation;
    GameCore::PlayerTypes m_eUnitOwner;
    int m_iUnitRange;
    bool m_bUnitCanAttackAfterMoving;
    bool m_bUnitIsCombat;
    bool m_bHasReligiousStrength;
    GameCore::AI::Planning::Instance::SearchInformation m_availablePlots;
    GameCore::AI::Planning::Instance::TargetPlanning m_availableTargets;
    bool m_hasKill;
public:
    // XP2 declaration 0x21b79b0
    Instance();
    // XP2 declaration 0x21b7a00
    ~Instance();
    // XP2 declaration 0x21b7a30
    void Initialize(GameCore::Unit::Instance * unit, const GameCore::AI::Targets & targets, int numTurns);
    // XP2 declaration 0x21b7c20
    void Reinitialize(const GameCore::AI::Targets & targets, int numTurns);
    // XP2 declaration 0x21b7cc0
    void Execute();
    // XP2 declaration 0x21b8200
    void AddReachablePosition(const GameCore::PlotCoord & location, const GameCore::PlotCoord & parent, uint numTurns, GameCore::FixedPoint movesRemaining, bool combatOnly);
    // XP2 declaration 0x21b88f0
    bool IsUnit(GameCore::IDType id) const;
    // XP2 declaration 0x21b8910
    bool CanReach(const GameCore::PlotCoord & location, uint numTurns, bool movesRemain, uint distance, GameCore::PlotCoord * goodLocation) const;
    // XP2 declaration 0x21b8a70
    bool TurnsTo(const GameCore::PlotCoord & location, uint & numTurns, GameCore::FixedPoint & movesLeft) const;
    // XP2 declaration 0x21a36f0
    bool HasPotentialKill() const;
    // XP2 declaration 0x294a970
    bool GetsCombatInfo() const;
    GameCore::AI::Planning::Instance::iterator begin();
    // XP2 declaration 0x213ca10
    GameCore::AI::Planning::Instance::const_iterator begin() const;
    GameCore::AI::Planning::Instance::iterator end();
    // XP2 declaration 0x213ca20
    GameCore::AI::Planning::Instance::const_iterator end() const;
    // XP2 declaration 0x21b9d90
    size_t size() const;
    // XP2 declaration 0x21b9d80
    const GameCore::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x21a39d0
    const GameCore::AI::Planning::Instance::TargetPlanning & GetPotentialTargets() const;
    const GameCore::AI::Planning::Instance::TargetInformation & TargetInfo(uint) const;
    // XP2 declaration 0x21b8b00
    const GameCore::AI::Planning::Instance::TargetInformation * TargetInfo(GameCore::Player::ComponentID id, GameCore::AI::AiTargetType targetType) const;
    // XP2 declaration 0x21b7820
    AutoVariableString toString() const;
    // XP2 declaration 0x21b7d20
    void DoCombatSimulations();
private:
    // XP2 declaration 0x21b7c50
    void UpdateCachedValues();
    // XP2 declaration 0x21b7a90
    void SetupTargets(const GameCore::AI::Targets & targets);
};

} // namespace GameCore::AI::Planning
