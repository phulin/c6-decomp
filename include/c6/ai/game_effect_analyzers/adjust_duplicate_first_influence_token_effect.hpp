#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDuplicateFirstInfluenceTokenEffect
namespace GameCore::AI {
class AdjustDuplicateFirstInfluenceTokenEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d8810
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d8900
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct TokenData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDuplicateFirstInfluenceTokenEffect::TokenData
namespace GameCore::AI {
struct AdjustDuplicateFirstInfluenceTokenEffect::TokenData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0650
    TokenData();
    // XP2 declaration 0x20e2870
    virtual ~TokenData();  // virtual slot 0
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
