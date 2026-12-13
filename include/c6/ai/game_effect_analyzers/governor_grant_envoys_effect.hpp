#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GovernorGrantEnvoysEffect
namespace GameCore::AI {
class GovernorGrantEnvoysEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d2610
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d2700
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct EnvoysData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GovernorGrantEnvoysEffect::EnvoysData
namespace GameCore::AI {
struct GovernorGrantEnvoysEffect::EnvoysData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dfa10
    EnvoysData();
    // XP2 declaration 0x20e1eb0
    virtual ~EnvoysData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
