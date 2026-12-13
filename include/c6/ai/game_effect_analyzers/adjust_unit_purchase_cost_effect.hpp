#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitPurchaseCostEffect
namespace GameCore::AI {
class AdjustUnitPurchaseCostEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cf820
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cf910
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct UnitPurchaseData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitPurchaseCostEffect::UnitPurchaseData
namespace GameCore::AI {
struct AdjustUnitPurchaseCostEffect::UnitPurchaseData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df360
    UnitPurchaseData();
    // XP2 declaration 0x20e1b60
    virtual ~UnitPurchaseData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
