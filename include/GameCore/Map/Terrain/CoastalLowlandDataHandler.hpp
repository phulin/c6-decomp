#pragma once

#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"

namespace GameCore::Map::Terrain {

class CoastalLowlandDataHandler : public CoastalLowlandDataModel {
public:
    using CoastalLowlandDataModel::CoastalLowlandDataModel;
    CoastalLowlandDataHandler(ParentType*, FAutoArchive&, std::span<const Simulation::BuildingDefinition> = {});
    const ParentType& GetParent() const;
    ParentType& EditParent();
    CoastalLowlandList& EditList();
    CoastalLowland* EditCoastalLowLand(int plot);
};

} // namespace GameCore::Map::Terrain
