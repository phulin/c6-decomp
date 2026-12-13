#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityPropertyEffect
namespace GameCore::AI {
class AdjustCityPropertyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c1f80
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c20e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityPropertyData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityPropertyEffect::CityPropertyData
namespace GameCore::AI {
struct AdjustCityPropertyEffect::CityPropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dde50
    CityPropertyData();
    // XP2 declaration 0x20e1110
    virtual ~CityPropertyData();  // virtual slot 0
    uint m_key;  // offset 0x8
    int m_amount;  // offset 0xc
};
}
#endif // XP2 scaffold
