#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI {

class GameEffectAnalysis {
public:
    class AnalysisData;
    virtual AnalysisData* InitializeData(const GameEffects::ArgumentList&) const = 0;
    virtual bool Analyze(GameModifierAnalysis&, const AnalysisData*, AiMapChanges&) const = 0;
    virtual bool AnalyzeDefault(GameModifierAnalysis&, const AnalysisData*) const;
};

class GameEffectAnalysis::AnalysisData {
public:
    AnalysisData();
    virtual ~AnalysisData();
};

} // namespace GameCore::AI
