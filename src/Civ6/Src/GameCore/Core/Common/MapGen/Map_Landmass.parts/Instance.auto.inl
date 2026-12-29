#pragma once
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
namespace GameCore::Map {
inline void Landmass::Instance::SetID(int iID) {
    m_iID = iID;
}
}
namespace GameCore::Map {
inline const GameCore::PlotCoord & Landmass::Instance::GetCentroid() const {
    return m_kCentroid;
}
}
