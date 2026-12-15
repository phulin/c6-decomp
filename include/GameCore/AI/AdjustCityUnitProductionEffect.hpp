#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityUnitProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct CityUnitsData;
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCityUnitProductionEffect::CityUnitsData : public GameEffectAnalysis::AnalysisData {
    CityUnitsData();
    ~CityUnitsData() override;
    GameCore::FixedPoint m_amount;  // 0x8
    GameCore::EraTypes m_startEra;  // 0xc
    GameCore::EraTypes m_endEra;  // 0x10
};

} // namespace GameCore::AI
