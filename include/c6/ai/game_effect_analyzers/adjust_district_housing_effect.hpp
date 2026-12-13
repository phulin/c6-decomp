#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictHousingEffect
namespace GameCore::AI {
class AdjustDistrictHousingEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c55b0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c56a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct DistrictHousingData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictHousingEffect::DistrictHousingData
namespace GameCore::AI {
struct AdjustDistrictHousingEffect::DistrictHousingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de5f0
    DistrictHousingData();
    // XP2 declaration 0x20e13f0
    virtual ~DistrictHousingData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
