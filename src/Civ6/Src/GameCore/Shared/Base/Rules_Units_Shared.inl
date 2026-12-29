#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline int GameCore::Rules::Units::Shared::Instance::GetUnitBaseLifespan(UnitTypes type) {
    if (type == UnitTypes::NO_UNIT) return 0;
    const auto* unit = Definitions::GetUnitDefinitions().At(static_cast<uint>(type));
    if (!unit) return 0;
    const auto* property = unit->FindProperty(0xb16c65f9);
    if (!property) return 0;
    const int turns = static_cast<int>(*property);
    return Economic::Get().AdjustForGameSpeed(turns, GameSpeed_ScalingTypes::SCALING_SLIGHT);
}
inline GameCore::EraTypes GameCore::Rules::Units::Shared::Instance::GetUnitEraAvailable(UnitTypes type) const {
    if (type == UnitTypes::NO_UNIT) return GameCore::EraTypes::NO_ERA;

    const auto* unit = Definitions::GetUnitDefinitions().At(static_cast<uint>(type));
    const auto* prereqTech = unit->GetPrereqTechReference();
    const auto* prereqCivic = unit->GetPrereqCivicReference();

    const char* eraType;
    if (prereqTech) {
        const uint techIndex = prereqTech->GetCollectionIndex();
        const auto* tech = Definitions::GetTechnologyDefinitions().At(techIndex);
        eraType = tech->GetEraType();
    } else if (prereqCivic) {
        const uint civicIndex = prereqCivic->GetCollectionIndex();
        const auto* civic = Definitions::GetCivicDefinitions().At(civicIndex);
        eraType = civic->GetEraType();
    } else {
        return GameCore::EraTypes::ERA_UNDEFINED;
    }

    const uint eraHash = Utilities::MakeHash(eraType);
    const auto* era = Definitions::GetEraDefinitions().Find(eraHash);
    if (!era) return GameCore::EraTypes::NO_ERA;
    return static_cast<GameCore::EraTypes>(era->GetCollectionIndex());
}
