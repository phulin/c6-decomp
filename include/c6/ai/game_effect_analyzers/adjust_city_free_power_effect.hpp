#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityFreePowerEffect
namespace GameCore::AI {
class AdjustCityFreePowerEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c0c50
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c0d40
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct FreePowerData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityFreePowerEffect::FreePowerData
namespace GameCore::AI {
struct AdjustCityFreePowerEffect::FreePowerData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddc80
    FreePowerData();
    // XP2 declaration 0x20e0f50
    virtual ~FreePowerData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
