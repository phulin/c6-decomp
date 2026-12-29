#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/AI/CombatTypeMatchesRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef0f0
GameRequirementAnalysis::DataPtr CombatTypeMatchesRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    CombatTypeData* data = nullptr;
    const auto combatTypeIt = arguments.find("CombatType");
    if (combatTypeIt != arguments.end()) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            751, 0x33, 0) CombatTypeData;
        data->m_combatType = CombatTypes(Utilities::MakeHash(combatTypeIt->second.c_str()));
    }
    return data;
}

// Linux XP2 RVA 0x20ef1d0
bool CombatTypeMatchesRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Unit1 != UnitTypes::NO_UNIT && data != nullptr) {
        const auto* const classData = static_cast<const CombatTypeData*>(data);
        const auto* const unitDef = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
        if (unitDef) {
            if (classData->m_combatType == CombatTypes::COMBAT_RANGED && unitDef->GetRangedCombat() > 0) {
                return true;
            } else if (classData->m_combatType == CombatTypes::COMBAT_BOMBARD && unitDef->GetBombard() > 0) {
                return true;
            } else if (classData->m_combatType == CombatTypes::COMBAT_MELEE) {
                if (unitDef->GetRangedCombat() == 0 && unitDef->GetBombard() == 0) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x20ef270
GameRequirementAnalysis::DataPtr CombatTypeMatchesRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        789, 0x33, 0) CombatTypeData;
    copy->m_combatType = static_cast<const CombatTypeData*>(data)->m_combatType;
    return copy;
}

} // namespace GameCore::AI
