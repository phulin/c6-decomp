#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomaticFavorPerTurnEffect
namespace GameCore::AI {
class AdjustDiplomaticFavorPerTurnEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c7670
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c7760
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct FavorPerTurnData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomaticFavorPerTurnEffect::FavorPerTurnData
namespace GameCore::AI {
struct AdjustDiplomaticFavorPerTurnEffect::FavorPerTurnData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de910
    FavorPerTurnData();
    // XP2 declaration 0x20e15b0
    virtual ~FavorPerTurnData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
