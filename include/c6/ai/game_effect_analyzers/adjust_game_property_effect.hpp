#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGamePropertyEffect
namespace GameCore::AI {
class AdjustGamePropertyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c60f0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c6250
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GamePropertyData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGamePropertyEffect::GamePropertyData
namespace GameCore::AI {
struct AdjustGamePropertyEffect::GamePropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de690
    GamePropertyData();
    // XP2 declaration 0x20e1490
    virtual ~GamePropertyData();  // virtual slot 0
    uint m_key;  // offset 0x8
    int m_amount;  // offset 0xc
};
}
#endif // XP2 scaffold
