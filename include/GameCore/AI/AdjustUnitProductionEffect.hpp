#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustUnitProductionEffect : public GameEffectAnalysis {
public:
    class UnitProductionData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustUnitProductionEffect::UnitProductionData : public GameEffectAnalysis::AnalysisData {
public:
    UnitProductionData();
    ~UnitProductionData() override;
private:
    friend class AdjustUnitProductionEffect;
    UnitTypes m_unit;  // 0x8
    TechTypes m_requiredTech;  // 0xc
    FixedPoint m_multiplier;  // 0x10
};

} // namespace GameCore::AI
