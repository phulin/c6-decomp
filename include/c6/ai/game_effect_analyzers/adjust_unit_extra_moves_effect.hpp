#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitExtraMovesEffect
namespace GameCore::AI {
class AdjustUnitExtraMovesEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cd610
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cd700
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct MoveData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitExtraMovesEffect::MoveData
namespace GameCore::AI {
struct AdjustUnitExtraMovesEffect::MoveData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20def60
    MoveData();
    // XP2 declaration 0x20e19c0
    virtual ~MoveData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
