#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::PlayerSuzerainFavorMultiplierEffect
namespace GameCore::AI {
class PlayerSuzerainFavorMultiplierEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20cac20
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20cad10
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct SuzerainFavorMultiplierFavorData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerSuzerainFavorMultiplierEffect::SuzerainFavorMultiplierFavorData
namespace GameCore::AI {
struct PlayerSuzerainFavorMultiplierEffect::SuzerainFavorMultiplierFavorData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dec10
    SuzerainFavorMultiplierFavorData();
    // XP2 declaration 0x20e17d0
    virtual ~SuzerainFavorMultiplierFavorData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
