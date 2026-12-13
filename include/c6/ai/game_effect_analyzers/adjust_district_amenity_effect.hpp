#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictAmenityEffect
namespace GameCore::AI {
class AdjustDistrictAmenityEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c5020
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c5110
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct DistrictAmenityData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictAmenityEffect::DistrictAmenityData
namespace GameCore::AI {
struct AdjustDistrictAmenityEffect::DistrictAmenityData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de480
    DistrictAmenityData();
    // XP2 declaration 0x20e1390
    virtual ~DistrictAmenityData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
