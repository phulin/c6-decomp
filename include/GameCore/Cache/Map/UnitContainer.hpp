#pragma once

#include "xp2/types.hpp"
#include "c6/initialization/starting_grants.hpp"

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x27c40e0 (implicit default constructor)
class UnitContainer : public GameCore::Map::UnitContainer {
public:
    using GameCore::Map::UnitContainer::Initialize;
    // DWARF uses const GameCore::Map::ComponentIDFixedVector& for kUnits.
    // The live host grid exposes this ordered list as an occupant span.
    void Initialize(int iX, int iY, std::span<const c6::initialization::Occupant> kUnits, int iLayerIndex);
    void Update(int iX, int iY, std::span<const c6::initialization::Occupant> kUnits, int iLayerIndex, bool bSyncCheck);
};

} // namespace GameCore::Cache::Map
