#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI::Planning {

class PlotsOnly {
    using PlotCoordVector = ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> >;
    using iterator = ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> >::const_iterator;
    GameCore::AI::Planning::PlotsOnly::PlotCoordVector m_plots;
    bool m_mustHaveMovesRemaining;
public:
    // XP2 declaration 0x21b78b0
    PlotsOnly();
    // XP2 declaration 0x21b78c0
    ~PlotsOnly();
    // XP2 declaration 0x21b78d0
    void Initialize(const GameCore::Unit::Instance * unit, bool requireMovesRemaining, int numTurns);
    // XP2 declaration 0x21b7910
    void AddReachablePosition(const GameCore::PlotCoord & location, const GameCore::PlotCoord & parent, uint numTurns, GameCore::FixedPoint movesRemaining, bool combatOnly);
    // XP2 declaration 0x294a9d0
    bool GetsCombatInfo() const;
    // XP2 declaration 0x213cd30
    GameCore::AI::Planning::PlotsOnly::iterator begin();
    GameCore::AI::Planning::PlotsOnly::const_iterator begin() const;
    // XP2 declaration 0x213cd40
    GameCore::AI::Planning::PlotsOnly::iterator end();
    GameCore::AI::Planning::PlotsOnly::const_iterator end() const;
    uint size() const;
};

} // namespace GameCore::AI::Planning

class AutoVariableString;
namespace GameCore::AI { class Targets; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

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

namespace GameCore::AI::Planning { class Instance; }

namespace GameCore::AI::Planning {

using InstanceArray = ::Types::Vector<GameCore::AI::Planning::Instance, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI::Planning

namespace GameCore::AI::Planning { class Instance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::AI::Planning { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Planning::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Planning::Manager &);
}

namespace GameCore::AI::Planning {

class Manager {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Planning::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Planning::Manager &);
public:
    static const uint AI_PLANNING_LOG = 1519005902;
private:
    FAutoArchiveClassContainer<GameCore::AI::Planning::Manager> m_syncArchive;
    bool m_Initialized;
    GameCore::Player::Instance * m_player;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Planning::Manager> m_priority;
    GameCore::Message::Handle m_turnActivatedSignal;
    GameCore::Message::Handle m_turnDeactivatedSignal;
    FAutoVariable<::Types::Vector<GameCore::AI::Planning::Instance, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Planning::Manager> m_unitPlanners;
public:
    // XP2 declaration 0x21b8b80
    Manager();
    // XP2 declaration 0x21b8ce0
    ~Manager();
    // XP2 declaration 0x21b8d20
    bool Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x21b8d50
    bool IsInitialized() const;
    // XP2 declaration 0x21b8d60
    void Uninitialize();
    // XP2 declaration 0x21b9280
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x21b9400
    void DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x21b94b0
    void OnWarDeclared();
private:
    // XP2 declaration 0x21b7720
    void InitArchive();
    // XP2 declaration 0x21b7600
    void InitializeSignals();
    // XP2 declaration 0x21b8de0
    void RunPlanningJobs();
    // XP2 declaration 0x21b9040
    void LogPlanningOutput() const;
};

} // namespace GameCore::AI::Planning

inline bool GameCore::AI::Planning::PlotsOnly::GetsCombatInfo() const {
    return false;
}
namespace GameCore::AI::Planning {
inline PlotsOnly::iterator PlotsOnly::begin() {
    return m_plots.begin();
}
}
namespace GameCore::AI::Planning {
inline PlotsOnly::iterator PlotsOnly::end() {
    return m_plots.end();
}
}

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21a39d0
inline const GameCore::AI::Planning::Instance::TargetPlanning & Instance::GetPotentialTargets() const {
    return m_availableTargets;
}

// Linux XP2 RVA 0x21b9d90
inline size_t Instance::size() const { return m_availablePlots.size(); }

inline Instance::const_iterator Instance::begin() const {
    return m_availablePlots.begin();
}
}
namespace GameCore::AI::Planning {
inline Instance::const_iterator Instance::end() const {
    return m_availablePlots.end();
}
}
namespace GameCore::AI::Planning {
inline Instance::Instance() : m_unit(nullptr), m_kUnitLocation(), m_hasKill(false) {
}
}

inline bool GameCore::AI::Planning::Instance::HasPotentialKill() const {
    return m_hasKill;
}
inline bool GameCore::AI::Planning::Instance::GetsCombatInfo() const {
    return true;
}

namespace GameCore::AI::Planning {
inline const GameCore::Unit::Instance * Instance::GetUnit() const { return m_unit; }
}

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21b9870
inline Instance::TargetInformation::TargetInformation() : NumAttackPositions(0) {
}

} // namespace GameCore::AI::Planning
