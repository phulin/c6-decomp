#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAlliancePlayerStrengthEffect
namespace GameCore::AI {
class AdjustAlliancePlayerStrengthEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20dbdb0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20dbea0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct AllianceStrengthData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAlliancePlayerStrengthEffect::AllianceStrengthData
namespace GameCore::AI {
struct AdjustAlliancePlayerStrengthEffect::AllianceStrengthData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0b40
    AllianceStrengthData();
    // XP2 declaration 0x20e2b10
    virtual ~AllianceStrengthData();  // virtual slot 0
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
