#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityOuterDefenseEffect : public GameEffectAnalysis {
public:
    class OuterDefenseData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustCityOuterDefenseEffect::OuterDefenseData : public GameEffectAnalysis::AnalysisData {
public:
    OuterDefenseData();
    ~OuterDefenseData() override;
private:
    friend class AdjustCityOuterDefenseEffect;
    int m_multiplier;  // 0x8
};

} // namespace GameCore::AI
