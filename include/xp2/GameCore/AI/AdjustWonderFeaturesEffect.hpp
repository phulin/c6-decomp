#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustWonderFeaturesEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class WonderFeatureData;
    // XP2 declaration 0x20d08d0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d09a0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustWonderFeaturesEffect::WonderFeatureData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df660
    WonderFeatureData();
    // XP2 declaration 0x20e1c50
    virtual ~WonderFeatureData();
private:
    GameCore::BuildingTypes m_building;  // 0x8
    GameCore::FeatureTypes m_feature;  // 0xc
};

} // namespace xp2::GameCore::AI
