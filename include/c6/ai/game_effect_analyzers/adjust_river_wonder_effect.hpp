#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustRiverWonderEffect
namespace GameCore::AI {
class AdjustRiverWonderEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cbf20
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cc060
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct AdjustCostData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustRiverWonderEffect::AdjustCostData
namespace GameCore::AI {
struct AdjustRiverWonderEffect::AdjustCostData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20deda0
    AdjustCostData();
    // XP2 declaration 0x20e18b0
    virtual ~AdjustCostData();  // virtual slot 0
    GameCore::FixedPoint m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
