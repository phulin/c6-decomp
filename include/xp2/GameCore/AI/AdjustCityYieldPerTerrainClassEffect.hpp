#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustCityYieldPerTerrainClassEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class YieldTerrainClassData;
    // XP2 declaration 0x20c4870
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c49f0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustCityYieldPerTerrainClassEffect::YieldTerrainClassData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de3b0
    YieldTerrainClassData();
    // XP2 declaration 0x20e1310
    virtual ~YieldTerrainClassData();
private:
    int m_amount;  // 0x8
    GameCore::ImprovementTypes m_improvement;  // 0xc
    GameCore::YieldTypes m_yield;  // 0x10
};

} // namespace xp2::GameCore::AI
