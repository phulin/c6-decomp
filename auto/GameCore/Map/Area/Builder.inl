#pragma once
#include "GameCore/Map/Area/Builder.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
namespace GameCore::Map {
inline GameCore::Pathfinder::Instance * Area::Builder::GetPathfinder() {
    return m_pkAreaFinder;
}
}
namespace GameCore::Map::Area {
inline Builder::~Builder() {
    delete m_pkAreaFinder;
}
}
