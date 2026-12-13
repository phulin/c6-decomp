#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantFaithFromHarvest
namespace GameCore::AI {
class GrantFaithFromHarvest : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d56a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d5790
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct FaithData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantFaithFromHarvest::FaithData
namespace GameCore::AI {
struct GrantFaithFromHarvest::FaithData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e00b0
    FaithData();
    // XP2 declaration 0x20e2180
    virtual ~FaithData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
