#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityUnitDomainProductionEffect
namespace GameCore::AI {
class AdjustCityUnitDomainProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20bf690
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20bf7e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityUnitsDomainData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityUnitDomainProductionEffect::CityUnitsDomainData
namespace GameCore::AI {
struct AdjustCityUnitDomainProductionEffect::CityUnitsDomainData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddb20
    CityUnitsDomainData();
    // XP2 declaration 0x20e0e10
    virtual ~CityUnitsDomainData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::DomainTypes m_domain;  // offset 0xc
};
}
#endif // XP2 scaffold
