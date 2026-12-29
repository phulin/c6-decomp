#pragma once
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
namespace GameCore::Map::Improvement {
inline Instance::Instance(GameCore::Map::Plot::Instance * pkOwner)
    : m_pkOwner(pkOwner) {}
}
namespace GameCore::Map {
inline GameCore::Map::Improvement::Instance::PropertyMap & Improvement::Instance::EditProperties() {
    return m_pkOwner->EditDynamicProperties(GameCore::Map::Properties::Improvement);
}
}
