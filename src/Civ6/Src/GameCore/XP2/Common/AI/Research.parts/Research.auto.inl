#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
