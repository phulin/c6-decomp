#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityPopulationYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct PopulationYieldData;
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCityPopulationYieldEffect::PopulationYieldData : public GameEffectAnalysis::AnalysisData {
    PopulationYieldData();
    ~PopulationYieldData() override;
    int m_amount;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
};

} // namespace GameCore::AI
