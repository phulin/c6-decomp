#pragma once
#include "GameCore/Unit/Operations/XP1/SpyRecruitPartisans.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictReference.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitReference.hpp"
#include "GameCore/Definition/UnitOperation.inl"
#include "GameCore/Definition/UnitOperationCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Message/Signal.inl"
#include "Platform/Memory.hpp"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
namespace GameCore::Unit::Operations::XP1 {
inline SpyRecruitPartisans * SpyRecruitPartisans::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyRecruitPartisans.cpp",
        35, 51, 0) SpyRecruitPartisans();
}
}
namespace GameCore::Unit::Operations::XP1 {
inline UnitOperationTypes SpyRecruitPartisans::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations::XP1 {
inline SpyRecruitPartisans::SpyRecruitPartisans() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
namespace GameCore::Unit::Operations::XP1 {
inline void SpyRecruitPartisans::PillageAllBuildingsInTile(Unit::Instance *pkUnit) {
    auto *district = City::CManager::EditDistrictAt(pkUnit->GetPlot()->GetLocation());
    if (!district) return;

    auto building = district->GetFirstPillagableBuilding();
    while (building != static_cast<BuildingTypes>(-1)) {
        district->EditCity()->EditBuildings().SetPillaged(
            building, true, false, PlayerTypes::NO_PLAYER);
        building = district->GetFirstPillagableBuilding();
    }
}
}
