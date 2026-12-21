#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Rules/Era/Instance.hpp"

#include <climits>

namespace GameCore::Rules::Era::Shared {

// Linux XP2 RVA 0x26adc10
Instance::Instance() = default;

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
    if (currentEra == static_cast<GameCore::EraTypes>(-1))
        return currentEra;

    const auto* current = GameCore::Definitions::GetEraDefinitions().Find(
        static_cast<std::uint32_t>(currentEra));
    if (current == nullptr) return static_cast<GameCore::EraTypes>(-1);

    const auto currentChronology = current->GetChronologyIndex();
    auto latestChronology = 0;
    auto nextChronology = INT_MAX;
    auto nextEra = static_cast<GameCore::EraTypes>(-1);
    for (const auto* era : GameCore::Definitions::GetEraDefinitions()) {
        if (era == nullptr) continue;
        if (era->GetChronologyIndex() > latestChronology)
            latestChronology = era->GetChronologyIndex();
        if (era->GetChronologyIndex() <= currentChronology) continue;
        if (era->GetChronologyIndex() >= nextChronology) continue;
        nextChronology = era->GetChronologyIndex();
        nextEra = static_cast<GameCore::EraTypes>(era->GetCollectionIndex());
    }
    if (currentChronology == latestChronology) {
        if (nextEra == static_cast<GameCore::EraTypes>(-1)) return currentEra;
    }
    return nextEra != currentEra
        ? (nextEra != static_cast<GameCore::EraTypes>(-1) ? nextEra : currentEra)
        : currentEra;
}

// Linux XP2 RVA 0x26ade70
GameCore::EraTypes Instance::GetMaxEra(GameCore::EraTypes a, GameCore::EraTypes b) {
    const auto* eraA = GameCore::Definitions::GetEraDefinitions().Find(static_cast<std::uint32_t>(a));
    const auto* eraB = GameCore::Definitions::GetEraDefinitions().Find(static_cast<std::uint32_t>(b));
    if (eraA == nullptr || eraB == nullptr) return static_cast<GameCore::EraTypes>(-1);
    return eraA->GetChronologyIndex() < eraB->GetChronologyIndex() ? b : a;
}

// Linux XP2 RVA 0x26adee0
GameCore::EraTypes Instance::GetEraOfPrereqs(GameCore::UnitTypes unit) {
    const auto* definition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<std::uint32_t>(unit));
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

// Linux XP2 RVA 0x26adfb0
GameCore::EraTypes Instance::GetEraOfPrereqs(GameCore::DistrictTypes district) {
    const auto* definition = GameCore::Definitions::GetDistrictDefinitions().At(
        static_cast<std::uint32_t>(district));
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

// Linux XP2 RVA 0x26ae080
GameCore::EraTypes Instance::GetEraOfPrereqs(GameCore::BuildingTypes building) {
    const auto* definition = GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<std::uint32_t>(building));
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
