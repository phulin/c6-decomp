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
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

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

Instance::Instance() = default;

} // namespace GameCore::Rules::Era::Shared
