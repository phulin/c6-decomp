#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictCreationEffect
namespace GameCore::AI {
class AdjustDistrictCreationEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c6df0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c7020
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct DistrictCreationData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictCreationEffect::DistrictCreationData
namespace GameCore::AI {
struct AdjustDistrictCreationEffect::DistrictCreationData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de8b0
    DistrictCreationData();
    // XP2 declaration 0x20e1550
    virtual ~DistrictCreationData();  // virtual slot 0
    GameCore::YieldTypes m_yield;  // offset 0x8
    GameCore::DistrictTypes m_district;  // offset 0xc
    int m_amount;  // offset 0x10
    bool m_yieldFromAppeal;  // offset 0x14
    bool m_replaceImprovement;  // offset 0x15
    GameCore::ImprovementTypes m_improvement;  // offset 0x18
};
}
#endif // XP2 scaffold
