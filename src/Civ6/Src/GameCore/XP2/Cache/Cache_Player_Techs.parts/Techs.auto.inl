#pragma once
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
namespace GameCore::Cache::Player {
inline int Techs::GetTurnsLeft() const {
    return m_kValues.m_kVariants.m_iTurnsLeft;
}
}
namespace GameCore::Cache::Player {
inline bool Techs::HasTech(GameCore::TechTypes eTech) const {
    const int index = static_cast<int>(eTech);
    return static_cast<unsigned>(index) < m_kValues.m_abHasTech.size() ? m_kValues.m_abHasTech[index] : false;
}
}
namespace GameCore::Cache::Player {
inline GameCore::TechTypes Techs::GetResearchingTech() const {
    return m_kValues.m_kVariants.m_eCurrentResearch;
}
}
namespace GameCore::Cache::Player {
inline bool Techs::HasBoostBeenTriggered(GameCore::TechTypes eTech) const {
    const int index = static_cast<int>(eTech);
    return static_cast<unsigned>(index) < m_kValues.m_abBoostTriggered.size() ? m_kValues.m_abBoostTriggered[index] : false;
}
}
namespace GameCore::Cache::Player {
inline bool Techs::CanTriggerBoost(GameCore::TechTypes eTech) const {
    const int index = static_cast<int>(eTech);
    if (static_cast<unsigned>(index) < m_kValues.m_abBoostTriggered.size())
        return m_kValues.m_abCanTriggerBoost[index];
    return false;
}
}
namespace GameCore::Cache::Player {
inline bool Techs::IsTechRevealed(GameCore::TechTypes eTech) const {
    const int index = static_cast<int>(eTech);
    return static_cast<unsigned>(index) < m_kValues.m_abTechRevealed.size() ? m_kValues.m_abTechRevealed[index] : false;
}
}
namespace GameCore::Cache::Player {
inline GameCore::FixedPoint Techs::GetScienceYield() const {
    return m_kValues.m_ScienceYield.Value();
}
}
namespace GameCore::Cache::Player {
inline GameCore::FixedPoint Techs::GetResearchProgress(GameCore::TechTypes eTech) const {
    const int index = static_cast<int>(eTech);
    if (static_cast<unsigned>(index) < m_kValues.m_axResearchProgress.size()) return m_kValues.m_axResearchProgress[index];
    return FixedPointT<8>{-1};
}
}
namespace GameCore::Cache::Player {
inline const GameCore::Cache::Player::Techs::ResearchQueue & Techs::GetResearchQueue() const {
    return m_kValues.m_kResearchQueue;
}
}
namespace GameCore::Cache::Player {
inline Techs::~Techs() = default;
}
