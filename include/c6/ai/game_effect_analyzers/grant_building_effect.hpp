#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantBuildingEffect
namespace GameCore::AI {
class GrantBuildingEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d4840
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d4910
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GrantBuildingData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantBuildingEffect::GrantBuildingData
namespace GameCore::AI {
struct GrantBuildingEffect::GrantBuildingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dff80
    GrantBuildingData();
    // XP2 declaration 0x20e2080
    virtual ~GrantBuildingData();  // virtual slot 0
    GameCore::BuildingTypes m_building;  // offset 0x8
};
}
#endif // XP2 scaffold
