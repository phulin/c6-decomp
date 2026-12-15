#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityEraTagUnitProductionEffect : public GameEffectAnalysis {
public:
    struct EraTagData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCityEraTagUnitProductionEffect::EraTagData : public GameEffectAnalysis::AnalysisData {
    EraTagData();
    ~EraTagData() override;
    EraTypes m_EraType;  // 0x8
    UnitPromotionClassTypes m_ClassTag;  // 0xc
    int m_Amount;  // 0x10
};

} // namespace GameCore::AI
