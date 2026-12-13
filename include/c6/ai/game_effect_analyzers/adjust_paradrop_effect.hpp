#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustParadropEffect
namespace GameCore::AI {
class AdjustParadropEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cec00
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cecc0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct ParadropData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustParadropEffect::ParadropData
namespace GameCore::AI {
struct AdjustParadropEffect::ParadropData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df1b0
    ParadropData();
    // XP2 declaration 0x20e1ac0
    virtual ~ParadropData();  // virtual slot 0
    bool m_paradrop;  // offset 0x8
};
}
#endif // XP2 scaffold
