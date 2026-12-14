#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class GrantRandomCivicBoostEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class BoostData;
    // XP2 declaration 0x20d5e20
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d5fa0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class GrantRandomCivicBoostEffect::BoostData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0110
    BoostData();
    // XP2 declaration 0x20e21e0
    virtual ~BoostData();
private:
    int m_amount;  // 0x8
    GameCore::EraTypes m_startEra;  // 0xc
    GameCore::EraTypes m_endEra;  // 0x10
};

} // namespace xp2::GameCore::AI
