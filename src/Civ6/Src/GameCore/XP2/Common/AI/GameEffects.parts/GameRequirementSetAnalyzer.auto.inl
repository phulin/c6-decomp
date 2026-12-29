#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
namespace GameCore::AI {
inline GameCore::AI::GameRequirementSetAnalyzer & GameRequirementSetAnalyzer::operator=(const GameCore::AI::GameRequirementSetAnalyzer & rhs) {
    m_setType = rhs.m_setType;
    // XP2 appends clones and leaves each new inversion flag at its default.
    m_requirements.reserve(rhs.m_requirements.size());
    for (const auto& source : rhs.m_requirements) {
        auto& info = m_requirements.emplace_back();
        info.Requirement = source.Requirement;
        info.Data = info.Requirement->clone(source.Data);
    }
    return *this;
}
}
namespace GameCore::AI {
inline GameCore::AI::GameRequirementSetAnalyzer & GameRequirementSetAnalyzer::operator=(GameCore::AI::GameRequirementSetAnalyzer && rhs) {
    m_setType = rhs.m_setType;
    m_requirements = std::move(rhs.m_requirements);
    return *this;
}
}
namespace GameCore::AI {
inline GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(
    const GameCore::AI::GameRequirementSetAnalyzer& rhs)
    : m_setType(TestType::ALL) {
    *this = rhs;
}
}
