#pragma once
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
namespace GameCore::AI {
inline bool GameEffectAnalysis::AnalyzeDefault(GameModifierAnalysis&, const AnalysisData*) const {
    return true;
}
}
