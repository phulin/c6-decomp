#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
inline GameCore::TechTypes GameCore::AI::Control::TechResearchContract::GetTech() const { return m_goalTech.get(); }
