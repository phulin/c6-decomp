#pragma once
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
namespace GameCore::Map {
inline const GameCore::Map::Terrain::CoastalLowlandList & Terrain::CoastalLowlandDataModel::GetList() const {
    return m_aCoastalLowlands.get();
}
}
namespace GameCore::Map {
inline const GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType & Terrain::CoastalLowlandDataModel::GetParent() const {
    return *m_pkParent;
}
}
