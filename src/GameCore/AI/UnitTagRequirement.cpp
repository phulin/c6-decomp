#include "Platform/Memory.hpp"
#include "GameCore/AI/UnitTagRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/UnitTagRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f21d0
GameRequirementAnalysis::DataPtr UnitTagRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1791, 0x33, 0) UnitTagData;
    copy->m_tag = static_cast<const UnitTagData*>(data)->m_tag;
    return copy;
}

// Linux XP2 RVA 0x20f2140
bool UnitTagRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Unit != nullptr && data != nullptr) {
        const auto& neededTag = static_cast<const UnitTagData*>(data)->m_tag;
        const auto* const unitDef = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit->GetType()));
        if (unitDef) {
            const unsigned int unitType = unitDef->GetTypeHash();
            return Context::Globals::GetTags()->HasTag(unitType, neededTag.c_str());
        }
    }
    return false;
}

// Linux XP2 RVA 0x20f2030
GameRequirementAnalysis::DataPtr UnitTagRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    UnitTagData* data = nullptr;
    const auto tagIt = arguments.find("Tag");
    if (tagIt != arguments.end()) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            997, 0x33, 0) UnitTagData;
        data->m_tag = tagIt->second.c_str();
    }
    return data;
}

} // namespace GameCore::AI
