#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustImprovementHousingEffect
namespace GameCore::AI {
class AdjustImprovementHousingEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c6c40
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c6d30
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct ImprovementHousingData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustImprovementHousingEffect::ImprovementHousingData
namespace GameCore::AI {
struct AdjustImprovementHousingEffect::ImprovementHousingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de890
    ImprovementHousingData();
    // XP2 declaration 0x20e1530
    virtual ~ImprovementHousingData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
