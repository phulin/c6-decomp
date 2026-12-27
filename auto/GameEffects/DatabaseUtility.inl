#pragma once
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/RequirementSystem.hpp"
namespace GameEffects {
inline DatabaseUtility::DatabaseUtility(ModifierSystem & modifierSystem, RequirementSystem & requirementSystem)
    : m_ModifierSystem(modifierSystem), m_RequirementSystem(requirementSystem) {}
}
