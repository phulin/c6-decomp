#include "GameCore/Unit/Operations/XP1/SpySiphonFunds.hpp"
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
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP1/SpySiphonFunds.cpp.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc0ce0
void SpySiphonFunds::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc0d10
SpySiphonFunds * SpySiphonFunds::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpySiphonFunds.cpp",
        36, 51, 0) SpySiphonFunds();
}

// Linux XP2 RVA 0x2dc0d80
UnitOperationTypes SpySiphonFunds::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc0db0
SpySiphonFunds::SpySiphonFunds() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc0de0
bool SpySiphonFunds::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool, GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (!pkUnit) return false;

    const auto * pkUnitInfo = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()));
    if (pkUnitInfo && !pkUnitInfo->IsSpy()) return false;
    if (!pkUnit->GetLocation().IsValid()) return false;
    if (!pkPlot->GetLocation().IsValid()) return false;
    if (pkPlot->GetOwner() == pkUnit->GetOwner()) return false;
    if (!pkPlot->IsCity()) return false;
    if (GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).GetDiplomacy().HasAllied(
            pkUnit->GetOwner())) return false;
    if (pkUnit->GetEspionage().GetOperation() != static_cast<GameCore::UnitOperationTypes>(-1)) return false;
    if (GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).GetLevel() ==
        GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) return false;

    const auto * pkCity = GameCore::City::CManager::GetCity(
        pkPlot->GetCityAttributes().GetOwningCity());
    const auto & kOperations = GameCore::Definitions::GetUnitOperationDefinitions();
    const GameCore::Definition::DistrictReference pDistrict =
        kOperations.Find(GetHash())->GetTargetDistrictReference();
    if (pDistrict) {
        const auto eDistrict = static_cast<GameCore::DistrictTypes>(pDistrict->GetCollectionIndex());
        if (pkCity->GetDistricts().HasDistrict(eDistrict, true, true) &&
                !GameCore::Rules::Espionage::Get().IsRequiredDistrictContaminated(pkCity, eDistrict)) {
            if (pkResults) {
                using DestinationFixedArray = ::Types::Vector<unsigned int,
                    ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0>>;
                DestinationFixedArray kDestinations;
                const auto * pkDistrict = pkCity->GetDistricts().GetDistrict(eDistrict, true);
                if (GameCore::Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        pkUnit->GetOwner(), GetOperationType(), pkDistrict->GetLocation())) return false;
                kDestinations.push_back(pkDistrict->GetPlot()->GetIndex());
                pkResults->SetVariant(0x7341ab55u, kDestinations.begin(), kDestinations.size());
            }
            return true;
        }
    }
    return false;
}

} // namespace GameCore::Unit::Operations::XP1
