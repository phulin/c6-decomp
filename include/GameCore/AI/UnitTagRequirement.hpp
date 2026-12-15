#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

class UnitTagRequirement : public GameRequirementAnalysis {
public:
    class UnitTagData;
    DataPtr InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList& newArguments) const override;
    bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const override;
    DataPtr clone(DataPtr data) const override;
};

class UnitTagRequirement::UnitTagData : public GameRequirementAnalysis::AnalysisData {
public:
    UnitTagData();
    ~UnitTagData() override;
private:
    friend class UnitTagRequirement;
    String::Basic m_tag;  // 0x8
};

} // namespace GameCore::AI
