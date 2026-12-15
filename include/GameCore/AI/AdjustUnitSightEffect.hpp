#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustUnitSightEffect : public GameEffectAnalysis {
public:
    class SightData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustUnitSightEffect::SightData : public GameEffectAnalysis::AnalysisData {
public:
    SightData();
    ~SightData() override;
private:
    friend class AdjustUnitSightEffect;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
