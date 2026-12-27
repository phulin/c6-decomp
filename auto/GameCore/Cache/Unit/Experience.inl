#pragma once
#include "GameCore/Cache/Unit/Experience.hpp"
#include "GameCore/Unit/Experience.hpp"
namespace GameCore::Cache::Unit {
inline bool Experience::HasPromotion(GameCore::UnitPromotionTypes ePromotion) const {
    const int index = static_cast<int>(ePromotion);
    return index < m_kValues.m_abHasPromotion.size() && m_kValues.m_abHasPromotion[index];
}
}
