#pragma once

#include "String/Basic.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class EnableUnitFaithPurchaseEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct UnitTagData;
    // XP2 declaration 0x20d1a30
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20d1b70
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct EnableUnitFaithPurchaseEffect::UnitTagData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20df990
    UnitTagData();
    // XP2 declaration 0x20e1e40
    // XP2 declaration 0x20e1e70
    ~UnitTagData() override;
    String::Basic m_tag;  // 0x8
};

} // namespace GameCore::AI
