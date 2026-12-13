#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GovernorIncreaseEnvoysEffect
namespace GameCore::AI {
class GovernorIncreaseEnvoysEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d27e0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d2920
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct EnvoysData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GovernorIncreaseEnvoysEffect::EnvoysData
namespace GameCore::AI {
struct GovernorIncreaseEnvoysEffect::EnvoysData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dfa30
    EnvoysData();
    // XP2 declaration 0x20e1ed0
    virtual ~EnvoysData();  // virtual slot 0
    GameCore::FixedPoint m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
