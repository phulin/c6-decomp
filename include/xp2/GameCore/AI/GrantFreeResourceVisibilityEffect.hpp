#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class GrantFreeResourceVisibilityEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class FreeResourceVisbilityData;
    // XP2 declaration 0x20d53d0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d54a0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class GrantFreeResourceVisibilityEffect::FreeResourceVisbilityData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0070
    FreeResourceVisbilityData();
    // XP2 declaration 0x20e2140
    virtual ~FreeResourceVisbilityData();
private:
    GameCore::ResourceTypes m_resource;  // 0x8
};

} // namespace xp2::GameCore::AI
