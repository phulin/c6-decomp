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
