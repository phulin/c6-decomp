#include "GameCore/Map/Landmass/Instance.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/InstanceValues.hpp"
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
