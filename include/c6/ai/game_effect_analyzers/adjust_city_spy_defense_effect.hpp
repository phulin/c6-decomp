#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCitySpyDefenseEffect
namespace GameCore::AI {
class AdjustCitySpyDefenseEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c2670
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c2780
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CitySpyData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCitySpyDefenseEffect::CitySpyData
namespace GameCore::AI {
struct AdjustCitySpyDefenseEffect::CitySpyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddef0
    CitySpyData();
    // XP2 declaration 0x20e1190
    virtual ~CitySpyData();  // virtual slot 0
    GameCore::FixedPoint m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
