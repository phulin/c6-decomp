#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityExtraAmenityForLuxuryDiversityEffect : public GameEffectAnalysis {
public:
    struct LuxuryDiversityData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCityExtraAmenityForLuxuryDiversityEffect::LuxuryDiversityData : public GameEffectAnalysis::AnalysisData {
    LuxuryDiversityData();
    ~LuxuryDiversityData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
