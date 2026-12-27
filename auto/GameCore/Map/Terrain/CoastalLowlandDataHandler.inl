#pragma once
#include "GameCore/Map/Terrain/CoastalLowlandDataHandler.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Definition/CoastalLowland.hpp"
namespace GameCore::Map {
inline Terrain::CoastalLowlandDataHandler::CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, FAutoArchive & kParentArchive) : CoastalLowlandDataModel(pkParent, kParentArchive) {}
}
namespace GameCore::Map::Terrain {
inline CoastalLowland * CoastalLowlandDataHandler::EditCoastalLowLand(int iPlotIndex) {
    for (auto& plot : m_aCoastalLowlands.edit())
        if (plot.m_iPlotIndex == iPlotIndex) return &plot;
    return nullptr;
}
}
