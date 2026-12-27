#pragma once
#include "GameCore/Map/Route/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
namespace GameCore::Map::Route {
inline Instance::Instance(GameCore::Map::Plot::Instance * pkOwner)
    : m_pkOwner(pkOwner) {}
}
