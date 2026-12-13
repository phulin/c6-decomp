#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingPurchaseCostEffect
namespace GameCore::AI {
class AdjustBuildingPurchaseCostEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20be480
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20be570
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct BuildingPurchaseData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingPurchaseCostEffect::BuildingPurchaseData
namespace GameCore::AI {
struct AdjustBuildingPurchaseCostEffect::BuildingPurchaseData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dd880
    BuildingPurchaseData();
    // XP2 declaration 0x20e0d50
    virtual ~BuildingPurchaseData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
