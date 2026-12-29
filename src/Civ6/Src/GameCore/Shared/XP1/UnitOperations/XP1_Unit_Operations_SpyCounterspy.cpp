#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyCounterspy.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/Unit/Operations/XP1/SpyCounterspy.cpp.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dba570
void SpyCounterspy::Register() {
    Manager::Edit().Register(Create());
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
