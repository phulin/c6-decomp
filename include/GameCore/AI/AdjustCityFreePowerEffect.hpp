#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityFreePowerEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class FreePowerData;
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustCityFreePowerEffect::FreePowerData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    FreePowerData();
    ~FreePowerData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
