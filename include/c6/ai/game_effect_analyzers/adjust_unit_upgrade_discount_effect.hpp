#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitUpgradeDiscountEffect
namespace GameCore::AI {
class AdjustUnitUpgradeDiscountEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20ce640
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20ce770
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct DiscountData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitUpgradeDiscountEffect::DiscountData
namespace GameCore::AI {
struct AdjustUnitUpgradeDiscountEffect::DiscountData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df140
    DiscountData();
    // XP2 declaration 0x20e1a80
    virtual ~DiscountData();  // virtual slot 0
    GameCore::FixedPoint m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
