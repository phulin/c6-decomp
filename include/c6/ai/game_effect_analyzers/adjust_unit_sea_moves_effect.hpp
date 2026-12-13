#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitSeaMovesEffect
namespace GameCore::AI {
class AdjustUnitSeaMovesEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d0020
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d0110
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct MoveData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitSeaMovesEffect::MoveData
namespace GameCore::AI {
struct AdjustUnitSeaMovesEffect::MoveData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df3c0
    MoveData();
    // XP2 declaration 0x20e1bc0
    virtual ~MoveData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
