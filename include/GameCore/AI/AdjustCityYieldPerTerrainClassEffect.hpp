#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityYieldPerTerrainClassEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class YieldTerrainClassData;
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustCityYieldPerTerrainClassEffect::YieldTerrainClassData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    YieldTerrainClassData();
    ~YieldTerrainClassData() override;
    int m_amount;  // 0x8
    GameCore::ImprovementTypes m_improvement;  // 0xc
    GameCore::YieldTypes m_yield;  // 0x10
};

} // namespace GameCore::AI
