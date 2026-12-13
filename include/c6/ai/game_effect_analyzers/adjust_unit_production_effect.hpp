#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitProductionEffect
namespace GameCore::AI {
class AdjustUnitProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cf3a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cf560
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct UnitProductionData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitProductionEffect::UnitProductionData
namespace GameCore::AI {
struct AdjustUnitProductionEffect::UnitProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df330
    UnitProductionData();
    // XP2 declaration 0x20e1b40
    virtual ~UnitProductionData();  // virtual slot 0
    GameCore::UnitTypes m_unit;  // offset 0x8
    GameCore::TechTypes m_requiredTech;  // offset 0xc
    GameCore::FixedPoint m_multiplier;  // offset 0x10
};
}
#endif // XP2 scaffold
