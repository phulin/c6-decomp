#pragma once
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyRecruitPartisans.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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
