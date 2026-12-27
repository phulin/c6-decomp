#pragma once
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
namespace GameCore::Map {
inline Feature::Instance::Instance(GameCore::Map::Plot::Instance * pkOwner) : m_pkOwner(pkOwner) {}
}
