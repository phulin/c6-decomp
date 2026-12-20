#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AddReligiousUnitEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct UnitData;
    // XP2 declaration 0x20bd9b0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20bda80
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AddReligiousUnitEffect::UnitData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20dd740
    UnitData();
    // XP2 declaration 0x20e0d10
    ~UnitData() override;
    GameCore::UnitTypes m_religiousUnit;  // 0x8
};

} // namespace GameCore::AI
