#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTechBoostEffect
namespace GameCore::AI {
class AdjustTechBoostEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c4d20
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c4e10
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct ExtraBoostData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTechBoostEffect::ExtraBoostData
namespace GameCore::AI {
struct AdjustTechBoostEffect::ExtraBoostData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de410
    ExtraBoostData();
    // XP2 declaration 0x20e1350
    virtual ~ExtraBoostData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
