#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerDistrictPilliageModEffect
namespace GameCore::AI {
class AdjustPlayerDistrictPilliageModEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20da2a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20da390
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PillageModData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerDistrictPilliageModEffect::PillageModData
namespace GameCore::AI {
struct AdjustPlayerDistrictPilliageModEffect::PillageModData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e08b0
    PillageModData();
    // XP2 declaration 0x20e29d0
    virtual ~PillageModData();  // virtual slot 0
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
