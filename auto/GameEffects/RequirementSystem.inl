#pragma once
#include "GameEffects/RequirementSystem.hpp"
namespace GameEffects {
inline void RequirementSystem::ClearAllRequirementDefinitions() {
    m_RequirementDefinitions.clear();
}
}
namespace GameEffects {
inline void RequirementSystem::ClearAllRequirementSetDefinitions() {
    m_RequirementSetDefinitions.clear();
}
}
namespace GameEffects {
inline void RequirementSystem::AddTemporaryRequirement(GameEffects::RequirementReference req) {
    m_TemporaryRequirements.push_back(std::move(req));
}
}
namespace GameEffects {
inline void RequirementSystem::ReleaseTemporaryRequirements() {
    m_TemporaryRequirements.clear();
}
}
namespace GameEffects {
inline void RequirementSystem::ReserveTemporaryRequirements(uint32_t count) {
    m_TemporaryRequirements.reserve(count);
}
}
