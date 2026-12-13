#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::PlayerTokenForTradeRouteEffect
namespace GameCore::AI {
class PlayerTokenForTradeRouteEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cadf0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20caee0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PlayerTokenForTradeRouteData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerTokenForTradeRouteEffect::PlayerTokenForTradeRouteData
namespace GameCore::AI {
struct PlayerTokenForTradeRouteEffect::PlayerTokenForTradeRouteData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dec30
    PlayerTokenForTradeRouteData();
    // XP2 declaration 0x20e17f0
    virtual ~PlayerTokenForTradeRouteData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
