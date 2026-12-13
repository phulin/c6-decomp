#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantFaithFromFeature
namespace GameCore::AI {
class GrantFaithFromFeature : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d5830
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d5920
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct FaithData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantFaithFromFeature::FaithData
namespace GameCore::AI {
struct GrantFaithFromFeature::FaithData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e00d0
    FaithData();
    // XP2 declaration 0x20e21a0
    virtual ~FaithData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
