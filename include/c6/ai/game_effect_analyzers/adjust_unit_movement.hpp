#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitMovement
namespace GameCore::AI {
class AdjustUnitMovement : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20ce3b0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20ce490
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct MoveData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitMovement::MoveData
namespace GameCore::AI {
struct AdjustUnitMovement::MoveData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df120
    MoveData();
    // XP2 declaration 0x20e1a60
    virtual ~MoveData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
