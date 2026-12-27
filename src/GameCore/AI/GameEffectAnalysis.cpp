#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "au/GameCore/AI/GameEffectAnalysis.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e0c00
bool GameEffectAnalysis::AnalyzeDefault(GameModifierAnalysis&, const AnalysisData*) const {
    return true;
}

} // namespace GameCore::AI
