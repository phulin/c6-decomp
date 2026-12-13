#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitGrantExperienceEffect
namespace GameCore::AI {
class AdjustUnitGrantExperienceEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cdd60
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cde80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct XpData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitGrantExperienceEffect::XpData
namespace GameCore::AI {
struct AdjustUnitGrantExperienceEffect::XpData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df0e0
    XpData();
    // XP2 declaration 0x20e1a40
    virtual ~XpData();  // virtual slot 0
    GameCore::FixedPoint m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
