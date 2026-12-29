#pragma once
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

namespace GameCore::Map {
inline int Area::Container::GetCount() const {
    return m_kAreas.Size();
}
}
namespace GameCore::Map {
inline GameCore::Map::Area::Instance * Area::Container::Get(int iID) {
    return m_kAreas.Find(iID);
}
}

namespace GameCore::Map {
inline GameCore::Map::Area::Instance * Area::Container::First(int * pIterIdx, bool bRev) {
    return bRev ? m_kAreas.EndIndex(pIterIdx) : m_kAreas.BeginIndex(pIterIdx);
}
}
namespace GameCore::Map {
inline GameCore::Map::Area::Instance * Area::Container::Next(int * pIterIdx, bool bRev) {
    return bRev ? m_kAreas.PrevIndex(pIterIdx) : m_kAreas.NextIndex(pIterIdx);
}
}
