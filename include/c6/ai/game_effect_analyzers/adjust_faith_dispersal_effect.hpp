#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustFaithDispersalEffect
namespace GameCore::AI {
class AdjustFaithDispersalEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c7ca0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c7d90
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct FaithDispersalData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustFaithDispersalEffect::FaithDispersalData
namespace GameCore::AI {
struct AdjustFaithDispersalEffect::FaithDispersalData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de9f0
    FaithDispersalData();
    // XP2 declaration 0x20e15f0
    virtual ~FaithDispersalData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
