#pragma once

#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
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
