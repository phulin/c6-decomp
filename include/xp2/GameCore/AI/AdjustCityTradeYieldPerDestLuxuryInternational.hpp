#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustCityTradeYieldPerDestLuxuryInternational : public GameCore::AI::GameEffectAnalysis {
public:
    class CityTradeYieldChangeData;
    // XP2 declaration 0x20d81d0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d8300
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustCityTradeYieldPerDestLuxuryInternational::CityTradeYieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0340
    CityTradeYieldChangeData();
    // XP2 declaration 0x20e2370
    virtual ~CityTradeYieldChangeData();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameCore::AI
