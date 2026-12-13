#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustRiverDistrictEffect
namespace GameCore::AI {
class AdjustRiverDistrictEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cbc10
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cbd50
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct AdjustCostData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustRiverDistrictEffect::AdjustCostData
namespace GameCore::AI {
struct AdjustRiverDistrictEffect::AdjustCostData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ded60
    AdjustCostData();
    // XP2 declaration 0x20e1890
    virtual ~AdjustCostData();  // virtual slot 0
    GameCore::FixedPoint m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
