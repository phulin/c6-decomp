#include "GameCore/AI/OpponentPromotionClassRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20efac0
GameRequirementAnalysis::DataPtr OpponentPromotionClassRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("UnitPromotionClass");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<PromotionClassData>();
    data->m_promotionClass = found->second.c_str();
    return data.release();
}

// Linux XP2 RVA 0x20efbd0
bool OpponentPromotionClassRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data || analysis.Unit1 == UnitTypes{-1}) return false;
    const auto* row = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
    return row && row->m_PromotionClass == static_cast<const PromotionClassData*>(data)->m_promotionClass.c_str();
}

// Linux XP2 RVA 0x20efc30
GameRequirementAnalysis::DataPtr OpponentPromotionClassRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<PromotionClassData>();
    copy->m_promotionClass = static_cast<const PromotionClassData*>(data)->m_promotionClass;
    return copy.release();
}

// Linux XP2 RVA 0x20f33c0
OpponentPromotionClassRequirement::PromotionClassData::PromotionClassData() = default;

// Linux XP2 RVA 0x20f3aa0
// Linux XP2 RVA 0x20f3ad0
OpponentPromotionClassRequirement::PromotionClassData::~PromotionClassData() = default;

} // namespace GameCore::AI
