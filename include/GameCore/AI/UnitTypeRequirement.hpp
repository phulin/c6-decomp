#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

class UnitTypeRequirement : public GameRequirementAnalysis {
public:
    class UnitTypeData;
    DataPtr InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList& newArguments) const override;
    bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const override;
    DataPtr clone(DataPtr data) const override;
};

class UnitTypeRequirement::UnitTypeData : public GameRequirementAnalysis::AnalysisData {
public:
    UnitTypeData();
    ~UnitTypeData() override;
private:
    friend class UnitTypeRequirement;
    GameCore::UnitTypes m_unit;  // 0x8
};

} // namespace GameCore::AI
