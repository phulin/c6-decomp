#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e0c00
bool GameEffectAnalysis::AnalyzeDefault(GameModifierAnalysis&, const AnalysisData*) const {
    return true;
}

// Linux XP2 RVA 0x20df110
GameEffectAnalysis::AnalysisData::AnalysisData() = default;

// Linux XP2 RVA 0x20e0c40
// Linux XP2 RVA 0x20e2340
GameEffectAnalysis::AnalysisData::~AnalysisData() = default;

} // namespace GameCore::AI
