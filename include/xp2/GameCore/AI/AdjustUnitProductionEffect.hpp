#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustUnitProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class UnitProductionData;
    // XP2 declaration 0x20cf3a0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cf560
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustUnitProductionEffect::UnitProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df330
    UnitProductionData();
    // XP2 declaration 0x20e1b40
    virtual ~UnitProductionData();
private:
    GameCore::UnitTypes m_unit;  // 0x8
    GameCore::TechTypes m_requiredTech;  // 0xc
    GameCore::FixedPoint m_multiplier;  // 0x10
};

} // namespace xp2::GameCore::AI
