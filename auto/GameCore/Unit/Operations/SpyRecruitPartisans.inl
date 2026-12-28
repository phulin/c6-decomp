#pragma once
#include "GameCore/Unit/Operations/SpyRecruitPartisans.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/UnitOperation.inl"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
namespace GameCore::Unit::Operations {
inline void SpyRecruitPartisans::Register() {
    Manager::Edit().Register(Create());
}
}
namespace GameCore::Unit::Operations {
inline SpyRecruitPartisans * SpyRecruitPartisans::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyRecruitPartisans.cpp",
        35, 51, 0) SpyRecruitPartisans();
}
}
namespace GameCore::Unit::Operations {
inline void SpyRecruitPartisans::ResolveOperation(Unit::Instance * pkUnit) {}
}
namespace GameCore::Unit::Operations {
inline void SpyRecruitPartisans::PillageAllBuildingsInTile(Unit::Instance * pkUnit) {
    auto * pkDistrict = City::CManager::EditDistrictAt(pkUnit->GetPlot()->GetLocation());
    if (!pkDistrict) return;

    auto building = pkDistrict->GetFirstPillagableBuilding();
    while (building != static_cast<BuildingTypes>(-1)) {
        pkDistrict->EditCity()->EditBuildings().SetPillaged(building, true, false, PlayerTypes::NO_PLAYER);
        building = pkDistrict->GetFirstPillagableBuilding();
    }
}
}
namespace GameCore::Unit::Operations {
inline bool SpyRecruitPartisans::HasDistrictsToRecruit(const City::Instance * pkCity) const {
    const auto * pkOperationDefinition = Definitions::GetUnitOperationDefinitions().Find(GetHash());
    if (!pkOperationDefinition) return false;
    const auto * pkTargetDistrict = pkOperationDefinition->GetTargetDistrictReference();
    if (!pkTargetDistrict) return false;
    const auto districtType = static_cast<DistrictTypes>(pkTargetDistrict->GetCollectionIndex());
    if (Rules::Espionage::Get().IsRequiredDistrictContaminated(pkCity, districtType)) return false;
    if (pkCity->GetDistricts().AreAnyPillaged(districtType)) return false;
    return pkCity->GetDistricts().HasDistrict(districtType, true, true);
}
}
