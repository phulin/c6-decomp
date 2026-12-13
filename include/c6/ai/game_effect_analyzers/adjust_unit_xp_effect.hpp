#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitXpEffect
namespace GameCore::AI {
class AdjustUnitXpEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20ccd60
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20ccec0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct XpData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitXpEffect::XpData
namespace GameCore::AI {
struct AdjustUnitXpEffect::XpData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dee60
    XpData();
    // XP2 declaration 0x20e1950
    virtual ~XpData();  // virtual slot 0
    GameCore::FixedPoint m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
