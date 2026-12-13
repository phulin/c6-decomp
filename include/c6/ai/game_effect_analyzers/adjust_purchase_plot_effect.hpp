#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPurchasePlotEffect
namespace GameCore::AI {
class AdjustPurchasePlotEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d6a60
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d6b50
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PurchasePlotData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPurchasePlotEffect::PurchasePlotData
namespace GameCore::AI {
struct AdjustPurchasePlotEffect::PurchasePlotData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e01e0
    PurchasePlotData();
    // XP2 declaration 0x20e2280
    virtual ~PurchasePlotData();  // virtual slot 0
    int m_multiplier;  // offset 0x8
};
}
#endif // XP2 scaffold
