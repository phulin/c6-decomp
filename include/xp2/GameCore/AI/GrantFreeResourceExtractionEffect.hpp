#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class GrantFreeResourceExtractionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class FreeResourceExtractionData;
    // XP2 declaration 0x20d51c0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d52f0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class GrantFreeResourceExtractionEffect::FreeResourceExtractionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0050
    FreeResourceExtractionData();
    // XP2 declaration 0x20e2120
    virtual ~FreeResourceExtractionData();
private:
    int m_amount;  // 0x8
    GameCore::ResourceTypes m_resource;  // 0xc
};

} // namespace xp2::GameCore::AI
