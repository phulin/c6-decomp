#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantFreeResourceVisibilityEffect
namespace GameCore::AI {
class GrantFreeResourceVisibilityEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d53d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d54a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct FreeResourceVisbilityData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantFreeResourceVisibilityEffect::FreeResourceVisbilityData
namespace GameCore::AI {
struct GrantFreeResourceVisibilityEffect::FreeResourceVisbilityData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0070
    FreeResourceVisbilityData();
    // XP2 declaration 0x20e2140
    virtual ~FreeResourceVisbilityData();  // virtual slot 0
    GameCore::ResourceTypes m_resource;  // offset 0x8
};
}
#endif // XP2 scaffold
