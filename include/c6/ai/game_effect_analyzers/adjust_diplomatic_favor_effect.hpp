#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomaticFavorEffect
namespace GameCore::AI {
class AdjustDiplomaticFavorEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c74b0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c75a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PlayerFavorData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomaticFavorEffect::PlayerFavorData
namespace GameCore::AI {
struct AdjustDiplomaticFavorEffect::PlayerFavorData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de8f0
    PlayerFavorData();
    // XP2 declaration 0x20e1590
    virtual ~PlayerFavorData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
