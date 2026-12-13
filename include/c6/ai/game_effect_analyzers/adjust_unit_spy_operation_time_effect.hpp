#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitSpyOperationTimeEffect
namespace GameCore::AI {
class AdjustUnitSpyOperationTimeEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20db050
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20db180
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct OperationData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitSpyOperationTimeEffect::OperationData
namespace GameCore::AI {
struct AdjustUnitSpyOperationTimeEffect::OperationData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0aa0
    OperationData();
    // XP2 declaration 0x20e2a70
    virtual ~OperationData();  // virtual slot 0
    GameCore::UnitOperationTypes opType;  // offset 0x8
    int m_Amount;  // offset 0xc
};
}
#endif // XP2 scaffold
