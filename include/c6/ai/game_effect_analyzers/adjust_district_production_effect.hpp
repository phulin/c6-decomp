#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictProductionEffect
namespace GameCore::AI {
class AdjustDistrictProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d85d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d8700
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct DistrictProductionData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictProductionEffect::DistrictProductionData
namespace GameCore::AI {
struct AdjustDistrictProductionEffect::DistrictProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0630
    DistrictProductionData();
    // XP2 declaration 0x20e2850
    virtual ~DistrictProductionData();  // virtual slot 0
    GameCore::DistrictTypes DistrictType;  // offset 0x8
    int ProductionModifier;  // offset 0xc
};
}
#endif // XP2 scaffold
