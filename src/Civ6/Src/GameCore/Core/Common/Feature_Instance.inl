#pragma once

#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
namespace GameCore::Map {
inline Feature::Instance::Instance(GameCore::Map::Plot::Instance * pkOwner) : m_pkOwner(pkOwner) {}
}
namespace GameCore::Map {
inline bool Feature::Instance::IsValid() const {
    return m_pkOwner != nullptr;
}
}
