#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustDistrictGreatPersonEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class DistrictGppData;
    // XP2 declaration 0x20c51a0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c52f0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20c53a0
    // DWARF: virtual bool AnalyzeDefault(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData) const;
    virtual bool AnalyzeDefault(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData) const;
};

class AdjustDistrictGreatPersonEffect::DistrictGppData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de590
    DistrictGppData();
    // XP2 declaration 0x20e13b0
    virtual ~DistrictGppData();
private:
    GameCore::GreatPersonClassTypes m_gppType;  // 0x8
    GameCore::PseudoYieldTypes m_gppYieldType;  // 0xc
    int m_amount;  // 0x10
};

} // namespace xp2::GameCore::AI
