#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

class UnitPromotionClassMatchesRequirement : public GameRequirementAnalysis {
public:
    class PromotionClassData;
    DataPtr InitializeData(
        const GameEffects::Arguments& arguments, const GameEffects::ArgumentList& newArguments) const override;
    bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const override;
    DataPtr clone(DataPtr data) const override;
};

class UnitPromotionClassMatchesRequirement::PromotionClassData : public GameRequirementAnalysis::AnalysisData {
public:
    PromotionClassData();
    ~PromotionClassData() override;
private:
    friend class UnitPromotionClassMatchesRequirement;
    String::Basic m_promotionClass;  // 0x8
};

} // namespace GameCore::AI
