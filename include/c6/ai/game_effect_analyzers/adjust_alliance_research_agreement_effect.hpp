#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceResearchAgreementEffect
namespace GameCore::AI {
class AdjustAllianceResearchAgreementEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20dbfe0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20dc0d0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct AllianceResearchData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceResearchAgreementEffect::AllianceResearchData
namespace GameCore::AI {
struct AdjustAllianceResearchAgreementEffect::AllianceResearchData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0b60
    AllianceResearchData();
    // XP2 declaration 0x20e2b30
    virtual ~AllianceResearchData();  // virtual slot 0
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
