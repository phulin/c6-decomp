#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustPolicyHousingEffect : public GameEffectAnalysis {
public:
    class PolicyHousingData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustPolicyHousingEffect::PolicyHousingData : public GameEffectAnalysis::AnalysisData {
public:
    PolicyHousingData();
    ~PolicyHousingData() override;
private:
    friend class AdjustPolicyHousingEffect;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
