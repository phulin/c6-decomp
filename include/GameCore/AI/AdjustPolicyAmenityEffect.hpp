#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustPolicyAmenityEffect : public GameEffectAnalysis {
public:
    class PolicyAmenityData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustPolicyAmenityEffect::PolicyAmenityData : public GameEffectAnalysis::AnalysisData {
public:
    PolicyAmenityData();
    ~PolicyAmenityData() override;
private:
    friend class AdjustPolicyAmenityEffect;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
