#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldPerGreatPersonEffect
namespace GameCore::AI {
class AdjustPlayerYieldPerGreatPersonEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d7c80
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d7e30
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct YieldChangeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldPerGreatPersonEffect::YieldChangeData
namespace GameCore::AI {
struct AdjustPlayerYieldPerGreatPersonEffect::YieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0300
    YieldChangeData();
    // XP2 declaration 0x20e2320
    virtual ~YieldChangeData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::YieldTypes m_yield;  // offset 0xc
    GameCore::ResourceTypes m_resource;  // offset 0x10
    GameCore::GreatPersonClassTypes m_gpType;  // offset 0x14
};
}
#endif // XP2 scaffold
