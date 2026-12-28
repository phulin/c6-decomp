#pragma once
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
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
namespace GameCore::Map::Landmass {
inline Instance::~Instance() = default;
}
