#include "GameCore/Unit/Operations/XP1/SpyCounterspy.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/CivilizationLevelTypes.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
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
    if (!pkUnit) return false;

    const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()));
    if (pkUnitDefinition && !pkUnitDefinition->IsSpy()) return false;
    if (!pkPlot->GetLocation().IsValid()) return false;
    if (!pkPlot->IsCity()) return false;
    if (pkUnit->GetEspionage().GetOperation() != static_cast<GameCore::UnitOperationTypes>(-1)) return false;
    if (pkPlot->GetOwner() != pkUnit->GetOwner()) return false;
    if (!pkUnit->GetPlot()) return false;
    if (!pkUnit->GetPlot()->IsCity()) return false;
    bool bCanStart = GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).GetLevel() !=
        GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE;
    if (bCanStart && !bIsExclusionTest) {
        const auto destination = kRequest.pkParameters
            ? GetParameters(kRequest.pkParameters.get())->AsLocation()
            : GameCore::PlotCoord();
        if (destination.IsValid()) {
            bCanStart = false;
            if (IsValidTeleportDestination(pkUnit, destination)) bCanStart = true;
        } else if (!pkResults) {
            bCanStart = false;
        } else {
            ::Types::Vector<unsigned int,
                ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0>> aDestinationPlots;
            const auto * pkCity = GameCore::City::CManager::GetCityAt(pkPlot->GetLocation());
            const auto & kDistricts = pkCity->GetDistricts();
            auto itDistrict = kDistricts.begin();
            const auto itDistrictEnd = kDistricts.end();
            while (itDistrict != itDistrictEnd) {
                const auto * pkDistrict = pkCity->GetDistricts().Find(*itDistrict);
                if (pkDistrict &&
                    pkDistrict->GetPlot()->GetCityAttributes().GetWonderType() ==
                        static_cast<GameCore::BuildingTypes>(-1) &&
                    pkDistrict->IsComplete() &&
                    !pkCity->GetDistricts().IsContaminated(pkDistrict->GetType()) &&
                    !GameCore::Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        pkUnit->GetOwner(), GetOperationType(), pkDistrict->GetLocation()) &&
                    !GameCore::Definitions::GetDistrictDefinitions().At(
                        static_cast<uint>(pkDistrict->GetType()))->IsInternalOnly()) {
                    aDestinationPlots.push_back(static_cast<unsigned int>(pkDistrict->GetPlot()->GetIndex()));
                }
                ++itDistrict;
            }

            if (aDestinationPlots.empty()) {
                bCanStart = false;
            } else {
                pkResults->SetVariant(0x7341ab55u, aDestinationPlots.begin(), aDestinationPlots.size());
                bCanStart = true;
            }
        }
    }
    return bCanStart;
}

} // namespace GameCore::Unit::Operations::XP1
