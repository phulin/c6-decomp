#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "au/GameCore/AI/UnitPromotionClassMatchesRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1e10
GameRequirementAnalysis::DataPtr UnitPromotionClassMatchesRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    PromotionClassData* data = nullptr;
    const auto classIt = arguments.find("UnitPromotionClass");
    if (classIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1726, 0x33, 0) PromotionClassData;
        data->m_promotionClass = classIt->second.c_str();
    }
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
    if (analysis.Unit != nullptr && data != nullptr) {
        const auto* const classData = static_cast<const PromotionClassData*>(data);
        const auto* const unitDef = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit->GetType()));
        if (unitDef && classData) {
            return classData->m_promotionClass.Equals(unitDef->GetPromotionClass());
        }
    } else if (analysis.City != nullptr) {
        return true;
    }
    return false;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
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

#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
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
            1604, 0x33, 0) UnitTypeData;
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
