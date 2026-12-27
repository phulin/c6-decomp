#pragma once
#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "FAutoVariableAccess.inl"
inline GameCore::CivicTypes GameCore::AI::Control::CivicResearchContract::GetCivic() const { return m_goalCivic.get(); }
