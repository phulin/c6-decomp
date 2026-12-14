#include "GameCore/Cache/Map/UnitContainer.hpp"

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27c43b0
void UnitContainer::Initialize(int iX, int iY, std::span<const Simulation::Initialization::Occupant> kUnits, int iLayerIndex) {
    auto& layer = layers.at(iLayerIndex);
    if (kUnits.empty()) return layer.Clear(iX, iY);
    auto [cell, created] = layer.plots.try_emplace(unsigned(iY) * layer.width + unsigned(iX));
    if (created) ++layer.allocations;
    cell->second.assign(kUnits.begin(), kUnits.end());
}

// Linux XP2 RVA 0x27c4430
void UnitContainer::Update(int iX, int iY, std::span<const Simulation::Initialization::Occupant> kUnits, int iLayerIndex, bool bSyncCheck) {
    // The sync branch reads sizes only. Even equal-sized lists are overwritten.
    if (bSyncCheck) (void)GetUnitsByIndex(iX, iY, iLayerIndex);
    Initialize(iX, iY, kUnits, iLayerIndex);
}

} // namespace GameCore::Cache::Map
