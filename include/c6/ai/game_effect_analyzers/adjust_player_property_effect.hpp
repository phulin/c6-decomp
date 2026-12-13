#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerPropertyEffect
namespace GameCore::AI {
class AdjustPlayerPropertyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20ca530
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20ca690
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PlayerPropertyData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerPropertyEffect::PlayerPropertyData
namespace GameCore::AI {
struct AdjustPlayerPropertyEffect::PlayerPropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20deb80
    PlayerPropertyData();
    // XP2 declaration 0x20e1750
    virtual ~PlayerPropertyData();  // virtual slot 0
    uint m_key;  // offset 0x8
    int m_amount;  // offset 0xc
};
}
#endif // XP2 scaffold
