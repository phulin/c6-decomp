#pragma once
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
namespace GameCore::Map::Improvement {
inline Instance::Instance(GameCore::Map::Plot::Instance * pkOwner)
    : m_pkOwner(pkOwner) {}
}
namespace GameCore::Map {
inline GameCore::Map::Improvement::Instance::PropertyMap & Improvement::Instance::EditProperties() {
    return m_pkOwner->EditDynamicProperties(GameCore::Map::Properties::Improvement);
}
}
