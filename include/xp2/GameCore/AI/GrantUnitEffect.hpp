#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class GrantUnitEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class GrantUnitData;
    // XP2 declaration 0x20d6420
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d6560
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class GrantUnitEffect::GrantUnitData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0180
    GrantUnitData();
    // XP2 declaration 0x20e2220
    virtual ~GrantUnitData();
private:
    int m_amount;  // 0x8
    GameCore::UnitTypes m_unit;  // 0xc
};

} // namespace xp2::GameCore::AI
