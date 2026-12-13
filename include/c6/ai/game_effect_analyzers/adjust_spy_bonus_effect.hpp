#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustSpyBonusEffect
namespace GameCore::AI {
class AdjustSpyBonusEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d8f90
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d90c0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct SpyBonusData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustSpyBonusEffect::SpyBonusData
namespace GameCore::AI {
struct AdjustSpyBonusEffect::SpyBonusData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e06d0
    SpyBonusData();
    // XP2 declaration 0x20e28d0
    virtual ~SpyBonusData();  // virtual slot 0
    bool m_Offense;  // offset 0x8
    int m_Amount;  // offset 0xc
};
}
#endif // XP2 scaffold
