#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantFreeResourceExtractionEffect
namespace GameCore::AI {
class GrantFreeResourceExtractionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d51c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d52f0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct FreeResourceExtractionData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantFreeResourceExtractionEffect::FreeResourceExtractionData
namespace GameCore::AI {
struct GrantFreeResourceExtractionEffect::FreeResourceExtractionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0050
    FreeResourceExtractionData();
    // XP2 declaration 0x20e2120
    virtual ~FreeResourceExtractionData();  // virtual slot 0
    int m_amount;  // offset 0x8
    GameCore::ResourceTypes m_resource;  // offset 0xc
};
}
#endif // XP2 scaffold
