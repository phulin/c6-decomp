#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"

#include <climits>

namespace GameCore::Rules::Era::Shared {

// Linux XP2 RVA 0x26adc20
GameCore::EraTypes Instance::GetFirstEra() {
    auto firstEra = static_cast<GameCore::EraTypes>(-1);
    auto firstChronology = INT_MAX;
    for (const auto* era : GameCore::Definitions::GetEraDefinitions()) {
        if (era != nullptr && era->GetChronologyIndex() < firstChronology) {
            firstChronology = era->GetChronologyIndex();
            firstEra = static_cast<GameCore::EraTypes>(era->GetCollectionIndex());
        }
    }
    return firstEra;
}

// Linux XP2 RVA 0x26adcb0
GameCore::EraTypes Instance::GetLastEra() {
    auto lastEra = static_cast<GameCore::EraTypes>(-1);
    auto lastChronology = INT_MIN;
    for (const auto* era : GameCore::Definitions::GetEraDefinitions()) {
        if (era != nullptr && era->GetChronologyIndex() > lastChronology) {
            lastChronology = era->GetChronologyIndex();
            lastEra = static_cast<GameCore::EraTypes>(era->GetCollectionIndex());
        }
    }
    return lastEra;
}

// Linux XP2 RVA 0x26add40
GameCore::EraTypes Instance::GetNextEra(GameCore::EraTypes currentEra) {
    auto nextEra = GameCore::EraTypes(-1);
    if (currentEra != GameCore::EraTypes(-1)) {
        const auto* current = GameCore::Definitions::GetEraDefinitions().Find(
            static_cast<std::uint32_t>(currentEra));
        if (current) {
            const int currentChronology = current->GetChronologyIndex();
            int highestChronology = 0;
            int nextChronology = INT_MAX;
            for (auto* era : GameCore::Definitions::GetEraDefinitions()) {
                if (era) {
                    if (era->GetChronologyIndex() > highestChronology)
                        highestChronology = era->GetChronologyIndex();
                    if (era->GetChronologyIndex() > currentChronology &&
                        era->GetChronologyIndex() < nextChronology) {
                        nextChronology = era->GetChronologyIndex();
                        nextEra = static_cast<GameCore::EraTypes>(era->GetCollectionIndex());
                    }
                }
            }
            if (currentChronology == highestChronology && nextEra == GameCore::EraTypes(-1))
                return currentEra;
        }
        nextEra = nextEra != currentEra && nextEra != GameCore::EraTypes(-1) ? nextEra : currentEra;
    }
    return nextEra;
}

// Linux XP2 RVA 0x26ade70
GameCore::EraTypes Instance::GetMaxEra(GameCore::EraTypes a, GameCore::EraTypes b) {
    const auto* eraA = GameCore::Definitions::GetEraDefinitions().Find(static_cast<std::uint32_t>(a));
    const auto* eraB = GameCore::Definitions::GetEraDefinitions().Find(static_cast<std::uint32_t>(b));
    if (eraA == nullptr || eraB == nullptr) return static_cast<GameCore::EraTypes>(-1);
    if (eraA->GetChronologyIndex() >= eraB->GetChronologyIndex()) return a;
    return b;
}

// Linux XP2 RVA 0x26adee0
GameCore::EraTypes Instance::GetEraOfPrereqs(GameCore::UnitTypes unit) {
    if (GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<std::uint32_t>(unit)) == nullptr) return static_cast<GameCore::EraTypes>(-1);

    auto era = static_cast<GameCore::EraTypes>(-1);
    auto chronology = INT_MIN;
    const auto* technology = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<std::uint32_t>(unit))->GetPrereqTechReference();
    if (technology != nullptr) {
        const auto* techEra = technology->GetEraReference();
        if (techEra != nullptr && techEra->GetChronologyIndex() != INT_MIN) {
            chronology = techEra->GetChronologyIndex();
            era = static_cast<GameCore::EraTypes>(techEra->GetCollectionIndex());
        }
    }
    const auto* civic = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<std::uint32_t>(unit))->GetPrereqCivicReference();
    if (civic != nullptr) {
        const auto* civicEra = civic->GetEraReference();
        if (civicEra != nullptr && civicEra->GetChronologyIndex() > chronology) {
            chronology = civicEra->GetChronologyIndex();
            return static_cast<GameCore::EraTypes>(civicEra->GetCollectionIndex());
        }
    }
    return era;
}

// Linux XP2 RVA 0x26adfb0
GameCore::EraTypes Instance::GetEraOfPrereqs(GameCore::DistrictTypes district) {
    if (GameCore::Definitions::GetDistrictDefinitions().At(
        static_cast<std::uint32_t>(district)) == nullptr) return static_cast<GameCore::EraTypes>(-1);

    auto era = static_cast<GameCore::EraTypes>(-1);
    auto chronology = INT_MIN;
    const auto* technology = GameCore::Definitions::GetDistrictDefinitions().At(
        static_cast<std::uint32_t>(district))->GetPrereqTechReference();
    if (technology != nullptr) {
        const auto* techEra = technology->GetEraReference();
        if (techEra != nullptr && techEra->GetChronologyIndex() != INT_MIN) {
            chronology = techEra->GetChronologyIndex();
            era = static_cast<GameCore::EraTypes>(techEra->GetCollectionIndex());
        }
    }
    const auto* civic = GameCore::Definitions::GetDistrictDefinitions().At(
        static_cast<std::uint32_t>(district))->GetPrereqCivicReference();
    if (civic != nullptr) {
        const auto* civicEra = civic->GetEraReference();
        if (civicEra != nullptr && civicEra->GetChronologyIndex() > chronology) {
            chronology = civicEra->GetChronologyIndex();
            return static_cast<GameCore::EraTypes>(civicEra->GetCollectionIndex());
        }
    }
    return era;
}

// Linux XP2 RVA 0x26ae080
GameCore::EraTypes Instance::GetEraOfPrereqs(GameCore::BuildingTypes building) {
    if (GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<std::uint32_t>(building)) == nullptr) return static_cast<GameCore::EraTypes>(-1);

    auto era = static_cast<GameCore::EraTypes>(-1);
    auto chronology = INT_MIN;
    const auto* technology = GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<std::uint32_t>(building))->GetPrereqTechReference();
    if (technology != nullptr) {
        const auto* techEra = technology->GetEraReference();
        if (techEra != nullptr && techEra->GetChronologyIndex() != INT_MIN) {
            chronology = techEra->GetChronologyIndex();
            era = static_cast<GameCore::EraTypes>(techEra->GetCollectionIndex());
        }
    }
    const auto* civic = GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<std::uint32_t>(building))->GetPrereqCivicReference();
    if (civic != nullptr) {
        const auto* civicEra = civic->GetEraReference();
        if (civicEra != nullptr && civicEra->GetChronologyIndex() > chronology) {
            chronology = civicEra->GetChronologyIndex();
            return static_cast<GameCore::EraTypes>(civicEra->GetCollectionIndex());
        }
    }
    return era;
}

// Linux XP2 RVA 0x26ae150
GameCore::EraTypes Instance::GetEraOfPrereqs(GameCore::PolicyTypes policy) {
    const auto* definition = GameCore::Definitions::GetPolicyDefinitions().At(
        static_cast<std::uint32_t>(policy));
    if (definition == nullptr) return static_cast<GameCore::EraTypes>(-1);

    auto era = static_cast<GameCore::EraTypes>(-1);
    auto chronology = INT_MIN;
    const auto* technology = definition->GetPrereqTechReference();
    if (technology != nullptr) {
        const auto* techEra = technology->GetEraReference();
        if (techEra != nullptr && techEra->GetChronologyIndex() != INT_MIN) {
            chronology = techEra->GetChronologyIndex();
            era = static_cast<GameCore::EraTypes>(techEra->GetCollectionIndex());
        }
    }
    const auto* civic = definition->GetPrereqCivicReference();
    if (civic != nullptr) {
        const auto* civicEra = civic->GetEraReference();
        if (civicEra != nullptr && civicEra->GetChronologyIndex() > chronology) {
            chronology = civicEra->GetChronologyIndex();
            return static_cast<GameCore::EraTypes>(civicEra->GetCollectionIndex());
        }
    }
    return era;
}

} // namespace GameCore::Rules::Era::Shared

namespace GameCore::Rules::Era::Shared {

Instance::Instance() = default;

} // namespace GameCore::Rules::Era::Shared
