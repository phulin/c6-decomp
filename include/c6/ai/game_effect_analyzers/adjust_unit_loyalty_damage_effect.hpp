#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitLoyaltyDamageEffect
namespace GameCore::AI {
class AdjustUnitLoyaltyDamageEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cd880
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cd970
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct DamageData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitLoyaltyDamageEffect::DamageData
namespace GameCore::AI {
struct AdjustUnitLoyaltyDamageEffect::DamageData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20def90
    DamageData();
    // XP2 declaration 0x20e19e0
    virtual ~DamageData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
