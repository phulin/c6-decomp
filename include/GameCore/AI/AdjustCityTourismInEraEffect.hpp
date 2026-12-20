#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityTourismInEraEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct CityTourismData;
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCityTourismInEraEffect::CityTourismData : public GameEffectAnalysis::AnalysisData {
    CityTourismData();
    ~CityTourismData() override;
    int m_multiplier;  // 0x8
    GameCore::EraTypes m_era;  // 0xc
};

} // namespace GameCore::AI
