#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustResourcePowerGovernorEffect
namespace GameCore::AI {
class AdjustResourcePowerGovernorEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cb990
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cba80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct ResourcePowerGovernorData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustResourcePowerGovernorEffect::ResourcePowerGovernorData
namespace GameCore::AI {
struct AdjustResourcePowerGovernorEffect::ResourcePowerGovernorData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ded00
    ResourcePowerGovernorData();
    // XP2 declaration 0x20e1870
    virtual ~ResourcePowerGovernorData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
