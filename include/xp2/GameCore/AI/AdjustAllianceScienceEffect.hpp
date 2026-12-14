#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustAllianceScienceEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class AllianceScienceData;
    // XP2 declaration 0x20dc1c0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20dc2b0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustAllianceScienceEffect::AllianceScienceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0b80
    AllianceScienceData();
    // XP2 declaration 0x20e2b50
    virtual ~AllianceScienceData();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameCore::AI
