#pragma once

#include "FAutoArchive.hpp"
#include "GameCore/Map/Terrain/CoastalLowland.hpp"
#include <EASTL/vector.h>
#include <span>

namespace Simulation { struct BuildingDefinition; }

namespace GameCore::Map::Terrain {

using CoastalLowlandList = eastl::vector<CoastalLowland>;

class CoastalLowlandDataModel {
public:
    using ParentType = GameCore::Map::IInstance;
    using BuildingTypesArray = eastl::vector<GameCore::BuildingTypes>;

    explicit CoastalLowlandDataModel(ParentType*, std::span<const Simulation::BuildingDefinition> = {});
    ~CoastalLowlandDataModel();
    CoastalLowlandDataModel(const CoastalLowlandDataModel&) = delete;
    CoastalLowlandDataModel& operator=(const CoastalLowlandDataModel&) = delete;

    const ParentType& GetParent() const;
    const CoastalLowlandList& GetList() const;
    const CoastalLowland* GetCoastalLowLand(int plot) const;
    CoastalLowlandTypes GetCoastalLowlandType(int plot) const;
    bool IsFlooded(int plot) const;
    bool IsSubmerged(int plot) const;
    bool IsProtected(int plot) const;
    void Initialize(std::span<const Simulation::BuildingDefinition>);
    const BuildingTypesArray& ProtectionBuildings() const { return m_aFloodProtectionBuildingTypes; }

protected:
    CoastalLowlandList& MutableList() { return m_aCoastalLowlands.edit(); }
    CoastalLowlandDataModel(ParentType*, FAutoArchive&, std::span<const Simulation::BuildingDefinition>);
    BuildingTypesArray m_aFloodProtectionBuildingTypes;
    ParentType* m_pkParent;

private:
    void ReleaseList() noexcept;
    FAutoVariable<CoastalLowlandList, CoastalLowlandDataModel> m_aCoastalLowlands;
};

} // namespace GameCore::Map::Terrain
