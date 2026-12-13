#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingYieldForDistrictEffect
namespace GameCore::AI {
class AdjustBuildingYieldForDistrictEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20bed20
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20beef0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct DistrictYieldData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingYieldForDistrictEffect::DistrictYieldData
namespace GameCore::AI {
struct AdjustBuildingYieldForDistrictEffect::DistrictYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dd8f0
    DistrictYieldData();
    // XP2 declaration 0x20e0db0
    virtual ~DistrictYieldData();  // virtual slot 0
    GameCore::DistrictTypes m_district;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
    GameCore::FixedPoint m_amount;  // offset 0x10
};
}
#endif // XP2 scaffold
