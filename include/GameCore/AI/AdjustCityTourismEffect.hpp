#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityTourismEffect : public GameEffectAnalysis {
public:
    struct CityTourismData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCityTourismEffect::CityTourismData : public GameEffectAnalysis::AnalysisData {
    CityTourismData();
    ~CityTourismData() override;
    GameCore::FixedPoint m_multiplier;  // 0x8
    GameCore::ImprovementTypes m_improvement;  // 0xc
    GameCore::GreatWorkObjectTypes m_greatWorkType;  // 0x10
    bool m_effectsWonders;  // 0x14
};

} // namespace GameCore::AI
