#pragma once
#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"
#include "FAutoVariableAccess.inl"
namespace GameCore::Map {
inline const GameCore::Map::Terrain::CoastalLowlandList & Terrain::CoastalLowlandDataModel::GetList() const {
    return m_aCoastalLowlands.get();
}
}
