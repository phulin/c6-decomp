#pragma once

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
inline GameCore::DomainTypes GameCore::Unit::CInstance::GetDomain() const { return m_eDomain.get(); }
inline GameCore::UnitActivityTypes GameCore::Unit::CInstance::GetActivityType() const { return m_eActivity.get(); }
inline GameCore::UnitAutomateTypes GameCore::Unit::CInstance::GetAutomateType() const { return m_eAutomation.get(); }
inline bool GameCore::Unit::CInstance::IsDelayedDeath() const { return m_bDelayedDeath.get(); }
namespace GameCore::Unit {
inline bool CInstance::IsAutomated() const {
    return m_eAutomation != UnitAutomateTypes::NO_AUTOMATE;
}
}
