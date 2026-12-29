#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
inline GameCore::CivicTypes GameCore::AI::Control::CivicResearchContract::GetCivic() const { return m_goalCivic.get(); }
