#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerValidBuildingEffect
namespace GameCore::AI {
class AdjustPlayerValidBuildingEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d4420
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d44f0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct ValidBuildingData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerValidBuildingEffect::ValidBuildingData
namespace GameCore::AI {
struct AdjustPlayerValidBuildingEffect::ValidBuildingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dff40
    ValidBuildingData();
    // XP2 declaration 0x20e2040
    virtual ~ValidBuildingData();  // virtual slot 0
    GameCore::BuildingTypes m_building;  // offset 0x8
};
}
#endif // XP2 scaffold
