#include "FixedPointT.inl"
#include "Types/VectorLifetime.inl"
#include "FixedPointT.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x294a9d0
bool GameCore::AI::Planning::PlotsOnly::GetsCombatInfo() const {
    return false;
}

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x213cd30
PlotsOnly::iterator PlotsOnly::begin() {
    return m_plots.begin();
}

// Linux XP2 RVA 0x213cd40
PlotsOnly::iterator PlotsOnly::end() {
    return m_plots.end();
}

// Linux XP2 RVA 0x21b78b0
PlotsOnly::PlotsOnly() = default;

// Linux XP2 RVA 0x21b78c0
PlotsOnly::~PlotsOnly() = default;

// Linux XP2 RVA 0x21b78d0
void PlotsOnly::Initialize(const GameCore::Unit::Instance* unit, bool requireMovesRemaining, int numTurns) {
    m_mustHaveMovesRemaining = requireMovesRemaining;
    unit->GetRange();
    const int moves = unit->GetMaxMoves() * numTurns;
    m_plots.reserve(3 * moves * (moves + 1) + 1);
}

// Linux XP2 RVA 0x21b7910
void PlotsOnly::AddReachablePosition(const GameCore::PlotCoord& location, const GameCore::PlotCoord&,
                                     uint, GameCore::FixedPoint movesRemaining, bool combatOnly) {
    if (combatOnly) return;
    if (m_mustHaveMovesRemaining) {
        const GameCore::FixedPoint zero(0);
        if (movesRemaining == zero) return;
    }

    bool exists = false;
    for (const auto& plot : m_plots) {
        if (plot == location) {
            exists = true;
            break;
        }
    }
    if (!exists) m_plots.push_back(location);
}

} // namespace GameCore::AI::Planning
