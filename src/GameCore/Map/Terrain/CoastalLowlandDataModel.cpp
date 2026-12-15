#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"

#include <algorithm>

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2dedbd0
CoastalLowlandDataModel::CoastalLowlandDataModel(ParentType* parent,
                                                 std::span<const Simulation::BuildingDefinition> buildings)
    : m_pkParent(parent) {
    Initialize(buildings);
}

// Linux XP2 RVA 0x2dedcd0
CoastalLowlandDataModel::CoastalLowlandDataModel(ParentType* parent, FAutoArchive& archive,
                                                 std::span<const Simulation::BuildingDefinition> buildings)
    : m_pkParent(parent), m_aCoastalLowlands("m_aCoastalLowlands", archive) {
    try {
        Initialize(buildings);
    } catch (...) {
        ReleaseList();
        throw;
    }
}

// The simulator archive borrows field addresses until release.
void CoastalLowlandDataModel::ReleaseList() noexcept {
    auto* archive = m_aCoastalLowlands.m_owner;
    if (!archive) return;
    auto& fields = archive->variables;
    auto it = std::ranges::find(fields, &GetList(), &FAutoArchive::Variable::value);
    if (it == fields.end()) return;
    if (archive->sync) archive->sync->Release(*archive, *it);
    fields.erase(it);
}

// Linux XP2 RVA 0x2817900
CoastalLowlandDataModel::~CoastalLowlandDataModel() {
    ReleaseList();
}

// Linux XP2 RVA 0x2dedc20
void CoastalLowlandDataModel::Initialize(std::span<const Simulation::BuildingDefinition> buildings) {
    for (int i = 0; i < std::ssize(buildings); ++i)
        if (buildings[i].blocks_coastal_flooding) m_aFloodProtectionBuildingTypes.push_back(BuildingTypes(i));
}

// Linux XP2 RVA 0x2df1ec0
const IInstance& CoastalLowlandDataModel::GetParent() const { return *m_pkParent; }

// Linux XP2 RVA 0x2df2700
const CoastalLowlandList& CoastalLowlandDataModel::GetList() const { return m_aCoastalLowlands.m_value; }

// Linux XP2 RVA 0x2dedd70
const CoastalLowland* CoastalLowlandDataModel::GetCoastalLowLand(int plot) const {
    const auto& rows = GetList();
    const auto row = std::ranges::find(rows, plot, &CoastalLowland::plot);
    return row == rows.end() ? nullptr : &*row;
}

// Linux XP2 RVA 0x2deddc0
CoastalLowlandTypes CoastalLowlandDataModel::GetCoastalLowlandType(int plot) const {
    const auto* row = GetCoastalLowLand(plot);
    return row ? row->type : CoastalLowlandTypes(-1);
}

// Linux XP2 RVA 0x2dedde0
bool CoastalLowlandDataModel::IsFlooded(int plot) const {
    const auto* row = GetCoastalLowLand(plot);
    return row && row->flooded;
}

// Linux XP2 RVA 0x2dede00
bool CoastalLowlandDataModel::IsSubmerged(int plot) const {
    const auto* row = GetCoastalLowLand(plot);
    return row && row->submerged;
}

// Linux XP2 RVA 0x2dede20
bool CoastalLowlandDataModel::IsProtected(int plot) const {
    const auto* row = GetCoastalLowLand(plot);
    return row && row->protected_from_flooding;
}

const CoastalLowlandDataModel::BuildingTypesArray& CoastalLowlandDataModel::ProtectionBuildings() const { return m_aFloodProtectionBuildingTypes; }

CoastalLowlandList& CoastalLowlandDataModel::MutableList() { return m_aCoastalLowlands.edit(); }

} // namespace GameCore::Map::Terrain
