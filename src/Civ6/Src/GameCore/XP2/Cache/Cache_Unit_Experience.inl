#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
namespace GameCore::Cache::Unit {
inline bool Experience::HasPromotion(GameCore::UnitPromotionTypes ePromotion) const {
    const int index = static_cast<int>(ePromotion);
    return index < m_kValues.m_abHasPromotion.size() ? m_kValues.m_abHasPromotion[index] : false;
}
}
namespace GameCore::Cache::Unit {
inline void Experience::Fill(const GameCore::Unit::Experience*, GameCore::UnitExperience::Reflection::Constants1*) {}
}
