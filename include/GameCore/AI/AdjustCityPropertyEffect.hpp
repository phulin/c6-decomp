#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityPropertyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct CityPropertyData;
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCityPropertyEffect::CityPropertyData : public GameEffectAnalysis::AnalysisData {
    CityPropertyData();
    ~CityPropertyData() override;
    unsigned int m_key;  // 0x8
    int m_amount;  // 0xc
};

} // namespace GameCore::AI
