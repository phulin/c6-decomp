#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/InstanceValues.hpp"
#include "au/GameCore/Map/InstanceValues.cpp.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2a47330
InstanceValues::InstanceValues(GameCore::Map::Instance * pkParent)
    : m_kAreas(pkParent),
      m_kAreaBuilder(pkParent),
      m_kLandmasses(pkParent),
      m_kLandmassBuilder(pkParent),
      m_kRegions(pkParent),
      m_kRegionBuilder(pkParent),
      m_kStartPositioner(pkParent),
      m_kContinents(),
      m_kCityPlots(pkParent),
      m_kFeaturePlots(pkParent),
      m_kCities(pkParent) {}

} // namespace GameCore::Map
