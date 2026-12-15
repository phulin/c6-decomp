#include "GameCore/AI/UnitPromotionClassMatchesRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1e10
GameRequirementAnalysis::DataPtr UnitPromotionClassMatchesRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("UnitPromotionClass");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<PromotionClassData>();
    data->m_promotionClass = found->second.c_str();
    return data.release();
}

// Linux XP2 RVA 0x20f1f20
bool UnitPromotionClassMatchesRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data || !analysis.Unit) return analysis.City != nullptr;
    const auto* row = Definitions::GetUnitDefinitions().At(analysis.Unit->GetType());
    return row && row->m_PromotionClass == static_cast<const PromotionClassData*>(data)->m_promotionClass.c_str();
}

// Linux XP2 RVA 0x20f1fa0
GameRequirementAnalysis::DataPtr UnitPromotionClassMatchesRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<PromotionClassData>();
    copy->m_promotionClass = static_cast<const PromotionClassData*>(data)->m_promotionClass;
    return copy.release();
}

// Linux XP2 RVA 0x20f3760
UnitPromotionClassMatchesRequirement::PromotionClassData::PromotionClassData() = default;

// Linux XP2 RVA 0x20f3dc0
// Linux XP2 RVA 0x20f3df0
UnitPromotionClassMatchesRequirement::PromotionClassData::~PromotionClassData() = default;

} // namespace GameCore::AI
