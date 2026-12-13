#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AddReligiousBuildingMultEffect
namespace GameCore::AI {
class AddReligiousBuildingMultEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20bd8c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20bd990
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct BuildingData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AddReligiousBuildingMultEffect::BuildingData
namespace GameCore::AI {
struct AddReligiousBuildingMultEffect::BuildingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dd630
    BuildingData();
    // XP2 declaration 0x20e0cf0
    virtual ~BuildingData();  // virtual slot 0
    int m_amount;  // offset 0x8
    bool m_founderOnly;  // offset 0xc
    GameCore::YieldTypes m_yield;  // offset 0x10
};
}
#endif // XP2 scaffold
