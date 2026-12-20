#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::Map {

// Linux XP2 RVA 0x2df2700
const GameCore::Map::Terrain::CoastalLowlandList & Terrain::CoastalLowlandDataModel::GetList() const {
    return m_aCoastalLowlands.get();
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2df1ec0
const GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType & Terrain::CoastalLowlandDataModel::GetParent() const {
    return *m_pkParent;
}

} // namespace GameCore::Map

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2dedd70
const CoastalLowland * CoastalLowlandDataModel::GetCoastalLowLand(int iPlotIndex) const {
    for (auto& plot : m_aCoastalLowlands.get())
        if (plot.m_iPlotIndex == iPlotIndex) return &plot;
    return nullptr;
}

// Linux XP2 RVA 0x2deddc0
CoastalLowlandTypes CoastalLowlandDataModel::GetCoastalLowlandType(int iPlotIndex) const {
    const auto* plot = GetCoastalLowLand(iPlotIndex);
    return plot ? plot->m_eLowland : CoastalLowlandTypes{-1};
}

// Linux XP2 RVA 0x2dedde0
bool CoastalLowlandDataModel::IsFlooded(int iPlotIndex) const {
    const auto* plot = GetCoastalLowLand(iPlotIndex);
    return plot && plot->m_bFlooded;
}

// Linux XP2 RVA 0x2dede00
bool CoastalLowlandDataModel::IsSubmerged(int iPlotIndex) const {
    const auto* plot = GetCoastalLowLand(iPlotIndex);
    return plot && plot->m_bSubmerged;
}

// Linux XP2 RVA 0x2dede20
bool CoastalLowlandDataModel::IsProtected(int iPlotIndex) const {
    const auto* plot = GetCoastalLowLand(iPlotIndex);
    return plot && plot->m_bProtected;
}

} // namespace GameCore::Map::Terrain
