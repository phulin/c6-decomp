#include "Platform/Memory.hpp"
#include "GameCore/AI/UnitTypeRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/UnitTypeRequirement.cpp.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20f2260
GameRequirementAnalysis::DataPtr UnitTypeRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto typeIt = arguments.find("UnitType");
    if (typeIt != arguments.end()) {
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            0x70b, 0x33, 0) UnitTypeData;
        const auto& unitDefinitions = Definitions::GetUnitDefinitions();
        const auto unitDefinition = std::find_if(unitDefinitions.begin(), unitDefinitions.end(),
            [typeIt](const Definition::Unit* const& unit) {
                return typeIt->second == unit->GetUnitType();
            });
        if (unitDefinition != unitDefinitions.end()) {
            data->m_unit = UnitTypes((*unitDefinition)->GetCollectionIndex());
        } else {
            data->m_unit = UnitTypes(-1);
            if (auto* log = Context::Globals::GetLogging()->GetLogFile(0xfb86ecbfu))
                log->Message("UnitTypeRequirement: Could not find definition for unit %s",
                    typeIt->second.c_str());
        }
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20f2420
GameRequirementAnalysis::DataPtr UnitTypeRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1838, 0x33, 0) UnitTypeData;
    copy->m_unit = static_cast<const UnitTypeData*>(data)->m_unit;
    return copy;
}

// Linux XP2 RVA 0x20f23f0
bool UnitTypeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Unit != nullptr && data != nullptr) {
        const UnitTypes& neededUnit = static_cast<const UnitTypeData*>(data)->m_unit;
        return analysis.Unit->GetType() == neededUnit;
    }
    return false;
}

} // namespace GameCore::AI
