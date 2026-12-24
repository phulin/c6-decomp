#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e0c00
bool GameEffectAnalysis::AnalyzeDefault(GameModifierAnalysis&, const AnalysisData*) const {
    return true;
}

} // namespace GameCore::AI
