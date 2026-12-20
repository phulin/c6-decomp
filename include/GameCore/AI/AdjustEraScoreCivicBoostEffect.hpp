#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustEraScoreCivicBoostEffect : public GameEffectAnalysis {
    struct EraScoreData;
public:
    // XP2 declaration 0x20d3d30
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20d3e20
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustEraScoreCivicBoostEffect::EraScoreData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20dfdc0
    EraScoreData();
    // XP2 declaration 0x20e1fe0
    ~EraScoreData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
