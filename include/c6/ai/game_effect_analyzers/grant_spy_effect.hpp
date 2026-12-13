#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantSpyEffect
namespace GameCore::AI {
class GrantSpyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d6280
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d6370
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct SpyData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantSpyEffect::SpyData
namespace GameCore::AI {
struct GrantSpyEffect::SpyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0160
    SpyData();
    // XP2 declaration 0x20e2200
    virtual ~SpyData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
