#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustPlayerYieldPerTributaryModEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct YieldChangeData;
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustPlayerYieldPerTributaryModEffect::YieldChangeData : public GameEffectAnalysis::AnalysisData {
    YieldChangeData();
    ~YieldChangeData() override;
    GameCore::FixedPoint m_multiplier;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
};

} // namespace GameCore::AI
