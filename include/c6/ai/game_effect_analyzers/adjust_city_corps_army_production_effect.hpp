#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityCorpsArmyProductionEffect
namespace GameCore::AI {
class AdjustCityCorpsArmyProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c0130
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c02d0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CorpsDiscountData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityCorpsArmyProductionEffect::CorpsDiscountData
namespace GameCore::AI {
struct AdjustCityCorpsArmyProductionEffect::CorpsDiscountData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddbc0
    CorpsDiscountData();
    // XP2 declaration 0x20e0eb0
    virtual ~CorpsDiscountData();  // virtual slot 0
    GameCore::FixedPoint m_amount;  // offset 0x8
    GameCore::DomainTypes m_domain;  // offset 0xc
};
}
#endif // XP2 scaffold
