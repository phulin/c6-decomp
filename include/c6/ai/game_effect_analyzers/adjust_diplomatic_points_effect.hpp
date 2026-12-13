#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomaticPointsEffect
namespace GameCore::AI {
class AdjustDiplomaticPointsEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c7870
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c7960
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct DiploPointsData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomaticPointsEffect::DiploPointsData
namespace GameCore::AI {
struct AdjustDiplomaticPointsEffect::DiploPointsData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de930
    DiploPointsData();
    // XP2 declaration 0x20e15d0
    virtual ~DiploPointsData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
