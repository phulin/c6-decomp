#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldPerToken
namespace GameCore::AI {
class AdjustPlayerYieldPerToken : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d9e00
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d9f30
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PlayerYieldData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldPerToken::PlayerYieldData
namespace GameCore::AI {
struct AdjustPlayerYieldPerToken::PlayerYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0860
    PlayerYieldData();
    // XP2 declaration 0x20e2990
    virtual ~PlayerYieldData();  // virtual slot 0
    GameCore::YieldTypes m_Yield;  // offset 0x8
    int m_amount;  // offset 0xc
};
}
#endif // XP2 scaffold
