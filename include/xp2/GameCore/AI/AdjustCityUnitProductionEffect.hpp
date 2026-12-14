#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustCityUnitProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class CityUnitsData;
    // XP2 declaration 0x20bf380
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bf540
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustCityUnitProductionEffect::CityUnitsData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddaf0
    CityUnitsData();
    // XP2 declaration 0x20e0df0
    virtual ~CityUnitsData();
private:
    GameCore::FixedPoint m_amount;  // 0x8
    GameCore::EraTypes m_startEra;  // 0xc
    GameCore::EraTypes m_endEra;  // 0x10
};

} // namespace xp2::GameCore::AI
