#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustUnitRockBandTourismBomValuePeaceEffect : public GameCore::AI::GameEffectAnalysis {
    struct RockBandPeaceData;
public:
    // XP2 declaration 0x20cfc70
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cfd60
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

struct AdjustUnitRockBandTourismBomValuePeaceEffect::RockBandPeaceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20df3a0
    RockBandPeaceData();
    // XP2 declaration 0x20e1ba0
    virtual ~RockBandPeaceData();
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
