#pragma once

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
inline GameEffects::ModifierSystem & GameEffects::Instance::GetModifierSystem() {
    return *m_ModifierSystem;
}
inline const GameEffects::ModifierSystem & GameEffects::Instance::GetModifierSystem() const {
    return *m_ModifierSystem;
}
inline const GameEffects::RequirementSystem & GameEffects::Instance::GetRequirementSystem() const {
    return *m_RequirementSystem;
}
inline GameCore::Game::Signals& GameEffects::Instance::GetSignals() {
    return GameCore::Context::Globals::GetGame()->GetSignals();
}
inline GameEffects::GameEventHandler & GameEffects::Instance::GetGameEventHandler() { return m_GameEventHandler; }
