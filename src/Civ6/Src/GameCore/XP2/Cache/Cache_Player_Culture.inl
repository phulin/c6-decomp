#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
namespace GameCore::Cache::Player {
inline int Culture::GetTurnsLeft() const {
    return m_kValues.m_Variants.m_iTurnsLeft;
}
}
namespace GameCore::Cache::Player {
inline bool Culture::HasCivic(GameCore::CivicTypes civic) const {
    const int index = static_cast<int>(civic);
    return static_cast<unsigned>(index) < m_kValues.m_abHasCivic.size() ? m_kValues.m_abHasCivic[index] : false;
}
}
namespace GameCore::Cache::Player {
inline const GameCore::Analysis::Civic::CivicPath & Culture::GetResearchQueue() const {
    return m_kValues.m_kCivicsQueue;
}
}
namespace GameCore::Cache::Player {
inline int Culture::GetExtraTradeRouteTourismModifier() const {
    return m_kValues.m_Variants.m_iExtraTradeRouteTourismModifier;
}
}
namespace GameCore::Cache::Player {
inline bool Culture::CanTriggerBoost(GameCore::CivicTypes civic) const {
    const int index = static_cast<int>(civic);
    if (static_cast<unsigned>(index) < m_kValues.m_abBoostTriggered.size())
        return m_kValues.m_abCanTriggerBoost[index];
    return false;
}
}
namespace GameCore::Cache::Player {
inline bool Culture::HasBoostBeenTriggered(GameCore::TechTypes civic) const {
    const int index = static_cast<int>(civic);
    return static_cast<unsigned>(index) < m_kValues.m_abBoostTriggered.size() ? m_kValues.m_abBoostTriggered[index] : false;
}
}
namespace GameCore::Cache::Player {
inline bool Culture::IsCivicRevealed(GameCore::CivicTypes civic) const {
    const int index = static_cast<int>(civic);
    return static_cast<unsigned>(index) < m_kValues.m_abCivicRevealed.size() ? m_kValues.m_abCivicRevealed[index] : false;
}
}
namespace GameCore::Cache::Player {
inline GameCore::FixedPoint Culture::GetCulturalProgress(GameCore::CivicTypes eCivic) const {
    const int index = static_cast<int>(eCivic);
    if (static_cast<unsigned>(index) < m_kValues.m_axCulturalProgress.size()) return m_kValues.m_axCulturalProgress[index];
    return FixedPointT<8>{-1};
}
}
