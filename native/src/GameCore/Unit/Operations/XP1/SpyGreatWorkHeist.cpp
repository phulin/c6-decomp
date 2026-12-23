#include "GameCore/Unit/Operations/XP1/SpyGreatWorkHeist.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/CivilizationLevelTypes.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitOperation.inl"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Localization/Functions.hpp"
#include "Platform/Memory.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbe190
void SpyGreatWorkHeist::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbe1c0
SpyGreatWorkHeist * SpyGreatWorkHeist::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyGreatWorkHeist.cpp",
        40, 51, 0) SpyGreatWorkHeist();
}

// Linux XP2 RVA 0x2dbe230
UnitOperationTypes SpyGreatWorkHeist::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbe260
SpyGreatWorkHeist::SpyGreatWorkHeist() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dbe290
bool SpyGreatWorkHeist::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (!pkUnit) return false;

    const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()));
    if (pkUnitDefinition && !pkUnitDefinition->IsSpy()) return false;
    if (!pkUnit->GetLocation().IsValid()) return false;
    if (!pkPlot->GetLocation().IsValid()) return false;
    if (pkPlot->GetOwner() == pkUnit->GetOwner()) return false;
    if (!pkPlot->IsCity()) return false;
    if (GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).GetDiplomacy().HasAllied(
            pkUnit->GetOwner())) return false;
    if (pkUnit->GetEspionage().GetOperation() == static_cast<GameCore::UnitOperationTypes>(-1)) {

        using DestinationFixedArray = ::Types::Vector<unsigned int,
            ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0>>;
        DestinationFixedArray kDestinations;

        const auto & kOperations = GameCore::Definitions::GetUnitOperationDefinitions();
        const auto pDistrict = kOperations.Find(GetHash())->GetTargetDistrictReference();
        const auto * pkCity = GameCore::City::CManager::GetCity(
            pkPlot->GetCityAttributes().GetOwningCity());
        const auto * pkDistrict = pkCity->GetDistricts().GetDistrict(
            static_cast<GameCore::DistrictTypes>(pDistrict->GetCollectionIndex()), true);
        if (pkDistrict) {
            if (GameCore::Rules::Espionage::Get().IsRequiredDistrictContaminated(pkCity,
                    static_cast<GameCore::DistrictTypes>(pDistrict->GetCollectionIndex())))
                return false;
            if (GameCore::Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                    pkUnit->GetOwner(), GetOperationType(), pkDistrict->GetLocation()))
                return false;

            bool bCanStart = GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).GetLevel() !=
                GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE;
            if (!bCanStart || bIsExclusionTest) return false;

            if (pkResults) {
                kDestinations.push_back(pkDistrict->GetPlot()->GetIndex());
                pkResults->SetVariant(0x7341ab55u, kDestinations.begin(), kDestinations.size());
            }

            bCanStart = HasGreatWorkToSteal(pkUnit, pkCity) != static_cast<GameCore::GreatWorkListIndex>(-1);
            if (bCanStart) return false;
            if (pkResults) {
                auto text = Localization::Lookup("LOC_ESPIONAGE_NO_GREAT_WORK_TO_STEAL");
                GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
            }
        }

    }

    return false;
}
} // namespace GameCore::Unit::Operations::XP1
