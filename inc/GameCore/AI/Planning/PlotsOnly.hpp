#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/AI/PlotCoordVector.hpp"
#include "GameCore/FixedPoint.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI::Planning {

class PlotsOnly {
    using PlotCoordVector = ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> >;
    using iterator = ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> >::const_iterator;
    GameCore::AI::Planning::PlotsOnly::PlotCoordVector m_plots;
    bool m_mustHaveMovesRemaining;
public:
    // XP2 declaration 0x21b78b0
    PlotsOnly() = default;
    // XP2 declaration 0x21b78c0
    ~PlotsOnly() = default;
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
