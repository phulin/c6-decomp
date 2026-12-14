#include "GameCore/Map/Terrain/CoastalLowlandDataHandler.hpp"

#include <algorithm>

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2df22f0
CoastalLowlandDataHandler::CoastalLowlandDataHandler(ParentType* parent, FAutoArchive& archive,
                                                     std::span<const Simulation::BuildingDefinition> buildings)
    : CoastalLowlandDataModel(parent, archive, buildings) {}

// Linux XP2 RVA 0x2df1f50
const IInstance& CoastalLowlandDataHandler::GetParent() const { return *m_pkParent; }

// Linux XP2 RVA 0x2df1f70
IInstance& CoastalLowlandDataHandler::EditParent() { return *m_pkParent; }

// Linux XP2 RVA 0x2df2660
CoastalLowlandList& CoastalLowlandDataHandler::EditList() { return MutableList(); }

// Linux XP2 RVA 0x2dee610
CoastalLowland* CoastalLowlandDataHandler::EditCoastalLowLand(int plot) {
    auto& rows = EditList();
    const auto row = std::ranges::find(rows, plot, &CoastalLowland::plot);
    return row == rows.end() ? nullptr : &*row;
}

} // namespace GameCore::Map::Terrain
