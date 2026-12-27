#pragma once
#include "GameCore/Cache/City/CulturalIdentity.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
namespace GameCore::Cache::City {
inline void CulturalIdentity::Check(const GameCore::City::CulturalIdentity * pkCulturalIdentity, const GameCore::Cache::City::CulturalIdentity::Values & kValues) {
    Values scratch;
    Fill(pkCulturalIdentity, scratch);
}
}
