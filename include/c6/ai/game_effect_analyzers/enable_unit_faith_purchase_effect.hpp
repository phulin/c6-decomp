#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::EnableUnitFaithPurchaseEffect
namespace GameCore::AI {
class EnableUnitFaithPurchaseEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d1a30
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d1b70
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct UnitTagData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::EnableUnitFaithPurchaseEffect::UnitTagData
namespace GameCore::AI {
struct EnableUnitFaithPurchaseEffect::UnitTagData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df990
    UnitTagData();
    // XP2 declaration 0x20e1e40
    // XP2 declaration 0x20e1e70
    virtual ~UnitTagData();  // virtual slot 0
    String::Basic m_tag;  // offset 0x8
};
}
#endif // XP2 scaffold
