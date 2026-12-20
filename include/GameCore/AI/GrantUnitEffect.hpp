#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class GrantUnitEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrantUnitData;
public:
    // XP2 declaration 0x20d6420
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d6560
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

struct GrantUnitEffect::GrantUnitData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20e0180
    GrantUnitData();
    // XP2 declaration 0x20e2220
    virtual ~GrantUnitData();
    int m_amount;  // 0x8
    GameCore::UnitTypes m_unit;  // 0xc
};

} // namespace GameCore::AI
