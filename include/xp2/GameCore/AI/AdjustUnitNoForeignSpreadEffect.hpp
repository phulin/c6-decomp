#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustUnitNoForeignSpreadEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class ForeignSpreadData;
    // XP2 declaration 0x20da5d0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20da6a0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustUnitNoForeignSpreadEffect::ForeignSpreadData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e08e0
    ForeignSpreadData();
    // XP2 declaration 0x20e29f0
    virtual ~ForeignSpreadData();
private:
    bool m_noSpread;  // 0x8
};

} // namespace xp2::GameCore::AI
