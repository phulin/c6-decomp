#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityAmenetiesEffect
namespace GameCore::AI {
class AdjustCityAmenetiesEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20bf900
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20bf9f0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CityAmenetiesData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityAmenetiesEffect::CityAmenetiesData
namespace GameCore::AI {
struct AdjustCityAmenetiesEffect::CityAmenetiesData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddb40
    CityAmenetiesData();
    // XP2 declaration 0x20e0e30
    virtual ~CityAmenetiesData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
