#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AssignGamePropertyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class PropertyData;
    // XP2 declaration 0x20d0ed0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d1100
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AssignGamePropertyEffect::PropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df740
    PropertyData();
    // XP2 declaration 0x20e1d10
    // XP2 declaration 0x20e1d40
    virtual ~PropertyData();
private:
    unsigned int m_key;  // 0x8
    String::Basic m_value;  // 0x10
    String::Basic m_removeValue;  // 0x18
};

} // namespace xp2::GameCore::AI
