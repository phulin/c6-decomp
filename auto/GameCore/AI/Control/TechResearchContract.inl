#pragma once
#include "GameCore/AI/Control/TechResearchContract.hpp"
#include "FAutoVariableAccess.inl"
inline GameCore::TechTypes GameCore::AI::Control::TechResearchContract::GetTech() const { return m_goalTech.get(); }
