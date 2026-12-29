#pragma once
#include "GameCore/Cache/Player/Techs.hpp"
#include "GameCore/Optional.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerTechs/EventStream/Entry.hpp"
#include "GameCore/Player/Techs.hpp"
#include "Localization/String.hpp"
#include "FixedPointT.inl"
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
