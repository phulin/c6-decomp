#pragma once
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "auto/GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameEffects/Instance.hpp"
namespace GameCore::Cache::Map::Plot {
inline int Instance::GetMovementCost() const {
    return m_kCacheVariants.m_iMovementCost;
}
}
namespace GameCore::Cache::Map::Plot {
inline int Instance::GetDefenseModifier() const {
    return m_kCacheVariants.m_iDefenseModifier;
}
}
namespace GameCore::Cache::Map::Plot {
inline bool Instance::IsChokepoint() const {
    return m_kCacheVariants.m_bChokepoint;
}
}
namespace GameCore::Cache::Map::Plot {
inline int Instance::GetWorkerCount() const {
    return m_kCacheVariants.m_cWorkerCount;
}
}
namespace GameCore::Cache::Map::Plot {
inline bool Instance::IsValidFoundLocation() const {
    return m_kCacheVariants.m_bValidFoundLocation;
}
}
namespace GameCore::Cache::Map::Plot {
inline bool Instance::IsForcedWorkedState() const {
    return m_kCacheVariants.m_bWorkedOverride;
}
}
