#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Definitions.h"
#include "Reconstruction/src/GameCore/Exports/Functions.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DealItem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnTimer.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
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
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbilityPermanent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/VictoryRequirements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMDEffects.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/Agenda.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.parts/Belief.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.parts/Difficulty.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.parts/GameSpeed.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.parts/Gossip.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.parts/Map.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.parts/Moment.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Definitions.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7ea40
void Definitions::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7ea50
void* Definitions::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7eaa0
void * Definitions::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IDefinitions1::GetInterfaceId()) {
        return static_cast<Interfaces::IDefinitions1*>(this);
    }
    if (guidInterface == Interfaces::IDefinitions2::GetInterfaceId()) {
        return static_cast<Interfaces::IDefinitions2*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c7eb20
void Definitions::Destroy() {
    delete this;
}

// Linux XP2 RVA 0x2c7eb40
unsigned int Definitions::GetTypeHash(GameCore::UnitTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetUnitDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7eb70
unsigned int Definitions::GetTypeIndex(GameCore::UnitTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetUnitDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7eba0
const char* Definitions::GetTypeName(GameCore::UnitTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetUnitDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7ebd0
const char* Definitions::GetTypeDisplayName(GameCore::UnitTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetUnitDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7ec00
unsigned int Definitions::GetTypeCount_Units() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetUnitDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7ec20
unsigned int Definitions::GetTypeHash(GameCore::BuildingTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetBuildingDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7ec50
unsigned int Definitions::GetTypeIndex(GameCore::BuildingTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetBuildingDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7ec80
const char* Definitions::GetTypeName(GameCore::BuildingTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetBuildingDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7ecb0
const char* Definitions::GetTypeDisplayName(GameCore::BuildingTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetBuildingDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7ece0
unsigned int Definitions::GetTypeCount_Buildings() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetBuildingDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7ed00
unsigned int Definitions::GetTypeHash(GameCore::CivilizationTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetCivilizationDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7ed30
unsigned int Definitions::GetTypeIndex(GameCore::CivilizationTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetCivilizationDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7ed60
const char* Definitions::GetTypeName(GameCore::CivilizationTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetCivilizationDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7ed90
const char* Definitions::GetTypeDisplayName(GameCore::CivilizationTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetCivilizationDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7edc0
unsigned int Definitions::GetTypeCount_Civilizations() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetCivilizationDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7ede0
unsigned int Definitions::GetTypeHash(GameCore::LeaderTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetLeaderDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7ee10
unsigned int Definitions::GetTypeIndex(GameCore::LeaderTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetLeaderDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7ee40
const char* Definitions::GetTypeName(GameCore::LeaderTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetLeaderDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7ee70
const char* Definitions::GetTypeDisplayName(GameCore::LeaderTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetLeaderDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7eea0
unsigned int Definitions::GetTypeCount_Leaders() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetLeaderDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7eec0
unsigned int Definitions::GetTypeHash(GameCore::ImprovementTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetImprovementDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7eef0
unsigned int Definitions::GetTypeIndex(GameCore::ImprovementTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetImprovementDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7ef20
const char* Definitions::GetTypeName(GameCore::ImprovementTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetImprovementDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7ef50
const char* Definitions::GetTypeDisplayName(GameCore::ImprovementTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetImprovementDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7ef80
unsigned int Definitions::GetTypeCount_Improvements() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetImprovementDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7efa0
unsigned int Definitions::GetTypeHash(GameCore::FeatureTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetFeatureDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7efd0
unsigned int Definitions::GetTypeIndex(GameCore::FeatureTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetFeatureDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f000
const char* Definitions::GetTypeName(GameCore::FeatureTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetFeatureDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f030
const char* Definitions::GetTypeDisplayName(GameCore::FeatureTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetFeatureDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f060
unsigned int Definitions::GetTypeCount_Features() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetFeatureDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7f080
unsigned int Definitions::GetTypeHash(GameCore::ResourceTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetResourceDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f0b0
unsigned int Definitions::GetTypeIndex(GameCore::ResourceTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetResourceDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f0e0
const char* Definitions::GetTypeName(GameCore::ResourceTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetResourceDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f110
const char* Definitions::GetTypeDisplayName(GameCore::ResourceTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetResourceDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f140
unsigned int Definitions::GetTypeCount_Resources() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetResourceDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7f160
unsigned int Definitions::GetTypeHash(GameCore::YieldTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetYieldDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f190
unsigned int Definitions::GetTypeIndex(GameCore::YieldTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetYieldDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f1c0
const char* Definitions::GetTypeName(GameCore::YieldTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetYieldDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f1f0
const char* Definitions::GetTypeDisplayName(GameCore::YieldTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetYieldDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f220
unsigned int Definitions::GetTypeCount_Yields() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetYieldDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7f240
unsigned int Definitions::GetTypeHash(GameCore::PolicyTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetPolicyDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f270
unsigned int Definitions::GetTypeIndex(GameCore::PolicyTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetPolicyDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f2a0
const char* Definitions::GetTypeName(GameCore::PolicyTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetPolicyDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f2d0
const char* Definitions::GetTypeDisplayName(GameCore::PolicyTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetPolicyDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f300
unsigned int Definitions::GetTypeCount_Policies() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetPolicyDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7f320
unsigned int Definitions::GetTypeHash(GameCore::DistrictTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetDistrictDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f350
unsigned int Definitions::GetTypeIndex(GameCore::DistrictTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetDistrictDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f380
const char* Definitions::GetTypeName(GameCore::DistrictTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetDistrictDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f3b0
const char* Definitions::GetTypeDisplayName(GameCore::DistrictTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetDistrictDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f3e0
unsigned int Definitions::GetTypeCount_Districts() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetDistrictDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7f400
unsigned int Definitions::GetTypeHash(GameCore::TerrainTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetTerrainDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f430
unsigned int Definitions::GetTypeIndex(GameCore::TerrainTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetTerrainDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f460
const char* Definitions::GetTypeName(GameCore::TerrainTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetTerrainDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f490
const char* Definitions::GetTypeDisplayName(GameCore::TerrainTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetTerrainDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f4c0
unsigned int Definitions::GetTypeCount_Terrain() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetTerrainDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7f4e0
unsigned int Definitions::GetTypeHash(GameCore::TerrainClassTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetTerrainClassDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f510
unsigned int Definitions::GetTypeIndex(GameCore::TerrainClassTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetTerrainClassDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f540
const char* Definitions::GetTypeName(GameCore::TerrainClassTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetTerrainClassDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f570
const char* Definitions::GetTypeDisplayName(GameCore::TerrainClassTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetTerrainClassDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f5a0
unsigned int Definitions::GetTypeCount_TerrainClass() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetTerrainClassDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7f5c0
unsigned int Definitions::GetTypeHash(GameCore::EraTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetEraDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f5f0
unsigned int Definitions::GetTypeIndex(GameCore::EraTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetEraDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f620
const char* Definitions::GetTypeName(GameCore::EraTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetEraDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f650
const char* Definitions::GetTypeDisplayName(GameCore::EraTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetEraDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f680
unsigned int Definitions::GetTypeCount_Eras() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetEraDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7f6a0
unsigned int Definitions::GetTypeHash(GameCore::GoodyHutTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetGoodyHutDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f6d0
unsigned int Definitions::GetTypeIndex(GameCore::GoodyHutTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetGoodyHutDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f700
const char* Definitions::GetTypeName(GameCore::GoodyHutTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetGoodyHutDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f730
const char* Definitions::GetTypeDisplayName(GameCore::GoodyHutTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetGoodyHutDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f760
unsigned int Definitions::GetTypeCount_GoodyHuts() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetGoodyHutDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7f780
unsigned int Definitions::GetTypeHash(GameCore::GameSpeedTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetGameSpeedDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f7b0
unsigned int Definitions::GetTypeIndex(GameCore::GameSpeedTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetGameSpeedDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f7e0
const char* Definitions::GetTypeName(GameCore::GameSpeedTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetGameSpeedDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f810
const char* Definitions::GetTypeDisplayName(GameCore::GameSpeedTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetGameSpeedDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f840
unsigned int Definitions::GetTypeCount_GameSpeeds() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetGameSpeedDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7f860
unsigned int Definitions::GetTypeHash(GameCore::MapSizeTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetMapDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f890
unsigned int Definitions::GetTypeIndex(GameCore::MapSizeTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetMapDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f8c0
const char* Definitions::GetTypeName(GameCore::MapSizeTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetMapDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f8f0
const char* Definitions::GetTypeDisplayName(GameCore::MapSizeTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetMapDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f920
unsigned int Definitions::GetTypeCount_MapSizes() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetMapDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7f940
unsigned int Definitions::GetTypeHash(GameCore::RouteTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetRouteDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f970
unsigned int Definitions::GetTypeIndex(GameCore::RouteTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetRouteDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7f9a0
const char* Definitions::GetTypeName(GameCore::RouteTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetRouteDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7f9d0
const char* Definitions::GetTypeDisplayName(GameCore::RouteTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetRouteDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7fa00
unsigned int Definitions::GetTypeCount_Routes() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetRouteDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7fa20
unsigned int Definitions::GetTypeHash(GameCore::Notifications::Types eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetNotificationDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7fa50
unsigned int Definitions::GetTypeIndex(GameCore::Notifications::Types eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetNotificationDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7fa80
const char* Definitions::GetTypeName(GameCore::Notifications::Types eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetNotificationDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7fab0
const char* Definitions::GetTypeDisplayName(GameCore::Notifications::Types eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetNotificationDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7fae0
unsigned int Definitions::GetTypeCount_Notifications() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetNotificationDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7fb00
unsigned int Definitions::GetTypeHash(GameCore::UnitPromotionTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetUnitPromotionDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7fb30
unsigned int Definitions::GetTypeIndex(GameCore::UnitPromotionTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetUnitPromotionDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7fb60
const char* Definitions::GetTypeName(GameCore::UnitPromotionTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetUnitPromotionDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7fb90
const char* Definitions::GetTypeDisplayName(GameCore::UnitPromotionTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetUnitPromotionDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7fbc0
unsigned int Definitions::GetTypeCount_UnitPromotions() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetUnitPromotionDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7fbe0
unsigned int Definitions::GetTypeHash(GameCore::HandicapTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetDifficultyDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7fc10
unsigned int Definitions::GetTypeIndex(GameCore::HandicapTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetDifficultyDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7fc40
const char* Definitions::GetTypeName(GameCore::HandicapTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetDifficultyDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7fc70
const char* Definitions::GetTypeDisplayName(GameCore::HandicapTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetDifficultyDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7fca0
unsigned int Definitions::GetTypeCount_Handicaps() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetDifficultyDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7fcc0
unsigned int Definitions::GetTypeHash(GameCore::VictoryTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetVictoryDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7fcf0
unsigned int Definitions::GetTypeIndex(GameCore::VictoryTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetVictoryDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7fd20
const char* Definitions::GetTypeName(GameCore::VictoryTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetVictoryDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7fd50
const char* Definitions::GetTypeDisplayName(GameCore::VictoryTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetVictoryDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7fd80
unsigned int Definitions::GetTypeCount_Victories() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetVictoryDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7fda0
unsigned int Definitions::GetTypeHash(GameCore::AgendaTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetAgendaDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7fdd0
unsigned int Definitions::GetTypeIndex(GameCore::AgendaTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetAgendaDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7fe00
const char* Definitions::GetTypeName(GameCore::AgendaTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetAgendaDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7fe30
const char* Definitions::GetTypeDisplayName(GameCore::AgendaTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetAgendaDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7fe60
unsigned int Definitions::GetTypeCount_Agendas() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetAgendaDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7fe80
unsigned int Definitions::GetTypeHash(GameCore::Diplomacy::Deal::Item::Types eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetDealItemDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7feb0
unsigned int Definitions::GetTypeIndex(GameCore::Diplomacy::Deal::Item::Types eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetDealItemDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7fee0
const char* Definitions::GetTypeName(GameCore::Diplomacy::Deal::Item::Types eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetDealItemDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7ff10
const char* Definitions::GetTypeDisplayName(GameCore::Diplomacy::Deal::Item::Types eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetDealItemDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7ff40
unsigned int Definitions::GetTypeCount_DealItems() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetDealItemDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c7ff60
unsigned int Definitions::GetTypeHash(GameCore::GossipTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetGossipDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7ff90
unsigned int Definitions::GetTypeIndex(GameCore::GossipTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetGossipDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c7ffc0
const char* Definitions::GetTypeName(GameCore::GossipTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetGossipDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c7fff0
const char* Definitions::GetTypeDisplayName(GameCore::GossipTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayDescriptionT(GameCore::Definitions::GetGossipDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80020
unsigned int Definitions::GetTypeCount_Gossips() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetGossipDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c80040
unsigned int Definitions::GetTypeHash(GameCore::MomentTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetMomentDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80070
unsigned int Definitions::GetTypeIndex(GameCore::MomentTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetMomentDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c800a0
const char* Definitions::GetTypeName(GameCore::MomentTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetMomentDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c800d0
const char* Definitions::GetTypeDisplayName(GameCore::MomentTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayDescriptionT(GameCore::Definitions::GetMomentDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80100
unsigned int Definitions::GetTypeCount_Moments() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetMomentDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c80120
unsigned int Definitions::GetTypeHash(GameCore::WMDTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetWMDDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80150
unsigned int Definitions::GetTypeIndex(GameCore::WMDTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetWMDDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80180
const char* Definitions::GetTypeName(GameCore::WMDTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetWMDDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c801b0
const char* Definitions::GetTypeDisplayName(GameCore::WMDTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetWMDDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c801e0
unsigned int Definitions::GetTypeCount_WMDs() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetWMDDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c80200
unsigned int Definitions::GetTypeHash(GameCore::ContinentTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetContinentDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80230
unsigned int Definitions::GetTypeIndex(GameCore::ContinentTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetContinentDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80260
const char* Definitions::GetTypeName(GameCore::ContinentTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetContinentDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80290
const char* Definitions::GetTypeDisplayName(GameCore::ContinentTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayDescriptionT(GameCore::Definitions::GetContinentDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c802c0
unsigned int Definitions::GetTypeCount_Continents() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetContinentDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c802e0
unsigned int Definitions::GetTypeHash(GameCore::GovernmentTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetGovernmentDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80310
unsigned int Definitions::GetTypeIndex(GameCore::GovernmentTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetGovernmentDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80340
const char* Definitions::GetTypeName(GameCore::GovernmentTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetGovernmentDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80370
const char* Definitions::GetTypeDisplayName(GameCore::GovernmentTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetGovernmentDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c803a0
unsigned int Definitions::GetTypeCount_Governments() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetGovernmentDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c803c0
unsigned int Definitions::GetTypeHash(GameCore::CivicTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetCivicDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c803f0
unsigned int Definitions::GetTypeIndex(GameCore::CivicTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetCivicDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80420
const char* Definitions::GetTypeName(GameCore::CivicTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetCivicDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80450
const char* Definitions::GetTypeDisplayName(GameCore::CivicTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetCivicDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80480
unsigned int Definitions::GetTypeCount_Civics() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetCivicDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c804a0
unsigned int Definitions::GetTypeHash(GameCore::TechTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetTechnologyDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c804d0
unsigned int Definitions::GetTypeIndex(GameCore::TechTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetTechnologyDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80500
const char* Definitions::GetTypeName(GameCore::TechTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetTechnologyDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80530
const char* Definitions::GetTypeDisplayName(GameCore::TechTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetTechnologyDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80560
unsigned int Definitions::GetTypeCount_Techs() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetTechnologyDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c80580
unsigned int Definitions::GetTypeHash(GameCore::ReligionTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetReligionDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c805b0
unsigned int Definitions::GetTypeIndex(GameCore::ReligionTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetReligionDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c805e0
const char* Definitions::GetTypeName(GameCore::ReligionTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetReligionDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80610
const char* Definitions::GetTypeDisplayName(GameCore::ReligionTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetReligionDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80640
unsigned int Definitions::GetTypeCount_Religions() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetReligionDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c80660
unsigned int Definitions::GetTypeHash(GameCore::BeliefTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetBeliefDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80690
unsigned int Definitions::GetTypeIndex(GameCore::BeliefTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetBeliefDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c806c0
const char* Definitions::GetTypeName(GameCore::BeliefTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetBeliefDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c806f0
const char* Definitions::GetTypeDisplayName(GameCore::BeliefTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetBeliefDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80720
unsigned int Definitions::GetTypeCount_Beliefs() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetBeliefDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c80740
unsigned int Definitions::GetTypeHash(GameCore::ProjectTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetProjectDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80770
unsigned int Definitions::GetTypeIndex(GameCore::ProjectTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetProjectDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c807a0
const char* Definitions::GetTypeName(GameCore::ProjectTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetProjectDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c807d0
const char* Definitions::GetTypeDisplayName(GameCore::ProjectTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetProjectDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80800
unsigned int Definitions::GetTypeCount_Projects() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetProjectDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c80820
unsigned int Definitions::GetTypeHash(GameCore::GreatPersonIndividualTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetGreatPersonIndividualDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80850
unsigned int Definitions::GetTypeIndex(GameCore::GreatPersonIndividualTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetGreatPersonIndividualDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80880
const char* Definitions::GetTypeName(GameCore::GreatPersonIndividualTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetGreatPersonIndividualDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c808b0
const char* Definitions::GetTypeDisplayName(GameCore::GreatPersonIndividualTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetGreatPersonIndividualDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c808e0
unsigned int Definitions::GetTypeCount_GreatPersonIndividuals() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetGreatPersonIndividualDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c80900
unsigned int Definitions::GetTypeHash(GameCore::TurnTimerTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetTurnTimerDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80930
unsigned int Definitions::GetTypeIndex(GameCore::TurnTimerTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetTurnTimerDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80960
const char* Definitions::GetTypeName(GameCore::TurnTimerTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetTurnTimerDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80990
const char* Definitions::GetTypeDisplayName(GameCore::TurnTimerTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetTurnTimerDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c809c0
unsigned int Definitions::GetTypeCount_TurnTimers() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetTurnTimerDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c809e0
unsigned int Definitions::GetTypeHash(GameCore::RandomEventTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetRandomEventDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80a10
unsigned int Definitions::GetTypeIndex(GameCore::RandomEventTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetRandomEventDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80a40
const char* Definitions::GetTypeName(GameCore::RandomEventTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetRandomEventDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80a70
const char* Definitions::GetTypeDisplayName(GameCore::RandomEventTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetRandomEventDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80aa0
unsigned int Definitions::GetTypeCount_RandomEvents() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetRandomEventDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c80ac0
unsigned int Definitions::GetTypeHash(GameCore::UnitAbilityTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeHashT(GameCore::Definitions::GetUnitAbilityDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80b00
unsigned int Definitions::GetTypeIndex(GameCore::UnitAbilityTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeIndexT(GameCore::Definitions::GetUnitAbilityDefinitions(), eType);
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2c80b40
const char* Definitions::GetTypeName(GameCore::UnitAbilityTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeNameT(GameCore::Definitions::GetUnitAbilityDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80b80
const char* Definitions::GetTypeDisplayName(GameCore::UnitAbilityTypes eType) {
    if (GameCore::Context::Globals::GetDefinitions())
        return GetTypeDisplayNameT(GameCore::Definitions::GetUnitAbilityDefinitions(), eType);
    return nullptr;
}

// Linux XP2 RVA 0x2c80bc0
unsigned int Definitions::GetTypeCount_UnitAbilityTypes() {
    if (GameCore::Context::Globals::GetDefinitions())
        return GameCore::Definitions::GetUnitAbilityDefinitions().GetCount();
    return 0;
}

// Linux XP2 RVA 0x2c80bf0
GameCore::Interfaces::IFeatureDefinition1* Definitions::GetDefinition(GameCore::FeatureTypes) {
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
Definitions::Definitions() = default;
}
