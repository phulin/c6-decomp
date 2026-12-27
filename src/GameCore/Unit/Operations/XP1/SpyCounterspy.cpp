#include "GameCore/Unit/Operations/XP1/SpyCounterspy.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/CivilizationLevelTypes.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Operations/XP1/SpyCounterspy.cpp.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dba570
void SpyCounterspy::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dba5a0
SpyCounterspy * SpyCounterspy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyCounterspy.cpp",
        35, 51, 0) SpyCounterspy();
}

// Linux XP2 RVA 0x2dba610
UnitOperationTypes SpyCounterspy::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dba640
SpyCounterspy::SpyCounterspy() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dba670
bool SpyCounterspy::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation & kRequest,
    const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest,
    GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (pkUnit) {
        const auto * pkUnitInfo = Definitions::GetUnitDefinitions().At(
            static_cast<uint>(pkUnit->GetType()));
        if (pkUnitInfo) {
            if (!pkUnitInfo->IsSpy()) return false;
        }
        if (!pkPlot->GetLocation().IsValid()) return false;
        if (!pkPlot->IsCity()) return false;
        if (pkUnit->GetEspionage().GetOperation() != static_cast<UnitOperationTypes>(-1)) return false;
        if (pkPlot->GetOwner() != pkUnit->GetOwner()) return false;
        if (!pkUnit->GetPlot()) return false;
        if (!pkUnit->GetPlot()->IsCity()) return false;
        if (Context::Globals::GetPlayer(pkPlot->GetOwner()).GetLevel() ==
                CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) return false;
        if (bIsExclusionTest) return true;

        auto kTargetLocation = kRequest.pkParameters
            ? GetParameters(kRequest.pkParameters.get())->AsLocation() : PlotCoord();
        if (!kTargetLocation.IsValid()) {
            if (pkResults) {
                using DestinationFixedArray = ::Types::Vector<unsigned int,
                    ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0>>;
                DestinationFixedArray kDestinations;
                const auto * pkCity = City::CManager::GetCityAt(pkPlot->GetLocation());
                for (const auto & districtId : pkCity->GetDistricts()) {
                    auto * const district = pkCity->GetDistricts().Find(districtId);
                    if (district && district->GetPlot()->GetCityAttributes().GetWonderType() ==
                            static_cast<BuildingTypes>(-1) && district->IsComplete()) {
                        if (!pkCity->GetDistricts().IsContaminated(district->GetType())) {
                            if (!Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                                    pkUnit->GetOwner(), GetOperationType(), district->GetLocation())) {
                                const auto & districts = Definitions::GetDistrictDefinitions();
                                if (!districts.At(static_cast<uint>(district->GetType()))->IsInternalOnly()) {
                                    kDestinations.push_back(static_cast<uint>(district->GetPlot()->GetIndex()));
                                }
                            }
                        }
                    }
                }

                if (!kDestinations.empty()) {
                    pkResults->SetVariant(0x7341ab55u, kDestinations.begin(), kDestinations.size());
                    return true;
                }
            }
        } else {
            if (IsValidTeleportDestination(pkUnit, kTargetLocation)) return true;
        }
    }
    return false;
}

} // namespace GameCore::Unit::Operations::XP1
