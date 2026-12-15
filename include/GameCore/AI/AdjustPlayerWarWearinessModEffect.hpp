#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustPlayerWarWearinessModEffect : public GameEffectAnalysis {
public:
    class WarWearinessData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustPlayerWarWearinessModEffect::WarWearinessData : public GameEffectAnalysis::AnalysisData {
public:
    WarWearinessData();
    ~WarWearinessData() override;
private:
    friend class AdjustPlayerWarWearinessModEffect;
    bool m_Halved;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace GameCore::AI
