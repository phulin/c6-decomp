#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityEraTagUnitProductionEffect
namespace GameCore::AI {
class AdjustCityEraTagUnitProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20db4e0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20db650
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct EraTagData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityEraTagUnitProductionEffect::EraTagData
namespace GameCore::AI {
struct AdjustCityEraTagUnitProductionEffect::EraTagData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0ae0
    EraTagData();
    // XP2 declaration 0x20e2ab0
    virtual ~EraTagData();  // virtual slot 0
    GameCore::EraTypes m_EraType;  // offset 0x8
    GameCore::UnitPromotionClassTypes m_ClassTag;  // offset 0xc
    int m_Amount;  // offset 0x10
};
}
#endif // XP2 scaffold
