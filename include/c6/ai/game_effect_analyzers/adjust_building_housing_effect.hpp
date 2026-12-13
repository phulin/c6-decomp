#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingHousingEffect
namespace GameCore::AI {
class AdjustBuildingHousingEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d3470
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d3560
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct HousingAdjustmentData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingHousingEffect::HousingAdjustmentData
namespace GameCore::AI {
struct AdjustBuildingHousingEffect::HousingAdjustmentData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dfd60
    HousingAdjustmentData();
    // XP2 declaration 0x20e1f80
    virtual ~HousingAdjustmentData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
