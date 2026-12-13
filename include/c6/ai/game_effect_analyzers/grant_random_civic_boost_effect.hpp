#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantRandomCivicBoostEffect
namespace GameCore::AI {
class GrantRandomCivicBoostEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d5e20
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d5fa0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct BoostData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantRandomCivicBoostEffect::BoostData
namespace GameCore::AI {
struct GrantRandomCivicBoostEffect::BoostData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0110
    BoostData();
    // XP2 declaration 0x20e21e0
    virtual ~BoostData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::EraTypes m_startEra;  // offset 0xc
    GameCore::EraTypes m_endEra;  // offset 0x10
};
}
#endif // XP2 scaffold
