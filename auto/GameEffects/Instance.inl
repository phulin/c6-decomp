#pragma once
#include "GameEffects/Instance.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Context/Globals.hpp"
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
