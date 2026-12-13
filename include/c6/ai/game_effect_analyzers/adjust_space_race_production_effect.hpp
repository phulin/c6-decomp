#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustSpaceRaceProductionEffect
namespace GameCore::AI {
class AdjustSpaceRaceProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cc220
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cc360
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct AdjustSpaceRaceData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustSpaceRaceProductionEffect::AdjustSpaceRaceData
namespace GameCore::AI {
struct AdjustSpaceRaceProductionEffect::AdjustSpaceRaceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dedd0
    AdjustSpaceRaceData();
    // XP2 declaration 0x20e18d0
    virtual ~AdjustSpaceRaceData();  // virtual slot 0
    GameCore::FixedPoint m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
