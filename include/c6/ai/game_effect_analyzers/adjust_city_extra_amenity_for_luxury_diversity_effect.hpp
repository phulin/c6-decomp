#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityExtraAmenityForLuxuryDiversityEffect
namespace GameCore::AI {
class AdjustCityExtraAmenityForLuxuryDiversityEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c0a90
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c0b80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct LuxuryDiversityData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityExtraAmenityForLuxuryDiversityEffect::LuxuryDiversityData
namespace GameCore::AI {
struct AdjustCityExtraAmenityForLuxuryDiversityEffect::LuxuryDiversityData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddc60
    LuxuryDiversityData();
    // XP2 declaration 0x20e0f30
    virtual ~LuxuryDiversityData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
