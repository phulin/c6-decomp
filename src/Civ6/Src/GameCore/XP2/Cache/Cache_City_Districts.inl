#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Districts::DistrictIDList & Districts::GetList() const {
    return m_kDistricts;
}
}
namespace GameCore::Cache::City {
inline void Districts::Uninitialize() {
    m_kDistricts.clear();
}
}
namespace GameCore::Cache::City {
inline void Districts::Check(const GameCore::City::Districts * pkCityDistricts, const GameCore::Cache::City::Districts::Values & kValues) {
    Values scratch;
    Fill(pkCityDistricts, scratch);
}
}
