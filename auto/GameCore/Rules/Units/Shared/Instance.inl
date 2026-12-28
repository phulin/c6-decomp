#pragma once
#include "GameCore/Rules/Units/Shared/Instance.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitReplace.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Utilities/Functions.hpp"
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
namespace GameCore::Rules::Units::Shared {
inline Instance::Instance() = default;
}
