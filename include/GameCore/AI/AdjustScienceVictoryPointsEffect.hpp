#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustScienceVictoryPointsEffect : public GameEffectAnalysis {
    struct ScienceVictoryData;
public:
    // XP2 declaration 0x20d6f70
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20d7060
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustScienceVictoryPointsEffect::ScienceVictoryData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20e02a0
    ScienceVictoryData();
    // XP2 declaration 0x20e22c0
    ~ScienceVictoryData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
