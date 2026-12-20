#include "GameCore/AI/GameRequirementSetAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e43e0
GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(const GameCore::AI::GameRequirementSetAnalyzer & rhs) {
    *this = rhs;
}

// Linux XP2 RVA 0x20e44c0
GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(GameCore::AI::GameRequirementSetAnalyzer && rhs) {
    *this = std::move(rhs);
}

// Linux XP2 RVA 0x20e4530
GameRequirementSetAnalyzer::~GameRequirementSetAnalyzer() {
    for (auto& info : m_requirements) {
        delete info.Data;
        info.Data = nullptr;
    }
}

// Linux XP2 RVA 0x20eb0a0
GameRequirementSetAnalyzer::RequirementInfo::RequirementInfo()
    : Requirement(nullptr), Data(nullptr), InvertResult(false) {}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20e4430
GameCore::AI::GameRequirementSetAnalyzer & GameRequirementSetAnalyzer::operator=(const GameCore::AI::GameRequirementSetAnalyzer & rhs) {
    if (this == &rhs) return *this;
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

// Linux XP2 RVA 0x20e4510
GameCore::AI::GameRequirementSetAnalyzer & GameRequirementSetAnalyzer::operator=(GameCore::AI::GameRequirementSetAnalyzer && rhs) {
    m_setType = rhs.m_setType;
    m_requirements = std::move(rhs.m_requirements);
    return *this;
}

} // namespace GameCore::AI
