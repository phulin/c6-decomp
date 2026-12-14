#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustSpaceRaceProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class AdjustSpaceRaceData;
    // XP2 declaration 0x20cc220
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cc360
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustSpaceRaceProductionEffect::AdjustSpaceRaceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dedd0
    AdjustSpaceRaceData();
    // XP2 declaration 0x20e18d0
    virtual ~AdjustSpaceRaceData();
private:
    GameCore::FixedPoint m_amount;  // 0x8
};

} // namespace xp2::GameCore::AI
