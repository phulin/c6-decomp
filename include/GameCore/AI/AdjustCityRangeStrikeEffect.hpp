#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityRangeStrikeEffect : public GameEffectAnalysis {
public:
    class CityRangeStrikeData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustCityRangeStrikeEffect::CityRangeStrikeData : public GameEffectAnalysis::AnalysisData {
public:
    CityRangeStrikeData();
    ~CityRangeStrikeData() override;
private:
    friend class AdjustCityRangeStrikeEffect;
    int m_multiplier;  // 0x8
};

} // namespace GameCore::AI
