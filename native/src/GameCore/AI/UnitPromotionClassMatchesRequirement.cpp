#include "Platform/Memory.hpp"
#include "GameCore/AI/UnitPromotionClassMatchesRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "String/Functions.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1e10
GameRequirementAnalysis::DataPtr UnitPromotionClassMatchesRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto classIt = arguments.find("UnitPromotionClass");
    if (classIt == arguments.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1726, 0x33, 0) PromotionClassData;
    data->m_promotionClass = classIt->second.c_str();
    return data;
}

// Linux XP2 RVA 0x20f1fa0
GameRequirementAnalysis::DataPtr UnitPromotionClassMatchesRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1755, 0x33, 0) PromotionClassData;
    copy->m_promotionClass = static_cast<const PromotionClassData*>(data)->m_promotionClass;
    return copy;
}

// Linux XP2 RVA 0x20f1f20
bool UnitPromotionClassMatchesRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    const auto* classData = static_cast<const PromotionClassData*>(data);
    const auto* unit = analysis.Unit;
    if (!classData || !unit) {
        if (analysis.City) return true;
        return false;
    }
    const auto* unitDef = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit->GetType()));
    if (!classData) return false;
    if (!unitDef) return false;
    return classData->m_promotionClass == unitDef->GetPromotionClass();
}

} // namespace GameCore::AI
