#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "au/GameCore/AI/OpponentUnitTypeRequirement.cpp.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20efcc0
GameRequirementAnalysis::DataPtr OpponentUnitTypeRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto typeIt = arguments.find("UnitType");
    if (typeIt == arguments.end()) return nullptr;

    const auto& unitDefinitions = Definitions::GetUnitDefinitions();
    const auto unitDefinition = std::find_if(unitDefinitions.begin(), unitDefinitions.end(),
        [typeIt](const Definition::Unit* const& unit) {
            return typeIt->second == unit->GetUnitType();
        });
    if (unitDefinition == unitDefinitions.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1042, 0x33, 0) UnitTypeData;
    data->m_unitType = UnitTypes((*unitDefinition)->GetCollectionIndex());
    return data;
}

// Linux XP2 RVA 0x20efe00
bool OpponentUnitTypeRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, GameRequirementAnalysis::DataPtr data, AiMapChanges&) const {
    if (data) return analysis.Unit1 == static_cast<const UnitTypeData*>(data)->m_unitType;
    return false;
}

// Linux XP2 RVA 0x20efe20
GameRequirementAnalysis::DataPtr OpponentUnitTypeRequirement::clone(
    GameRequirementAnalysis::DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1061, 0x33, 0) UnitTypeData;
    copy->m_unitType = static_cast<const UnitTypeData*>(data)->m_unitType;
    return copy;
}

} // namespace GameCore::AI
