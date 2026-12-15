#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityEntertainmentEffect : public GameEffectAnalysis {
public:
    struct EntertainmentData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCityEntertainmentEffect::EntertainmentData : public GameEffectAnalysis::AnalysisData {
    EntertainmentData();
    ~EntertainmentData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
