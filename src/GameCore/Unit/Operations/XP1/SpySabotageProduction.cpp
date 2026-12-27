#include "GameCore/Unit/Operations/XP1/SpySabotageProduction.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/CivilizationLevelTypes.hpp"
#include "GameCore/City/CManager.hpp"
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
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Operations/XP1/SpySabotageProduction.cpp.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc08d0
void SpySabotageProduction::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc0900
SpySabotageProduction * SpySabotageProduction::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpySabotageProduction.cpp",
        35, 51, 0) SpySabotageProduction();
}

// Linux XP2 RVA 0x2dc0970
UnitOperationTypes SpySabotageProduction::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc09a0
SpySabotageProduction::SpySabotageProduction() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc09d0
bool SpySabotageProduction::CanStart(const GameCore::Unit::Instance * pkUnit,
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

    const auto * pkCity = GameCore::City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
    if (HasBuildingToPillage(pkUnit, pkCity)) {
        using DestinationFixedArray = ::Types::Vector<uint,
            ::Types::LinearAlloc::DefaultInline<uint, 128, 51, 0>>;
        DestinationFixedArray kDestinations;
        const auto & kOperations = GameCore::Definitions::GetUnitOperationDefinitions();
        const auto * rOperationDef = kOperations.Find(GetHash());
        if (rOperationDef) {
            const GameCore::Definition::DistrictReference pDistrict =
                rOperationDef->GetTargetDistrictReference();
            const auto * pkDistrict = pkCity->GetDistricts().GetDistrict(
                static_cast<GameCore::DistrictTypes>(pDistrict->GetCollectionIndex()), true);
            if (pkDistrict) {
                if (GameCore::Rules::Espionage::Get().IsRequiredDistrictContaminated(pkCity,
                        static_cast<GameCore::DistrictTypes>(pDistrict->GetCollectionIndex())))
                    return false;
                if (GameCore::Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        pkUnit->GetOwner(), GetOperationType(), pkDistrict->GetLocation()))
                    return false;

                if (pkResults) {
                    kDestinations.push_back(pkDistrict->GetPlot()->GetIndex());
                    pkResults->SetVariant(0x7341ab55u, kDestinations.begin(),
                        kDestinations.size());
                }
                return true;
            }
        }
    }
    return false;
}

} // namespace GameCore::Unit::Operations::XP1
