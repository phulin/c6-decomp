#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitChargesEffect
namespace GameCore::AI {
class AdjustUnitChargesEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20ccff0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cd0e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct ChargeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitChargesEffect::ChargeData
namespace GameCore::AI {
struct AdjustUnitChargesEffect::ChargeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20deed0
    ChargeData();
    // XP2 declaration 0x20e1970
    virtual ~ChargeData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
