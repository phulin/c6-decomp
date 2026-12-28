#pragma once
#include "GameCore/Cache/City/Districts.hpp"
#include "GameCore/Cache/Player/Districts.hpp"
#include "GameCore/City/Districts.hpp"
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
