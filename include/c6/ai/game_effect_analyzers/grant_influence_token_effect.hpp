#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantInfluenceTokenEffect
namespace GameCore::AI {
class GrantInfluenceTokenEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d54f0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d55e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GrantInfluenceTokenData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantInfluenceTokenEffect::GrantInfluenceTokenData
namespace GameCore::AI {
struct GrantInfluenceTokenEffect::GrantInfluenceTokenData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0090
    GrantInfluenceTokenData();
    // XP2 declaration 0x20e2160
    virtual ~GrantInfluenceTokenData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
