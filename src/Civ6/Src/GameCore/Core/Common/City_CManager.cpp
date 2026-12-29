#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_City.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.inl"

namespace GameCore::City {

static GameCore::Map::Plot::CityAttributes ms_empty;

// Linux XP2 RVA 0x286dc00
const GameCore::City::Instance * CManager::GetCity(const GameCore::Player::ComponentID & kCityID) {
    return kCityID.IsValid() ? GetCity(kCityID.GetOwner(), kCityID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286dc40
const GameCore::City::Instance * CManager::GetCity(GameCore::PlayerTypes ePlayer, uint uiCityID) {
    const auto* player = Player::Manager::Get().GetValidPlayer(ePlayer);
    return player ? player->GetCities().Find(uiCityID) : nullptr;
}

// Linux XP2 RVA 0x286dc80
const GameCore::City::Instance * CManager::GetCityAt(const GameCore::PlotCoord & kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    const auto cityID = Map::Get().GetCities().GetCity(kLocation);
    return cityID.IsValid() ? GetCity(cityID.GetOwner(), cityID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286dd00
const GameCore::City::Instance * CManager::GetCityAt(uint uiPlotIndex) {
    const auto cityID = Map::Get().GetCities().GetCity(uiPlotIndex);
    return cityID.IsValid() ? GetCity(cityID.GetOwner(), cityID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286dd70
GameCore::City::IInstancePtr CManager::GetCity(const GameCore::Interfaces::ICore & kParent,
                                                const GameCore::Player::ComponentID & kCityID) {
    if (!kCityID.IsValid()) return nullptr;

    GameCore::City::Instance * city = nullptr;
    if (kParent.IsFinalKindOf(0)) {
        const auto* player = Player::Manager::Get().GetValidPlayer(kCityID.GetOwner());
        if (player) city = player->GetCities().Find(kCityID.GetID());
        return city ? GameCore::City::IInstancePtr(new GameCore::Exports::City(city))
                    : GameCore::City::IInstancePtr();
    }

    const auto* player = GameCore::Cache::Player::Manager::GetInstance().GetValidPlayer(kCityID.GetOwner());
    const auto* cachedCity = player ? player->GetCities().Find(kCityID.GetID()) : nullptr;
    return cachedCity ? GameCore::City::IInstancePtr(new GameCore::Exports::City(cachedCity))
                      : GameCore::City::IInstancePtr();
}

// Linux XP2 RVA 0x286df40
GameCore::City::Instance * CManager::EditCity(GameCore::PlayerTypes ePlayer, uint uiCityID) {
    auto* player = Player::Manager::Edit().EditValidPlayer(ePlayer);
    return player ? player->EditCities().Find(uiCityID) : nullptr;
}

// Linux XP2 RVA 0x286df80
GameCore::City::Instance * CManager::EditCity(const GameCore::Player::ComponentID & kCityID) {
    if (!kCityID.IsValid()) return nullptr;
    return EditCity(kCityID.GetOwner(), kCityID.GetID());
}

// Linux XP2 RVA 0x286dfc0
GameCore::City::Instance * CManager::EditCityAt(const GameCore::PlotCoord & kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    const auto cityID = Map::Get().GetCities().GetCity(kLocation);
    return cityID.IsValid() ? EditCity(cityID.GetOwner(), cityID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e040
GameCore::City::Instance * CManager::EditCityAt(uint uiPlotIndex) {
    const auto cityID = Map::Get().GetCities().GetCity(uiPlotIndex);
    return cityID.IsValid() ? EditCity(cityID.GetOwner(), cityID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e0b0
const GameCore::District::Instance * CManager::GetDistrict(const GameCore::Player::ComponentID & kDistrictID) {
    if (!kDistrictID.IsValid()) return nullptr;
    const auto* player = Player::Manager::Get().GetValidPlayer(kDistrictID.GetOwner());
    return player ? player->GetDistricts().Find(kDistrictID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e110
const GameCore::District::Instance * CManager::GetDistrict(GameCore::PlayerTypes ePlayer, uint uiDistrictID) {
    const auto* player = Player::Manager::Get().GetValidPlayer(ePlayer);
    return player ? player->GetDistricts().Find(uiDistrictID) : nullptr;
}

// Linux XP2 RVA 0x286e150
const GameCore::District::Instance * CManager::GetDistrictAt(const GameCore::PlotCoord & kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    const auto districtID = Map::Get().GetCities().GetDistrict(kLocation);
    return districtID.IsValid() ? GetDistrict(districtID.GetOwner(), districtID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e1d0
const GameCore::District::Instance * CManager::GetDistrictAt(uint uiPlotIndex) {
    const auto districtID = Map::Get().GetCities().GetDistrict(uiPlotIndex);
    return districtID.IsValid() ? GetDistrict(districtID.GetOwner(), districtID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e240
GameCore::District::Instance * CManager::EditDistrict(const GameCore::Player::ComponentID & kDistrictID) {
    if (!kDistrictID.IsValid()) return nullptr;
    return EditDistrict(kDistrictID.GetOwner(), kDistrictID.GetID());
}

// Linux XP2 RVA 0x286e280
GameCore::District::Instance * CManager::EditDistrict(GameCore::PlayerTypes ePlayer, uint uiDistrictID) {
    auto* player = Player::Manager::Edit().EditValidPlayer(ePlayer);
    return player ? player->EditDistricts().Find(uiDistrictID) : nullptr;
}

// Linux XP2 RVA 0x286e2c0
GameCore::District::Instance * CManager::EditDistrictAt(const GameCore::PlotCoord & kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    const auto districtID = Map::Get().GetCities().GetDistrict(kLocation);
    return districtID.IsValid() ? EditDistrict(districtID.GetOwner(), districtID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e3b0
const GameCore::Map::Plot::CityAttributes & CManager::GetAttributes(const GameCore::Map::Plot::Instance * pkPlot) {
    return pkPlot ? pkPlot->GetCityAttributes() : ms_empty;
}

// Linux XP2 RVA 0x286e3d0
const GameCore::Map::Plot::CityAttributes & CManager::GetAttributes(int iPlotIndex) {
    const auto* plot = Map::Get().GetPlot(iPlotIndex);
    if (plot) return plot->GetCityAttributes();
    return ms_empty;
}

// Linux XP2 RVA 0x286e710
GameCore::PlotCoord CManager::GetLocation(const GameCore::City::Instance * pkInstance) {
    if (pkInstance) return pkInstance->GetLocation();
    return GameCore::PlotCoord();
}

// Linux XP2 RVA 0x286e740
GameCore::PlotCoord CManager::GetLocation(const GameCore::District::Instance * pkInstance) {
    return pkInstance ? pkInstance->GetLocation() : GameCore::PlotCoord();
}

// Linux XP2 RVA 0x286e450
GameCore::Map::Plot::CityAttributes & CManager::EditAttributes(GameCore::Map::Plot::Instance * pkPlot) {
    return pkPlot->EditCityAttributes();
}

// Linux XP2 RVA 0x286e430
const GameCore::Map::Plot::CityAttributes & CManager::GetAttributes(const GameCore::PlotCoord & kLocation) {
    return GetAttributes(Map::Get().GetPlotIndex(kLocation));
}

// Linux XP2 RVA 0x286e4d0
const char * CManager::GetTypeName(const GameCore::District::Instance * pkDistrict) {
    if (pkDistrict) {
        const auto* district = Definitions::GetDistrictDefinitions().At(
            static_cast<uint>(pkDistrict->GetType()));
        if (district) return district->GetName();
    }
    return "Unknown District Type";
}

// Linux XP2 RVA 0x286e590
const char * CManager::GetOwnerCivilizationAdjective(const GameCore::District::Instance * pkDistrict) {
    if (pkDistrict) {
        const auto owner = pkDistrict->GetOwner();
        if (owner == GameCore::PlayerTypes(-1)) return "Unknown Owner";
        const auto* player = Player::Manager::Get().GetValidPlayer(owner);
        return player ? player->GetCivilizationAdjective() : "Unknown Owner";
    }
    return "Unknown Owner";
}

// Linux XP2 RVA 0x286e4b0
GameCore::Map::Plot::CityAttributes & CManager::EditAttributes(const GameCore::PlotCoord & kLocation) {
    return EditAttributes(Map::Get().GetPlotIndex(kLocation));
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x286e650
const char * CManager::GetName(const GameCore::Player::ComponentID & kID) {
    if (kID.GetType() == static_cast<GameCore::Player::ComponentID::Type>(2)) return GetName(GetCity(kID));
    return "Unknown City";
}

// Linux XP2 RVA 0x286e620
const char * CManager::GetName(const GameCore::City::Instance * pkCity) {
    if (pkCity && pkCity->GetName()) return pkCity->GetName();
    return "Unknown City";
}

// Linux XP2 RVA 0x286de80
GameCore::City::IInstancePtr CManager::GetCityAt(const GameCore::Interfaces::ICore & kParent,
                                                  const GameCore::PlotCoord & kLocation) {
    const auto cityID = Map::GetInstance(kParent).GetCities().GetCity(kLocation);
    return GetCity(kParent, cityID);
}

// Linux XP2 RVA 0x286dee0
GameCore::City::IInstancePtr CManager::GetCityAt(const GameCore::Interfaces::ICore & kParent,
                                                  uint uiPlotIndex) {
    const auto cityID = Map::GetInstance(kParent).GetCities().GetCity(uiPlotIndex);
    return GetCity(kParent, cityID);
}

// Linux XP2 RVA 0x286e340
GameCore::District::Instance * CManager::EditDistrictAt(uint uiPlotIndex) {
    const auto districtID = Map::Get().GetCities().GetDistrict(uiPlotIndex);
    return districtID.IsValid() ? EditDistrict(districtID.GetOwner(), districtID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e400
const GameCore::Map::Plot::CityAttributes & CManager::GetAttributes(int x, int y) {
    return GetAttributes(Map::Get().GetPlotIndex(x, y));
}

// Linux XP2 RVA 0x286e480
GameCore::Map::Plot::CityAttributes & CManager::EditAttributes(int x, int y) {
    return EditAttributes(Map::Get().GetPlotIndex(x, y));
}

// Linux XP2 RVA 0x286e770
GameCore::Player::CityID CManager::GetComponentID(const GameCore::City::Instance * pkInstance) {
    return pkInstance ? pkInstance->GetComponentID() : GameCore::Player::CityID();
}

// Linux XP2 RVA 0x286e790
GameCore::Player::DistrictID CManager::GetComponentID(const GameCore::District::Instance * pkInstance) {
    return pkInstance ? pkInstance->GetComponentID() : GameCore::Player::DistrictID();
}

} // namespace GameCore::City
