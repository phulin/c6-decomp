#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCitySiegeProtectionEffect
namespace GameCore::AI {
class AdjustCitySiegeProtectionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c2490
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c2560
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct CitySiegeData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCitySiegeProtectionEffect::CitySiegeData
namespace GameCore::AI {
struct AdjustCitySiegeProtectionEffect::CitySiegeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dded0
    CitySiegeData();
    // XP2 declaration 0x20e1170
    virtual ~CitySiegeData();  // virtual slot 0
    bool m_protect;  // offset 0x8
};
}
#endif // XP2 scaffold
