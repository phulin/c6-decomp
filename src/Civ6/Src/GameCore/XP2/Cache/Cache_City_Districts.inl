#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Districts::DistrictIDList & Districts::GetList() const {
    return m_kDistricts;
}
}
