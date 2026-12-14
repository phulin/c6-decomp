#pragma once

#include "xp2/types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustParadropEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class ParadropData;
    // XP2 declaration 0x20cec00
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cecc0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustParadropEffect::ParadropData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df1b0
    ParadropData();
    // XP2 declaration 0x20e1ac0
    virtual ~ParadropData();
private:
    bool m_paradrop;  // 0x8
};

} // namespace GameCore::AI
