#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Map/Plot/RiverInfo.hpp"

namespace GameCore::Map::Reflection {

struct CoastalLowLand1 {
    CoastalLowlandTypes type;
    int plot;
    TerrainTypes original_terrain;
    RiverInfo1 original_rivers;
    bool flooded, submerged, protected_from_flooding;
};
static_assert(sizeof(CoastalLowLand1) == 32);

} // namespace GameCore::Map::Reflection

namespace GameCore::Map::Terrain {

class CoastalLowland : public Reflection::CoastalLowLand1 {
public:
    CoastalLowland(int kind = -1, int index = -1, bool flood = false, bool submerge = false, bool protect = false)
        : CoastalLowLand1{CoastalLowlandTypes(kind), index, TerrainTypes(-1), {}, flood, submerge, protect} {}

    // XP2 declaration 0x2df30a0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Terrain
