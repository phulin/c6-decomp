#include "Platform/Memory.hpp"
#include "GameCore/AI/OpponentPromotionClassRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "String/Functions.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20efc30
GameRequirementAnalysis::DataPtr OpponentPromotionClassRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1021, 0x33, 0) PromotionClassData;
    copy->m_promotionClass = static_cast<const PromotionClassData*>(data)->m_promotionClass;
    return copy;
}

// Linux XP2 RVA 0x20efbd0
bool OpponentPromotionClassRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data || analysis.Unit1 == static_cast<UnitTypes>(-1)) return false;
    const auto* row = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
    return row && row->GetPromotionClass() == static_cast<const PromotionClassData*>(data)->m_promotionClass;
}

} // namespace GameCore::AI
