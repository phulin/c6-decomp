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
#include "GameCore/Rules/Units/Shared/Instance.hpp"
#include "au/GameCore/Rules/Units/Shared/Instance.cpp.h"

namespace GameCore::Rules::Units::Shared {

// Linux XP2 RVA 0x26ae910
Instance::Instance() = default;

// Linux XP2 RVA 0x26ae920
bool Instance::AreSameOrReplacement(UnitTypes first, UnitTypes second) {
    if (first == second) return true;

    const auto* firstRow = Definitions::GetUnitDefinitions().At(static_cast<uint>(first));
    if (firstRow) {
        for (const auto* link : firstRow->GetReplacedByCollection()) {
            if (!link) continue;
            const auto* replacement = link->GetReplacementUnitReference();
            if (replacement && replacement->GetCollectionIndex() == static_cast<uint>(second))
                return true;
        }
    }

    const auto* secondRow = Definitions::GetUnitDefinitions().At(static_cast<uint>(second));
    if (secondRow) {
        for (const auto* link : secondRow->GetReplacedByCollection()) {
            if (!link) continue;
            const auto* replacement = link->GetReplacementUnitReference();
            if (replacement && replacement->GetCollectionIndex() == static_cast<uint>(first))
                return true;
        }
    }
    return false;
}

} // namespace GameCore::Rules::Units::Shared

// Linux XP2 RVA 0x26aea30
int GameCore::Rules::Units::Shared::Instance::GetUnitBaseLifespan(UnitTypes type) {
    if (type == UnitTypes::NO_UNIT) return 0;
    const auto* unit = Definitions::GetUnitDefinitions().At(static_cast<uint>(type));
    if (!unit) return 0;
    const auto* property = unit->FindProperty(0xb16c65f9);
    if (!property) return 0;
    const int turns = static_cast<int>(*property);
    return Economic::Get().AdjustForGameSpeed(turns, GameSpeed_ScalingTypes::SCALING_SLIGHT);
}

// Linux XP2 RVA 0x26aea90
GameCore::EraTypes GameCore::Rules::Units::Shared::Instance::GetUnitEraAvailable(UnitTypes type) const {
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
