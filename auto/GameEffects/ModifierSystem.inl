#pragma once
#include "GameEffects/ModifierSystem.hpp"
inline int GameEffects::ModifierSystem::GetNextModifierId() const { return m_nextModifierId; }
inline void GameEffects::ModifierSystem::SetNextModifierId(int value) { this->m_nextModifierId = value; }
inline GameEffects::ModifierLibrary & GameEffects::ModifierSystem::GetLibrary() { return m_ModifierLibrary; }
inline void GameEffects::ModifierSystem::ClearAllModifierDefinitions() {
    m_ModifierDefinitions.clear();
}
