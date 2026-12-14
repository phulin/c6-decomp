#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustUnitRockBandTourismBomValuePeaceEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class RockBandPeaceData;
    // XP2 declaration 0x20cfc70
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cfd60
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustUnitRockBandTourismBomValuePeaceEffect::RockBandPeaceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df3a0
    RockBandPeaceData();
    // XP2 declaration 0x20e1ba0
    virtual ~RockBandPeaceData();
private:
    int m_amount;  // 0x8
};

} // namespace xp2::GameCore::AI
