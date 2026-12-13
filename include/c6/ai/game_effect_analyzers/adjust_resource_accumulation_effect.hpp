#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustResourceAccumulationEffect
namespace GameCore::AI {
class AdjustResourceAccumulationEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d6c60
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d6d90
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PlayerResourceAccumulationtData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustResourceAccumulationEffect::PlayerResourceAccumulationtData
namespace GameCore::AI {
struct AdjustResourceAccumulationEffect::PlayerResourceAccumulationtData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0200
    PlayerResourceAccumulationtData();
    // XP2 declaration 0x20e22a0
    virtual ~PlayerResourceAccumulationtData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::ResourceTypes eResource;  // offset 0xc
};
}
#endif // XP2 scaffold
