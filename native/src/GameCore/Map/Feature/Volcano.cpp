#include "GameCore/Map/Feature/Volcano.hpp"
#include "AutoVariableString.hpp"

// Linux XP2 RVA 0x2dd9a40
bool GameCore::Map::Feature::Volcano::IsNaturalWonder() const {
    return false;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2dd9a50
bool Feature::Volcano::IsActive() const {
    return m_iTurnActive > 0;
}

// Linux XP2 RVA 0x2a13670
const GameCore::Map::Feature::PlotIndexVector & Feature::Volcano::GetAffectedPlots() const {
    return m_affectedPlots;
}

// Linux XP2 RVA 0x2dd9610
const eastl::vector<FixedPointT<8>, eastl::allocator> & Feature::Volcano::GetEruptionPeriods() const {
    return m_eruptionPeriodsBySeverity;
}

} // namespace GameCore::Map
