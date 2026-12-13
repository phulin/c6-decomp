#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantHeroEffect
namespace GameCore::AI {
class GrantHeroEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d1590
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d16a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct HeroData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantHeroEffect::HeroData
namespace GameCore::AI {
struct GrantHeroEffect::HeroData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df950
    HeroData();
    // XP2 declaration 0x20e1e00
    virtual ~HeroData();  // virtual slot 0
    GameCore::HeroClassTypes m_heroType;  // offset 0x8
    GameCore::BuildingTypes m_building;  // offset 0xc
};
}
#endif // XP2 scaffold
