#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustCityEraTagUnitProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class EraTagData;
    // XP2 declaration 0x20db4e0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20db650
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustCityEraTagUnitProductionEffect::EraTagData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0ae0
    EraTagData();
    // XP2 declaration 0x20e2ab0
    virtual ~EraTagData();
private:
    GameCore::EraTypes m_EraType;  // 0x8
    GameCore::UnitPromotionClassTypes m_ClassTag;  // 0xc
    int m_Amount;  // 0x10
};

} // namespace xp2::GameCore::AI
