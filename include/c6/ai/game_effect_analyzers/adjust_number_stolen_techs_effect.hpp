#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustNumberStolenTechsEffect
namespace GameCore::AI {
class AdjustNumberStolenTechsEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d91d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d92c0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct SpyBonusData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustNumberStolenTechsEffect::SpyBonusData
namespace GameCore::AI {
struct AdjustNumberStolenTechsEffect::SpyBonusData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e06f0
    SpyBonusData();
    // XP2 declaration 0x20e28f0
    virtual ~SpyBonusData();  // virtual slot 0
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
