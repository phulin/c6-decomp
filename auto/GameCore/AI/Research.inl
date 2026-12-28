#pragma once
#include "GameCore/AI/Research.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/ModifierAnalyzer.hpp"
namespace GameCore::AI {
inline bool Research::HasAnalyzedTechTree() const {
    return m_treeAnalyzer.IsUpdated() && m_doneOffTurn.get();
}
}
namespace GameCore::AI {
inline bool Research::IsFavoredTech(GameCore::TechTypes tech) const {
    return m_favoredTechs.get()[static_cast<int>(tech)];
}
}
namespace GameCore::AI {
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & Research::GetTechModifierAnalyzers() const {
    return m_techModifiers;
}
}
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
inline bool GameCore::AI::Research::IsInitialized() const {
    return m_Initialized;
}
namespace GameCore::AI {
inline void Research::AnalyzeMilitaryTech() {
    auto& global = Context::Globals::GetGame()->GetGlobalAi();
    (void)Definitions::GetTechnologyDefinitions().GetCount();
    global.SubmitJob(m_treeAnalyzer, "Tech Tree Analysis");
    global.RunJobs();
}
}
namespace GameCore::AI {
inline void Research::SetResearchTarget(GameCore::TechTypes tech) {
    m_researchTarget = tech;
}
}
namespace GameCore::AI {
inline void Research::AddFavoredTech(GameCore::TechTypes tech, bool favored) {
    if (m_favoredTechs.get()[static_cast<int>(tech)] != favored) {
        m_favoredTechs.edit()[static_cast<int>(tech)] = favored;
    }
}
}
namespace GameCore::AI {
inline bool Research::HasTechBoostFor(GameCore::TechTypes tech) const {
    return m_pPlayer->GetTechs().HasBoostBeenTriggered(tech);
}
}
