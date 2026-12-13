#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomaticBuildingFavorPerTurnEffect
namespace GameCore::AI {
class AdjustDiplomaticBuildingFavorPerTurnEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c71b0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c72e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct BuildingFavorPerTurnData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomaticBuildingFavorPerTurnEffect::BuildingFavorPerTurnData
namespace GameCore::AI {
struct AdjustDiplomaticBuildingFavorPerTurnEffect::BuildingFavorPerTurnData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de8d0
    BuildingFavorPerTurnData();
    // XP2 declaration 0x20e1570
    virtual ~BuildingFavorPerTurnData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::BuildingTypes m_building;  // offset 0xc
};
}
#endif // XP2 scaffold
