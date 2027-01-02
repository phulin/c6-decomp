#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityOperations.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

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

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

#include <algorithm>

#include <cstring>

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"

#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"

#include "Civ6/Src/GameCore/Shared/XP2/CityOperations/XP2_City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveDistrict.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP1.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_MODE.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ILogging.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Economic_Shared.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"

#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"

#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace Serialization {

static const int CurrentVersion = 16;

OStream & operator<<(OStream &, const GameCore::OrderTypes &);

OStream & operator<<(OStream &, const GameCore::UnitTypes &);

OStream & operator<<(OStream &, const GameCore::MilitaryFormationTypes &);

OStream & operator<<(OStream &, const GameCore::BuildingTypes &);

OStream & operator<<(OStream &, const GameCore::DistrictTypes &);

OStream & operator<<(OStream &, const GameCore::ProjectTypes &);

OStream & operator<<(OStream &, const GameCore::PlotCoord &);

IStream & operator>>(IStream &, GameCore::OrderTypes &);

IStream & operator>>(IStream &, GameCore::UnitTypes &);

IStream & operator>>(IStream &, GameCore::MilitaryFormationTypes &);

IStream & operator>>(IStream &, GameCore::BuildingTypes &);

IStream & operator>>(IStream &, GameCore::DistrictTypes &);

IStream & operator>>(IStream &, GameCore::ProjectTypes &);

IStream & operator>>(IStream &, GameCore::PlotCoord &);

} // namespace Serialization

namespace GameCore {

 extern YieldTypes YIELD_PRODUCTION;

} // namespace GameCore

namespace GameCore::City {

static const int CurrentVersion = 2;

} // namespace GameCore::City

namespace Serialization {

// Linux XP2 RVA 0x284c120
OStream& operator<<(OStream& stream, const GameCore::City::FeatureOverride& value) {
    stream << CurrentVersion;
    stream << value.eDistrict;
    stream << value.eFeature;
    return stream;
}

// Linux XP2 RVA 0x284c160
IStream& operator>>(IStream& stream, GameCore::City::FeatureOverride& value) {
    int version;
    stream >> version;
    stream >> value.eDistrict;
    stream >> value.eFeature;
    return stream;
}

// Linux XP2 RVA 0x284c1a0
OStream& operator<<(OStream& stream, const GameCore::City::DistrictBuildingProductionModifier& value) {
    stream << CurrentVersion;
    stream << value.m_eDistrict;
    stream << value.m_iModifier;
    return stream;
}

// Linux XP2 RVA 0x284c1e0
IStream& operator>>(IStream& stream, GameCore::City::DistrictBuildingProductionModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eDistrict;
    stream >> value.m_iModifier;
    return stream;
}

// Linux XP2 RVA 0x284c220
OStream& operator<<(OStream& stream, const GameCore::City::BuildQueue& value) {
    (void)GameCore::Definitions::GetUnitDefinitions();
    stream << CurrentVersion;

    stream << static_cast<uint>(value.GetSize());
    for (uint i = 0; i < value.GetSize(); ++i) {
        const GameCore::City::BuildQueueNode* node = value.GetAt(i);
        stream << static_cast<GameCore::City::Operations::Types::TypeHash>(0x2c0f4a46u);
        value.Write(stream, *node);
    }

    stream << value.m_eYield;
    stream << value.m_xWonderProductionMultiplier;
    stream << value.m_xRiverDistrictProductionMultiplier;
    stream << value.m_xRiverWonderProductionMultiplier;
    stream << value.m_xBuildingProductionModifier;
    stream << value.m_xBuildingNonWonderProductionModifier;
    stream << value.m_xCityUnitProductionModifier;
    stream << value.m_xDistrictProductionModifier;
    stream << value.m_xAdjacentCityRiverBuildingProductionMultiplier;
    stream << value.m_xAdjacentCityRiverDistrictProductionMultiplier;

    WriteIndexHashArray(stream, &value.m_axDistrictAdjacentNaturalWonderProductionModifier.front(),
                        GameCore::Definitions::GetFeatureDefinitions());
    WriteIndexHashArray(stream, &value.m_axWonderAdjacentNaturalWonderProductionModifier.front(),
                        GameCore::Definitions::GetFeatureDefinitions());
    WriteIndexHashArray(stream, &value.m_axBuildingProgress.front(),
                        GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexHashArray(stream, &value.m_aiConstructionPlot.front(),
                        GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexHashArray(stream, &value.m_axUnitProgress.front(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, &value.m_axDistrictProgress.front(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, &value.m_axProjectProgress.front(),
                        GameCore::Definitions::GetProjectDefinitions());
    WriteIndexHashArray(stream, &value.m_aiZoningPlot.front(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, &value.m_axBuildingProductionMultiplier.front(),
                        GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexHashArray(stream, &value.m_axUnitProductionMultiplier.front(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, &value.m_axDistrictProductionMultiplier.front(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, &value.m_aiExtraUnitCopy.front(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, &value.m_abFeaturesValidWonders.front(),
                        GameCore::Definitions::GetFeatureDefinitions());

    stream << value.m_xProductionOverflow;
    stream << value.m_xProductionSalvage;
    stream << value.m_aFeatureOverrides;
    WriteIndexHashArray(stream, &value.m_axCorpsArmyDiscount.front(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, &value.m_axProjectProductionMultiplier.front(),
                        GameCore::Definitions::GetProjectDefinitions());
    stream << value.m_uiPreviousProductionTypeHash;
    stream << value.m_bIgnoreStrategicResourceRequirements;
    stream << value.m_xStrategicResourceRequirementModifier;
    stream << value.m_aDistrictBuildingProductionModifiers;
    return stream;
}

// Linux XP2 RVA 0x284c6e0
IStream& operator>>(IStream& stream, GameCore::City::BuildQueue& value) {
    value.Reset();

    (void)GameCore::Definitions::GetUnitDefinitions();
    const auto& districtDefinitions = GameCore::Definitions::GetDistrictDefinitions();
    (void)GameCore::Definitions::GetFeatureDefinitions();

    int version;
    stream >> version;
    uint count;
    stream >> count;
    for (uint i = 0; i < count; ++i) {
        uint typeHash;
        stream >> typeHash;
        GameCore::City::BuildQueueNode node;
        value.Read(stream, node);
        value.PushBack(node);
    }

    stream >> value.m_eYield;
    ReadVersioned(stream, value.m_xWonderProductionMultiplier, version, 2, 0);
    stream >> value.m_xRiverDistrictProductionMultiplier;
    stream >> value.m_xRiverWonderProductionMultiplier;
    if (version >= 10) {
        stream >> value.m_xBuildingProductionModifier;
        ReadVersioned(stream, value.m_xBuildingNonWonderProductionModifier, version, 15, 1);
        stream >> value.m_xCityUnitProductionModifier;
        stream >> value.m_xDistrictProductionModifier;
    }
    ReadVersioned(stream, value.m_xAdjacentCityRiverBuildingProductionMultiplier, version, 12, 1);
    ReadVersioned(stream, value.m_xAdjacentCityRiverDistrictProductionMultiplier, version, 12, 1);

    if (version >= 11) {
        ReadIndexHashArray(stream, &value.m_axDistrictAdjacentNaturalWonderProductionModifier.front(),
                           GameCore::Definitions::GetFeatureDefinitions());
        ReadIndexHashArray(stream, &value.m_axWonderAdjacentNaturalWonderProductionModifier.front(),
                           GameCore::Definitions::GetFeatureDefinitions());
    }
    ReadIndexHashArray(stream, &value.m_axBuildingProgress.front(),
                       GameCore::Definitions::GetBuildingDefinitions());
    ReadIndexHashArray(stream, &value.m_aiConstructionPlot.front(),
                       GameCore::Definitions::GetBuildingDefinitions());
    ReadIndexHashArray(stream, &value.m_axUnitProgress.front(),
                       GameCore::Definitions::GetUnitDefinitions());
    ReadIndexHashArray(stream, &value.m_axDistrictProgress.front(),
                       GameCore::Definitions::GetDistrictDefinitions());
    ReadIndexHashArray(stream, &value.m_axProjectProgress.front(),
                       GameCore::Definitions::GetProjectDefinitions());
    ReadIndexHashArray(stream, &value.m_aiZoningPlot.front(),
                       GameCore::Definitions::GetDistrictDefinitions());
    ReadIndexHashArray(stream, &value.m_axBuildingProductionMultiplier.front(),
                       GameCore::Definitions::GetBuildingDefinitions());
    ReadIndexHashArray(stream, &value.m_axUnitProductionMultiplier.front(),
                       GameCore::Definitions::GetUnitDefinitions());
    if (version >= 6) {
        ReadIndexHashArray(stream, &value.m_axDistrictProductionMultiplier.front(),
                           GameCore::Definitions::GetDistrictDefinitions());
    } else {
        value.m_axDistrictProductionMultiplier.clear();
        const int count = districtDefinitions.GetCount();
        FixedPointT<8> one(1);
        value.m_axDistrictProductionMultiplier.resize(count, one);
    }
    ReadIndexHashArray(stream, &value.m_aiExtraUnitCopy.front(),
                       GameCore::Definitions::GetUnitDefinitions());
    ReadIndexHashArray(stream, &value.m_abFeaturesValidWonders.front(),
                       GameCore::Definitions::GetFeatureDefinitions());

    stream >> value.m_xProductionOverflow;
    if (version >= 16) {
        stream >> value.m_xProductionSalvage;
    } else {
        value.m_xProductionSalvage = 0;
    }
    stream >> value.m_aFeatureOverrides;

    if (version >= 4) {
        ReadIndexHashArray(stream, &value.m_axCorpsArmyDiscount.front(),
                           GameCore::Definitions::GetUnitDefinitions());
    } else {
        FixedPointT<8> discarded;
        stream >> discarded;
    }

    if (version >= 7) {
        ReadIndexHashArray(stream, &value.m_axProjectProductionMultiplier.front(),
                           GameCore::Definitions::GetProjectDefinitions());
    } else if (version >= 5) {
        FixedPointT<8> projectMultiplier;
        stream >> projectMultiplier;
        const auto& projectDefinitions = GameCore::Definitions::GetProjectDefinitions();
        auto project = projectDefinitions.begin();
        const auto end = projectDefinitions.end();
        for (; project != end; ++project) {
            const auto* definition = *project;
            if (definition) {
                const GameCore::ProjectTypes eProject =
                    static_cast<GameCore::ProjectTypes>(definition->GetCollectionIndex());
                value.m_axProjectProductionMultiplier[static_cast<int>(eProject)] = projectMultiplier;
            }
        }
    }

    ReadVersioned(stream, value.m_uiPreviousProductionTypeHash, version, 8, 0);
    ReadVersioned(stream, value.m_bIgnoreStrategicResourceRequirements, version, 9, false);
    ReadVersioned(stream, value.m_xStrategicResourceRequirementModifier, version, 13, 0);
    ReadVersioned(stream, value.m_aDistrictBuildingProductionModifiers, version, 14,
                  value.m_aDistrictBuildingProductionModifiers);
    return stream;
}

} // namespace Serialization

// Linux XP2 RVA 0x284d180
bool GameCore::City::BuildQueueNode::Read(::Serialization::IStream &) { return true; }

// Linux XP2 RVA 0x284d190
bool GameCore::City::BuildQueueNode::Write(::Serialization::OStream &) const { return true; }

// Linux XP2 RVA 0x284d1a0
bool GameCore::City::BuildQueueNode::Read(const ::Data::TypedVariantMap & kParameters) {
    GameCore::City::Operations::Build::ClassParameters::Read(kParameters);
    if (const auto *directive = GameCore::Utilities::FindVariant(kParameters, 0x053af4aeu))
        eDirective = static_cast<GameCore::OrderTypes>(directive->GetValue().m_iValue);
    if (const auto *flags = GameCore::Utilities::FindVariant(kParameters, 0xc65a8ea6u))
        iFlags = static_cast<int>(*flags);
    return true;
}

// Linux XP2 RVA 0x284d200
bool GameCore::City::BuildQueueNode::Write(::Data::TypedVariantMap &) const { return false; }

// Linux XP2 RVA 0x284d210
AutoVariableString GameCore::City::BuildQueueNode::toString() const {
    AutoVariableString parameters = GameCore::City::Operations::Build::ClassParameters::toString();
    AutoVariableString result;
    result.reserve(0x100);
    result.sprintf("production type: %d, flags: %d", eDirective, iFlags);
    result += parameters;
    return result;
}

// The wonder feature lookup can unwind while CanConstruct owns its three plot lists.

// Linux XP2 RVA 0x284d2a0
GameCore::City::BuildQueue::BuildQueue() : m_pCity(nullptr) {
    GameCore::Utilities::MakeHash("CITY_BUILD_QUEUE_LOG");
    GameCore::Context::Globals::GetLogging()->SetLogFileName(
        0, L"City_BuildQueue.csv", 0,
        "Game Turn, City, Production Added, Current Item, Current Production, Production Needed, Overflow");
    GameCore::Context::Globals::GetLogging()->SetTypeEnabled(0, true);
}

// Linux XP2 RVA 0x284d620
GameCore::City::BuildQueue::~BuildQueue() {
    if (m_pCity.get()) {
        RemoveAllIncompleteBuildings();
        RemoveAll();
        Reset();
    }
}

namespace GameCore::City {

// Linux XP2 RVA 0x284d8a0
void BuildQueue::Initialize(GameCore::City::Instance * pCity, GameCore::YieldTypes eYield) {
    m_pCity = pCity;
    m_eYield = eYield;
    Reset();
}

// Linux XP2 RVA 0x284cc90
void BuildQueue::Reset() {
    const uint buildingCount = Definitions::GetBuildingDefinitions().GetCount();
    m_axBuildingProgress.clear();
    m_axBuildingProgress.resize(buildingCount, FixedPoint(0));
    m_aiConstructionPlot.clear();
    m_aiConstructionPlot.resize(buildingCount, -1);

    const uint unitCount = Definitions::GetUnitDefinitions().GetCount();
    m_axUnitProgress.clear();
    m_axUnitProgress.resize(unitCount, FixedPoint(0));
    const uint districtCount = Definitions::GetDistrictDefinitions().GetCount();
    m_axDistrictProgress.clear();
    m_axDistrictProgress.resize(districtCount, FixedPoint(0));
    const uint projectCount = Definitions::GetProjectDefinitions().GetCount();
    m_axProjectProgress.clear();
    m_axProjectProgress.resize(projectCount, FixedPoint(0));
    m_aiZoningPlot.clear();
    m_aiZoningPlot.resize(districtCount, -1);

    m_axBuildingProductionMultiplier.clear();
    m_axBuildingProductionMultiplier.resize(buildingCount, FixedPoint(1));
    m_axUnitProductionMultiplier.clear();
    m_axUnitProductionMultiplier.resize(unitCount, FixedPoint(0));
    m_axDistrictProductionMultiplier.clear();
    m_axDistrictProductionMultiplier.resize(districtCount, FixedPoint(1));
    m_axProjectProductionMultiplier.clear();
    m_axProjectProductionMultiplier.resize(projectCount, FixedPoint(1));
    m_aiExtraUnitCopy.clear();
    m_aiExtraUnitCopy.resize(unitCount, 0);

    const uint featureCount = Definitions::GetFeatureDefinitions().GetCount();
    m_aFeatureOverrides.clear();
    m_abFeaturesValidWonders.clear();
    m_abFeaturesValidWonders.resize(featureCount, false);
    m_kNodes.clear();

    m_xProductionOverflow = 0;
    m_xProductionSalvage = 0;
    m_xWonderProductionMultiplier = 1;
    m_xRiverDistrictProductionMultiplier = 1;
    m_xRiverWonderProductionMultiplier = 1;
    m_xBuildingProductionModifier = 1;
    m_xBuildingNonWonderProductionModifier = 1;
    m_xCityUnitProductionModifier = 1;
    m_xDistrictProductionModifier = 1;
    m_xAdjacentCityRiverBuildingProductionMultiplier = 1;
    m_xAdjacentCityRiverDistrictProductionMultiplier = 1;
    m_axDistrictAdjacentNaturalWonderProductionModifier.clear();
    m_axDistrictAdjacentNaturalWonderProductionModifier.resize(featureCount, FixedPoint(1));
    m_axWonderAdjacentNaturalWonderProductionModifier.clear();
    m_axWonderAdjacentNaturalWonderProductionModifier.resize(featureCount, FixedPoint(1));
    m_axCorpsArmyDiscount.clear();
    m_axCorpsArmyDiscount.resize(unitCount, FixedPoint(0));
    m_uiPreviousProductionTypeHash = 0;
    m_bRequiresFrontCheck = false;
    m_bIgnoreStrategicResourceRequirements = false;
    m_xStrategicResourceRequirementModifier = 0;
    m_aDistrictBuildingProductionModifiers.clear();
}

} // namespace GameCore::City

// Linux XP2 RVA 0x284d8f0
GameCore::City::BuildQueue & GameCore::City::BuildQueue::operator=(GameCore::City::BuildQueue && rhs) {
    m_eYield = rhs.m_eYield;
    m_xWonderProductionMultiplier = rhs.m_xWonderProductionMultiplier;
    m_xRiverDistrictProductionMultiplier = rhs.m_xRiverDistrictProductionMultiplier;
    m_xRiverWonderProductionMultiplier = rhs.m_xRiverWonderProductionMultiplier;
    m_xBuildingProductionModifier = rhs.m_xBuildingProductionModifier;
    m_xBuildingNonWonderProductionModifier = rhs.m_xBuildingNonWonderProductionModifier;
    m_xCityUnitProductionModifier = rhs.m_xCityUnitProductionModifier;
    m_xDistrictProductionModifier = rhs.m_xDistrictProductionModifier;
    m_xAdjacentCityRiverBuildingProductionMultiplier = rhs.m_xAdjacentCityRiverBuildingProductionMultiplier;
    m_xAdjacentCityRiverDistrictProductionMultiplier = rhs.m_xAdjacentCityRiverDistrictProductionMultiplier;
    m_axDistrictAdjacentNaturalWonderProductionModifier = std::move(rhs.m_axDistrictAdjacentNaturalWonderProductionModifier);
    m_axWonderAdjacentNaturalWonderProductionModifier = std::move(rhs.m_axWonderAdjacentNaturalWonderProductionModifier);
    m_axCorpsArmyDiscount = std::move(rhs.m_axCorpsArmyDiscount);
    m_xProductionOverflow = rhs.m_xProductionOverflow;
    m_xProductionSalvage = rhs.m_xProductionSalvage;
    m_axBuildingProgress = std::move(rhs.m_axBuildingProgress);
    m_aiConstructionPlot = std::move(rhs.m_aiConstructionPlot);
    m_axUnitProgress = std::move(rhs.m_axUnitProgress);
    m_axDistrictProgress = std::move(rhs.m_axDistrictProgress);
    m_axProjectProgress = std::move(rhs.m_axProjectProgress);
    m_aiZoningPlot = std::move(rhs.m_aiZoningPlot);
    m_axBuildingProductionMultiplier = std::move(rhs.m_axBuildingProductionMultiplier);
    m_axUnitProductionMultiplier = std::move(rhs.m_axUnitProductionMultiplier);
    m_axDistrictProductionMultiplier = std::move(rhs.m_axDistrictProductionMultiplier);
    m_axProjectProductionMultiplier = std::move(rhs.m_axProjectProductionMultiplier);
    m_aiExtraUnitCopy = std::move(rhs.m_aiExtraUnitCopy);
    m_abFeaturesValidWonders = std::move(rhs.m_abFeaturesValidWonders);
    m_aFeatureOverrides = std::move(rhs.m_aFeatureOverrides);
    m_uiPreviousProductionTypeHash = rhs.m_uiPreviousProductionTypeHash;
    m_bIgnoreStrategicResourceRequirements = rhs.m_bIgnoreStrategicResourceRequirements;
    m_xStrategicResourceRequirementModifier = rhs.m_xStrategicResourceRequirementModifier;
    m_aDistrictBuildingProductionModifiers = std::move(rhs.m_aDistrictBuildingProductionModifiers);
    GameCore::City::BuildQueueType::operator=(std::move(rhs));
    return *this;
}

namespace GameCore::City {

// Linux XP2 RVA 0x284db60
void BuildQueue::PopFront() {
    JustPopFront();
    DoNewFrontCheck();
}

// Linux XP2 RVA 0x284db80
void BuildQueue::JustPopFront() {
    OnRemoveFrontEntry();
    GetQueue().PopFront();
    if (GetQueue().GetSize() > 0) m_bRequiresFrontCheck = true;
}

// Linux XP2 RVA 0x284dbc0
bool BuildQueue::DoNewFrontCheck() {
    if (m_bRequiresFrontCheck && !Game::GetInstance().IsUninitializing()) {
        m_bRequiresFrontCheck = false;
        if (GetQueue().GetSize() > 0) {
            const bool bResult = OnNewFrontEntry();
            if (bResult) {
                Reporting::Event::Send(0x92492f56, GetCity().GetComponentID(), int(0xd3a03c77u), 0);
            }
            return bResult;
        }
    }
    return false;
}

// Linux XP2 RVA 0x284dd50
void BuildQueue::PushFront(const GameCore::City::Operations::Operation & kNode) {
    OnRemoveFrontEntry();
    BuildQueueNode node;
    CopyFromOperationNode(node, kNode);
    GetQueue().PushFront(node);
    m_bRequiresFrontCheck = true;
    DoNewFrontCheck();
}

} // namespace GameCore::City

// Linux XP2 RVA 0x284de20
void GameCore::City::BuildQueue::Clear() {
    OnRemoveFrontEntry();
    if (GetQueue().GetSize() <= 0) return;
    GetQueue().Clear();
    Reporting::Event::Send(0x92492f56, GetCity().GetComponentID(), 0x6f471c0c);
}

// Linux XP2 RVA 0x284de90
void GameCore::City::BuildQueue::DoFoundCity() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x284dea0
void BuildQueue::DoBuilds() {
    GameCore::City::Instance& kCity = EditCity();
    const ProductionKind eProductionKind = GetCurrentProductionKind();
    GameAttribute kProgress = kCity.CalculateYield(m_eYield, eProductionKind, false);
    GameAttribute kUnmodifiedProgress =
        kCity.CalculateYield(m_eYield, GameCore::DefinitionTypes::TypeHash(0), false);

    EditCity().m_aProjectYield.edit().Reset(FixedPoint(0));
    EditCity().m_uiProjectYieldProjectHash.edit() = uint(-1);

    const FixedPoint xModifiedProgress = kProgress.Value();
    const FixedPoint xUnmodifiedProgress = kUnmodifiedProgress.Value();

    AddProgress(xModifiedProgress, xUnmodifiedProgress, true);
}

// Linux XP2 RVA 0x284e390
void BuildQueue::AddProgress(GameCore::FixedPoint xProgress) {
    AddProgress(xProgress, xProgress, true);
}

// Linux XP2 RVA 0x284e030
void BuildQueue::AddProgress(GameCore::FixedPoint xProgress, GameCore::FixedPoint xMaxOverflowProgress,
    bool bKeepOverflow) {
    const auto eCurrentProductionBuilding = GetCurrentProductionBuilding();
    if (eCurrentProductionBuilding != BuildingTypes::NO_BUILDING) {
        GameCore::Requirements::Results kResults;
        if (!CanConstruct(eCurrentProductionBuilding, kResults, false, false, false, false, true)) {
            PopFront();
            CheckProduction();
        }
    }

    const auto* pFront = Front();
    if (!pFront) {
        if (bKeepOverflow) m_xProductionOverflow += xMaxOverflowProgress;
        CheckProduction();
        return;
    }

    ProgressUpdateParameters kParams;
    kParams.xProgress = xProgress + m_xProductionOverflow;
    const FixedPoint xCurrentProgress = GetCurrentBuildProgress();
    const int iRequiredProgress = GetCurrentBuildProgressRequired();
    FixedPoint xRemainingProgress = FixedPoint(iRequiredProgress) - xCurrentProgress;
    if (!xRemainingProgress.IsPositive()) xRemainingProgress = 0;

    if (pFront->eDirective == OrderTypes::ORDER_TRAIN) {
        UpdateUnitProgress(pFront, kParams);
    } else if (pFront->eDirective == OrderTypes::ORDER_CONSTRUCT) {
        UpdateBuildingProgress(pFront, kParams);
    } else if (pFront->eDirective == OrderTypes::ORDER_ZONE) {
        UpdateDistrictProgress(pFront, kParams);
    } else if (pFront->eDirective == OrderTypes::ORDER_ADVANCE) {
        UpdateProjectProgress(pFront, kParams);
    }

    m_xProductionOverflow = 0;
    BuildProgressStatus kBuildStatus;
    const bool bCompleted = CheckIfBuildFinished(kBuildStatus);
    if (bCompleted) {
        if (bKeepOverflow) {
            if (xMaxOverflowProgress >= xRemainingProgress) {
                if (xMaxOverflowProgress < xProgress)
                    m_xProductionOverflow = xMaxOverflowProgress - xRemainingProgress;
                else
                    m_xProductionOverflow = xProgress - xRemainingProgress;
                if (!m_xProductionOverflow.IsPositive()) m_xProductionOverflow = 0;
            } else {
                m_xProductionOverflow = 0;
            }
        } else {
            m_xProductionOverflow = 0;
        }
    }

    auto* log = Context::Globals::GetLogging()->GetLogFile(0);
    if (log) {
        log->Message("%d, %s, %3.1f, %s, %3.1f, %d, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(), m_pCity->GetName(), kParams.xProgress.AsFloat(),
            kParams.itemBeingBuilt.c_str(), kParams.xCurrentProgress.AsFloat(), iRequiredProgress,
            m_xProductionOverflow.AsFloat());
    }
    if (bCompleted) DoNewFrontCheck();
    CheckProduction();
}

// Linux XP2 RVA 0x2850f40
void BuildQueue::AddSalvageProgress(GameCore::FixedPoint xSalvageProgress) {
    const auto* player = Player::Manager::Get().GetValidPlayer(GetCity().GetOwner());
    if (!player) return;
    if (player->IsTurnActive()) AddProgress(xSalvageProgress);
    else m_xProductionSalvage += xSalvageProgress;
}

// Linux XP2 RVA 0x2850fc0
void BuildQueue::ClearOverflow() {
    m_xProductionOverflow = 0;
}

// Linux XP2 RVA 0x2850fd0
void BuildQueue::FinishProgress() {
    const City::BuildQueueNode * pFront = Front();
    if (pFront) {
        const FixedPoint xCurrentProgress = GetCurrentBuildProgress();
        const FixedPoint xProgressRequired(GetCurrentBuildProgressRequired());
        AddProgress(xProgressRequired - xCurrentProgress);
    }
}

// Linux XP2 RVA 0x284f8c0
void BuildQueue::UpdateUnitProgress(const GameCore::City::BuildQueueNode * pFront,
    GameCore::City::BuildQueue::ProgressUpdateParameters & kParams) {
    if (pFront->eDirective == OrderTypes::ORDER_TRAIN) {
        const UnitTypes eUnitType = pFront->GetUnitType();
        if (eUnitType == UnitTypes::NO_UNIT) {
            PopFront();
        } else {
            auto& kPlayer = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner());

            const bool bHasProgress = m_axUnitProgress[int(eUnitType)] > 0;

            const auto eMilitaryFormation = pFront->GetMilitaryFormationType();
            if (CanTrain(eUnitType, false, nullptr, eMilitaryFormation, false, true)) {
                const FixedPoint xGovernmentBonus = 1 + 0.01f * (
                    Player::Bonuses::Get(kPlayer).GetTotalBonus(GovernmentBonusTypes::GOVERNMENTBONUS_OVERALL_PRODUCTION) +
                    Player::Bonuses::Get(kPlayer).GetTotalBonus(GovernmentBonusTypes::GOVERNMENTBONUS_UNIT_PRODUCTION));
                kParams.xTotalBonuses *= GetUnitProductionMultiplier(eUnitType) * xGovernmentBonus;

                const GameCore::Definition::UnitReference pUnitInfo =
                    Definitions::GetUnitDefinitions().At(uint(eUnitType));

                if (kPlayer.IsMajor()) {
                    if (!bHasProgress && !CanIgnoreStrategicResourceRequirements()) {
                        if (pUnitInfo) {
                            const auto strategicResource = pUnitInfo->GetStrategicResourceReference();
                            if (strategicResource) {
                                auto& kPlayerResources = kPlayer.EditResources();
                                const int iRequiredResourceAmount = GetUnitResourceCost(eUnitType, eMilitaryFormation);
                                kPlayerResources.ChangeReservedResourceAmount(
                                    ResourceTypes(strategicResource->GetCollectionIndex()), -iRequiredResourceAmount);
                                kPlayerResources.ChangeResourceAmount(ResourceTypes(strategicResource->GetCollectionIndex()),
                                    ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -iRequiredResourceAmount);
                                Game::Climate::Manager::Edit().ConsumeResource(kPlayer.GetID(),
                                    ResourceTypes(strategicResource->GetCollectionIndex()), iRequiredResourceAmount,
                                    ResourceUsageType::RESOURCE_USAGE_UNIT);
                            }
                        }
                    }
                }

                kParams.xProgress *= kParams.xTotalBonuses;
                m_axUnitProgress[int(eUnitType)] += kParams.xProgress;

#ifndef _MSC_VER
                if (pUnitInfo)
#endif
                    kParams.itemBeingBuilt = pUnitInfo->GetUnitType();
                kParams.xCurrentProgress = m_axUnitProgress[int(eUnitType)];

                Reporting::Event::Send(Reporting::Event::Type(0x4d2a6519, 0x15d11e18),
                    GetCity().GetComponentID(), int(eUnitType), int(eMilitaryFormation));
            } else {
                FixedPoint xCarryoverProgress = 0;
                UnitTypes eUpgradeUnit = UnitTypes::NO_UNIT;

                const GameCore::Definition::Unit* const kUnitRef =
                    Definitions::GetUnitDefinitions().At(uint(eUnitType));
                eUpgradeUnit = Rules::Units::Get().GetAvailableUpgrade(kUnitRef, &kPlayer);

                if (eUpgradeUnit != UnitTypes::NO_UNIT) {
                    xCarryoverProgress = m_axUnitProgress[int(eUnitType)];

                    const FixedPoint xGovernmentBonus = 1 + 0.01f * (
                        Player::Bonuses::Get(kPlayer).GetTotalBonus(GovernmentBonusTypes::GOVERNMENTBONUS_OVERALL_PRODUCTION) +
                        Player::Bonuses::Get(kPlayer).GetTotalBonus(GovernmentBonusTypes::GOVERNMENTBONUS_UNIT_PRODUCTION));
                    kParams.xTotalBonuses *= GetUnitProductionMultiplier(eUpgradeUnit) * xGovernmentBonus;
                    kParams.xProgress *= kParams.xTotalBonuses;
                    xCarryoverProgress += kParams.xProgress;

                    if (CanTrain(eUpgradeUnit, false, nullptr, MilitaryFormationTypes::STANDARD_MILITARY_FORMATION, false, false)) {
                        PopFront();

                        Operations::Request kRequest;
                        Operations::Build::MakeRequest(eUpgradeUnit, eMilitaryFormation, &kRequest);
                        kRequest.eInsertMode = Operations::Request::PREPEND;
                        Add(kRequest);

                        m_axUnitProgress[int(eUpgradeUnit)] = xCarryoverProgress;
                        m_axUnitProgress[int(eUnitType)] -= xCarryoverProgress;

                        if (kPlayer.IsMajor() && xCarryoverProgress > 0) {
                            if (!CanIgnoreStrategicResourceRequirements()) {
                                const GameCore::Definition::UnitReference pUnitInfo =
                                    Definitions::GetUnitDefinitions().At(uint(eUpgradeUnit));
                                if (pUnitInfo) {
                                    const auto strategicResource = pUnitInfo->GetStrategicResourceReference();
                                    if (strategicResource) {
                                        auto& kPlayerResources = kPlayer.EditResources();
                                        const int iRequiredResourceAmount = GetUnitResourceCost(eUpgradeUnit, eMilitaryFormation);
                                        kPlayerResources.ChangeReservedResourceAmount(
                                            ResourceTypes(strategicResource->GetCollectionIndex()), -iRequiredResourceAmount);
                                        kPlayerResources.ChangeResourceAmount(ResourceTypes(strategicResource->GetCollectionIndex()),
                                            ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -iRequiredResourceAmount);
                                        Game::Climate::Manager::Edit().ConsumeResource(kPlayer.GetID(),
                                            ResourceTypes(strategicResource->GetCollectionIndex()), iRequiredResourceAmount,
                                            ResourceUsageType::RESOURCE_USAGE_UNIT);
                                    }
                                }
                            }
                        }

                        kParams.itemBeingBuilt = Definitions::GetUnitDefinitions().At(uint(eUpgradeUnit))->GetUnitType();
                        kParams.xCurrentProgress = m_axUnitProgress[int(eUpgradeUnit)];

                        Reporting::Event::Send(Reporting::Event::Type(0x4d2a6519, 0x15d11e18),
                            GetCity().GetComponentID(), int(eUpgradeUnit), int(eMilitaryFormation));
                    }
                } else {
                    PopFront();
                }
            }
        }
    }
}

// Linux XP2 RVA 0x284ff30
void BuildQueue::UpdateBuildingProgress(const GameCore::City::BuildQueueNode * pFront,
    GameCore::City::BuildQueue::ProgressUpdateParameters & kParams) {
    if (pFront->eDirective == OrderTypes::ORDER_CONSTRUCT) {
        GameCore::BuildingTypes eBuildingType = pFront->GetBuildingType();
        if (eBuildingType == BuildingTypes::NO_BUILDING) {
            PopFront();
        } else {
            auto& kPlayer = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner());
            bool bHasProgress = m_axBuildingProgress[int(eBuildingType)] > FixedPoint(0);
            const auto* buildingDef = Definitions::GetBuildingDefinitions().At(uint(eBuildingType));
            FixedPoint xGovernmentBonus = 1 + 0.01f *
                Player::Bonuses::Get(kPlayer).GetTotalBonus(GovernmentBonusTypes::GOVERNMENTBONUS_OVERALL_PRODUCTION);

            if (buildingDef->IsIsWonder()) {
                kParams.xTotalBonuses *= m_xWonderProductionMultiplier;
                if (IsConstructionPlotRiver(eBuildingType))
                    kParams.xTotalBonuses *= m_xRiverWonderProductionMultiplier;
                FixedPoint xBonusModifierValue = IsConstructionPlotValidAdjacentNaturalWonder(eBuildingType);
                if (xBonusModifierValue > FixedPoint(1)) kParams.xTotalBonuses *= xBonusModifierValue;
                xGovernmentBonus += 0.01f *
                    Player::Bonuses::Get(kPlayer).GetTotalBonus(GovernmentBonusTypes::GOVERNMENTBONUS_WONDER_CONSTRUCTION);
            } else {
                FixedPoint xBonusModifierValue =
                    GetAdjacentCityRiverBuildingProductionMultiplierCalclulated(eBuildingType);
                if (xBonusModifierValue > FixedPoint(1)) kParams.xTotalBonuses *= xBonusModifierValue;
                kParams.xTotalBonuses *= GetBuildingNonWonderProductionModifier();
            }

            kParams.xTotalBonuses *= xGovernmentBonus * GetBuildingProductionMultiplier(eBuildingType);
            if (buildingDef->GetPrereqDistrict()) {
                GameCore::DistrictTypes eBuildingPrereqDistrict =
                    DistrictTypes(buildingDef->GetPrereqDistrictReference()->GetCollectionIndex());
                FixedPoint xDistrictBuildingMod = GetTotalDistrictBuildingModifier(eBuildingPrereqDistrict);
                kParams.xTotalBonuses *= xDistrictBuildingMod;
            }

            if (!bHasProgress && !CanIgnoreStrategicResourceRequirements()) {
                const auto& kResourceCosts = Definitions::GetBuilding_ResourceCostDefinitions();
                for (auto* const pResourceCostInfo : kResourceCosts) {
                    if (pResourceCostInfo != nullptr && pResourceCostInfo->GetBuildingReference() != nullptr &&
                        pResourceCostInfo->GetResourceReference() != nullptr) {
                        if (int(eBuildingType) == pResourceCostInfo->GetBuildingReference()->GetCollectionIndex()) {
                            ResourceTypes eResource =
                                ResourceTypes(pResourceCostInfo->GetResourceReference()->GetCollectionIndex());
                            Player::Resources & kPlayerResources = kPlayer.EditResources();
                            int iRequiredResourceAmount = pResourceCostInfo->GetStartProductionCost();
                            kPlayerResources.ChangeReservedResourceAmount(eResource, -iRequiredResourceAmount);
                            kPlayerResources.ChangeResourceAmount(eResource,
                                ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -iRequiredResourceAmount);
                            Game::Climate::Manager::Edit().ConsumeResource(kPlayer.GetID(), eResource,
                                iRequiredResourceAmount, ResourceUsageType::RESOURCE_USAGE_BUILDING);
                        }
                    }
                }
            }

            kParams.xProgress *= kParams.xTotalBonuses;
            m_axBuildingProgress[int(eBuildingType)] += kParams.xProgress;
            if (m_aiConstructionPlot[int(eBuildingType)] < 0) {
                GameCore::PlotCoord invalidPlot;
                PreCreateBuilding(*buildingDef, invalidPlot);
            }

            int iProgressPercentage = GetPercentComplete(eBuildingType);
            Reporting::Event::Send(Reporting::Event::Type(0x4d2a6519, 0xd8a30267),
                GetCity().GetComponentID(), int(eBuildingType));
            if (iProgressPercentage < 100) {
                int iBuildingPlotIndex = m_aiConstructionPlot[int(eBuildingType)];
                if (iBuildingPlotIndex >= 0) {
                    GameCore::PlotCoord kBuildingLocation = Map::GetInstance().GetPlotXY(iBuildingPlotIndex);
                    Rules::Cities::Get().OnConstructionChanged(eBuildingType, kBuildingLocation,
                        m_pCity.edit(), iProgressPercentage, false);
                    Reporting::Event::Send(Reporting::Event::Type(0xe66012a7, 0xccb6d5be),
                        GetCity().GetComponentID(), kBuildingLocation, int(eBuildingType), iProgressPercentage);
                }
            }

            kParams.itemBeingBuilt = buildingDef->GetBuildingType();
            kParams.xCurrentProgress = m_axBuildingProgress[int(eBuildingType)];
        }
    }
}

// Linux XP2 RVA 0x28504d0
void BuildQueue::UpdateDistrictProgress(const GameCore::City::BuildQueueNode * pFront,
    GameCore::City::BuildQueue::ProgressUpdateParameters & kParams) {
    if (pFront->eDirective != OrderTypes::ORDER_ZONE) return;

    const auto eDistrictType = pFront->GetDistrictType();
    if (eDistrictType == DistrictTypes::NO_DISTRICT) {
        PopFront();
        return;
    }

    auto& kPlayer = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner());
    const auto& kLocation = pFront->GetLocation();
    const auto* pkMap = Context::Globals::GetMap();
    const int plotID = pkMap->GetPlotIndex(kLocation);
    if (Rules::Movement::Get().IsOccupiedByEnemy(kPlayer.GetID(), plotID, true)) PopFront();

    kParams.xTotalBonuses *= GetDistrictProductionMultiplier(eDistrictType);
    const FixedPoint xGovernmentBonus(1.0f + float(
        Player::Bonuses::Get(kPlayer).GetTotalBonus(GovernmentBonusTypes::GOVERNMENTBONUS_OVERALL_PRODUCTION) +
        Player::Bonuses::Get(kPlayer).GetTotalBonus(GovernmentBonusTypes::GOVERNMENTBONUS_DISTRICT_PRODUCTION)) * 0.01f);
    kParams.xTotalBonuses *= xGovernmentBonus;

    if (IsZoningPlotRiver(eDistrictType)) kParams.xTotalBonuses *= m_xRiverDistrictProductionMultiplier;
    FixedPoint xBonusModifierValue = IsZoningPlotValidAdjacentNaturalWonder(eDistrictType);
    if (xBonusModifierValue > FixedPoint(1)) kParams.xTotalBonuses *= xBonusModifierValue;
    xBonusModifierValue = GetAdjacentCityRiverDistrictProductionMultiplierCalculated(eDistrictType, nullptr);
    if (xBonusModifierValue > FixedPoint(1)) kParams.xTotalBonuses *= xBonusModifierValue;

    kParams.xProgress *= kParams.xTotalBonuses;
    m_axDistrictProgress[int(eDistrictType)] += kParams.xProgress;
    Reporting::Event::Send(Reporting::Event::Type(0x4d2a6519, 0x080d3734),
        GetCity().GetComponentID(), int(eDistrictType));

    const int iPercentComplete = GetPercentComplete(eDistrictType);
    if (iPercentComplete < 100) {
        const auto* pkDistrict = CManager::GetDistrictAt(kLocation);
        if (pkDistrict) {
            Reporting::Event::Send(Reporting::Event::Type(0x6d7163b0, 0xccb6d5be),
                pkDistrict->GetComponentID(), kLocation, int(eDistrictType), iPercentComplete);
        }
    }

    const auto* pkDistrictInfo = Definitions::GetDistrictDefinitions().At(uint(eDistrictType));
    kParams.itemBeingBuilt = pkDistrictInfo->GetDistrictType();
    kParams.xCurrentProgress = m_axDistrictProgress[int(eDistrictType)];
}

// Linux XP2 RVA 0x28507e0
void BuildQueue::UpdateProjectProgress(const GameCore::City::BuildQueueNode * pFront,
    GameCore::City::BuildQueue::ProgressUpdateParameters & kParams) {
    if (pFront->eDirective == OrderTypes::ORDER_ADVANCE) {
        const auto eProjectType = pFront->GetProjectType();
        if (eProjectType == ProjectTypes::NO_PROJECT ||
            !CanAdvance(eProjectType, false, nullptr, true)) {
            PopFront();
        } else {
            auto& kPlayer = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner());
            const bool bHasProgress = m_axProjectProgress[int(eProjectType)] > FixedPoint(0);
            FixedPoint xGovernmentBonus = 1 + 0.01f *
                Player::Bonuses::Get(kPlayer).GetTotalBonus(GovernmentBonusTypes::GOVERNMENTBONUS_OVERALL_PRODUCTION);
            kParams.xTotalBonuses *= xGovernmentBonus * GetProjectProductionMultiplier(eProjectType);

            if (!bHasProgress && !CanIgnoreStrategicResourceRequirements()) {
                for (auto * const pResourceCostInfo : Definitions::GetProject_ResourceCostDefinitions()) {
                    if (!pResourceCostInfo || !pResourceCostInfo->GetProjectReference() ||
                        !pResourceCostInfo->GetResourceReference()) continue;
                    if (uint(eProjectType) == pResourceCostInfo->GetProjectReference()->GetCollectionIndex()) {
                        const auto eResource = ResourceTypes(pResourceCostInfo->GetResourceReference()->GetCollectionIndex());
                        auto& kPlayerResources = kPlayer.EditResources();
                        const int iStartProductionCost = pResourceCostInfo->GetStartProductionCost();
                        const int iRequiredResourceAmount = Rules::Economic::Get().AdjustForGameSpeed(iStartProductionCost);
                        kPlayerResources.ChangeReservedResourceAmount(eResource, -iRequiredResourceAmount);
                        kPlayerResources.ChangeResourceAmount(eResource,
                            ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -iRequiredResourceAmount);
                        Game::Climate::Manager::Edit().ConsumeResource(kPlayer.GetID(), eResource,
                            iRequiredResourceAmount, ResourceUsageType::RESOURCE_USAGE_PROJECT);
                    }
                }
            }

            const FixedPoint xUsableProgress = std::min(kParams.xProgress, FixedPoint(GetCurrentBuildProgressRequired()));
            if (m_axProjectProgress[int(eProjectType)] <= FixedPoint(0)) {
                Context::Globals::GetGame()->GetSignals().OnProjectStartedInCity.Dispatch(&GetCity(), eProjectType);
            }

            kParams.xProgress *= kParams.xTotalBonuses;
            m_axProjectProgress[int(eProjectType)] += kParams.xProgress;
            const auto* pkProjectInfo = Definitions::GetProjectDefinitions().Find(uint(eProjectType));
            auto eVisualBuilding = BuildingTypes::NO_BUILDING;
            if (pkProjectInfo) {
                bool bHasYields = false;
                for (const auto * const pkYieldConversionInfo : pkProjectInfo->GetYieldConversionsCollectionReference()) {
                    if (!pkYieldConversionInfo) continue;
                    const auto* pkYieldInfo = pkYieldConversionInfo->GetYieldReference();
                    if (!pkYieldInfo) continue;

                    const auto eYield = YieldTypes(pkYieldInfo->GetCollectionIndex());
                    if (eYield != m_eYield) {
                        FixedPoint xAmount = xUsableProgress *
                            (FixedPoint(pkYieldConversionInfo->GetPercentOfProductionRate()) / FixedPoint(100));
                        xAmount += xAmount * (FixedPoint(Player::Bonuses::Get(kPlayer).GetTotalBonus(
                            GovernmentBonusTypes::GOVERNMENTBONUS_DISTRICT_PROJECTS)) / FixedPoint(100));
                        if (!(xAmount >= FixedPoint(0))) xAmount = 0;
                        EditCity().m_aProjectYield.edit()[int(eYield)] += xAmount;
                        bHasYields = true;
                    }
                }
                if (bHasYields) EditCity().m_uiProjectYieldProjectHash.edit() = pkProjectInfo->GetTypeHash();

                const auto* pVisualBuildingInfo = pkProjectInfo->GetVisualBuildingReference();
                if (pVisualBuildingInfo) eVisualBuilding = BuildingTypes(pVisualBuildingInfo->GetCollectionIndex());
            }

            Reporting::Event::Send(Reporting::Event::Type(0x4d2a6519, 0xef09d10b),
                GetCity().GetComponentID(), int(eProjectType));

            if (eVisualBuilding != BuildingTypes::NO_BUILDING) {
                const int iProgressPercentage = GetPercentComplete(eProjectType);
                if (iProgressPercentage < 100) {
                    const int iBuildingPlotIndex = m_aiConstructionPlot[int(eVisualBuilding)];
                    if (iBuildingPlotIndex >= 0) {
                        const auto kBuildingLocation = Map::GetInstance().GetPlotXY(iBuildingPlotIndex);
                        Rules::Cities::Get().OnConstructionChanged(eVisualBuilding, kBuildingLocation,
                            m_pCity.edit(), iProgressPercentage, false);
                        Reporting::Event::Send(Reporting::Event::Type(0xe66012a7, 0xccb6d5be),
                            GetCity().GetComponentID(), kBuildingLocation, int(eVisualBuilding), iProgressPercentage);
                    }
                }
            }

#ifndef _MSC_VER
            if (pkProjectInfo)
#endif
                kParams.itemBeingBuilt = pkProjectInfo->GetProjectType();
            kParams.xCurrentProgress = m_axProjectProgress[int(eProjectType)];
        }
    }
}

// Linux XP2 RVA 0x2854780
GameCore::FixedPoint BuildQueue::GetProductionYield() const {
    return GetCity().GetYield(m_eYield);
}

// Linux XP2 RVA 0x28547f0
void BuildQueue::SetBuildingPercentComplete(GameCore::BuildingTypes eBuilding, int iPercent) {
    if (!Definitions::GetBuildingDefinitions().At(uint(eBuilding))) return;
    const unsigned cost = GetBuildingProductionCost(eBuilding, FeatureTypes(-1), ResourceTypes(-1));
    m_axBuildingProgress[int(eBuilding)] = static_cast<int>(cost * iPercent) / 100;
}

// Linux XP2 RVA 0x2854a60
void BuildQueue::SetDistrictPercentComplete(GameCore::DistrictTypes eDistrict, int iPercent) {
    if (!Definitions::GetDistrictDefinitions().At(uint(eDistrict))) return;
    const auto* district = GetCity().GetDistricts().GetDistrict(eDistrict, false);
    const unsigned cost = district ? district->GetCost() :
        Context::Globals::GetPlayer(GetCity().GetOwner()).GetDistricts().GetCost(eDistrict);
    m_axDistrictProgress[int(eDistrict)] = static_cast<int>(cost * iPercent) / 100;
}

// Linux XP2 RVA 0x2854b20
uint BuildQueue::GetPreviousProductionTypeHash() const {
    return m_uiPreviousProductionTypeHash;
}

// Linux XP2 RVA 0x2854b30
uint BuildQueue::GetCurrentProductionTypeHash() const {
    const auto * pFront = Front();
    if (pFront) {
        if (pFront->eDirective == OrderTypes::ORDER_TRAIN) {
            if (Definitions::GetUnitDefinitions().At(uint(pFront->GetUnitType()))) {
                return Definitions::GetUnitDefinitions().At(uint(pFront->GetUnitType()))->GetTypeHash();
            }
        } else if (pFront->eDirective == OrderTypes::ORDER_CONSTRUCT) {
            if (Definitions::GetBuildingDefinitions().At(uint(pFront->GetBuildingType()))) {
                return Definitions::GetBuildingDefinitions().At(uint(pFront->GetBuildingType()))->GetTypeHash();
            }
        } else if (pFront->eDirective == OrderTypes::ORDER_ZONE) {
            if (Definitions::GetDistrictDefinitions().At(uint(pFront->GetDistrictType()))) {
                return Definitions::GetDistrictDefinitions().At(uint(pFront->GetDistrictType()))->GetTypeHash();
            }
        } else if (pFront->eDirective == OrderTypes::ORDER_ADVANCE) {
            if (Definitions::GetProjectDefinitions().At(uint(pFront->GetProjectType()))) {
                return Definitions::GetProjectDefinitions().At(uint(pFront->GetProjectType()))->GetTypeHash();
            }
        }
    }
    return 0;
}

// Linux XP2 RVA 0x284e3e0
GameCore::BuildingTypes BuildQueue::GetCurrentProductionBuilding() const {
    const auto* node = Front();
    if (node) {
        if (node->eDirective == OrderTypes::ORDER_CONSTRUCT) {
            return node->GetBuildingType();
        }
    }
    return BuildingTypes::NO_BUILDING;
}

// Linux XP2 RVA 0x2854ca0
GameCore::DistrictTypes BuildQueue::GetCurrentProductionDistrict() const {
    const auto* node = Front();
    if (node) {
        if (node->eDirective == OrderTypes::ORDER_ZONE) {
            return node->GetDistrictType();
        }
    }
    return DistrictTypes::NO_DISTRICT;
}

// Linux XP2 RVA 0x2854cd0
GameCore::UnitTypes BuildQueue::GetCurrentProductionUnit() const {
    const auto* node = Front();
    if (node) {
        if (node->eDirective == OrderTypes::ORDER_TRAIN) {
            return node->GetUnitType();
        }
    }
    return UnitTypes::NO_UNIT;
}

// Linux XP2 RVA 0x2854d00
GameCore::ProjectTypes BuildQueue::GetCurrentProductionProject() const {
    const auto* node = Front();
    if (node) {
        if (node->eDirective == OrderTypes::ORDER_ADVANCE) {
            return node->GetProjectType();
        }
    }
    return ProjectTypes::NO_PROJECT;
}

// Linux XP2 RVA 0x2854d30
uint BuildQueue::GetCurrentProductionTypeModifier() const {
    const auto* node = Front();
    return node && node->eDirective == OrderTypes::ORDER_TRAIN
        ? static_cast<uint>(node->GetMilitaryFormationType()) : static_cast<uint>(-1);
}

// Linux XP2 RVA 0x2854d60
int BuildQueue::GetTurnsLeft() const {
#ifndef _MSC_VER
    Context::Globals::GetPlayer(GetCity().GetOwner());
#endif
    const auto* node = Front();
    if (!node) return -1;
    if (node->eDirective == OrderTypes::ORDER_TRAIN) {
        return GetTurnsLeft(node->GetUnitType(), MilitaryFormationTypes::STANDARD_MILITARY_FORMATION, FixedPoint(0));
    } else if (node->eDirective == OrderTypes::ORDER_CONSTRUCT) {
        return GetTurnsLeft(node->GetBuildingType(), FixedPoint(0), FeatureTypes(-1), ResourceTypes(-1));
    } else if (node->eDirective == OrderTypes::ORDER_ZONE) {
        return GetTurnsLeft(node->GetDistrictType(), FeatureTypes(-1), ResourceTypes(-1), FixedPoint(0), nullptr);
    } else if (node->eDirective == OrderTypes::ORDER_ADVANCE) {
        return GetTurnsLeft(node->GetProjectType(), FixedPoint(0));
    }
    return -1;
}

// Linux XP2 RVA 0x2854e80
int BuildQueue::GetTurnsLeft(GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation, GameCore::FixedPoint extraProductionModifier) const {
    if (eUnit <= UnitTypes::NO_UNIT) return 0;
    auto rate = GetProductionYield(ProductionKind::UNIT);
    rate *= GetUnitProductionMultiplier(eUnit) + extraProductionModifier;
    const int cost = GetUnitProductionCost(eUnit, eMilitaryFormation);
    return Utilities::ComputeTurnsLeft(cost, m_axUnitProgress[int(eUnit)] + m_xProductionOverflow, rate);
}

// Linux XP2 RVA 0x2854f50
int BuildQueue::GetTurnsLeft(GameCore::BuildingTypes eBuilding, GameCore::FixedPoint extraProductionModifier,
    GameCore::FeatureTypes eFeature, GameCore::ResourceTypes eResource) const {
    if (eBuilding <= BuildingTypes::NO_BUILDING) return 0;
    const auto* building = Definitions::GetBuildingDefinitions().At(uint(eBuilding));
    auto rate = GetProductionYield(ProductionKind::BUILDING);
    rate *= GetBuildingProductionMultiplier(eBuilding) + extraProductionModifier;
    if (building->GetPrereqDistrict()) {
        const auto district = DistrictTypes(building->GetPrereqDistrictReference()->GetCollectionIndex());
        const auto modifier = GetTotalDistrictBuildingModifier(district);
        rate *= modifier;
    }
    if (building->IsIsWonder()) {
        rate *= m_xWonderProductionMultiplier;
        if (IsConstructionPlotRiver(eBuilding)) rate *= m_xRiverWonderProductionMultiplier;
        const auto adjacent = IsConstructionPlotValidAdjacentNaturalWonder(eBuilding);
        if (adjacent > FixedPoint(1)) rate *= adjacent;
    } else {
        const auto adjacent = GetAdjacentCityRiverBuildingProductionMultiplierCalclulated(eBuilding);
        if (adjacent > FixedPoint(1)) rate *= adjacent;
        rate *= GetBuildingNonWonderProductionModifier();
    }
    const int cost = GetBuildingProductionCost(eBuilding, eFeature, eResource);
    return Utilities::ComputeTurnsLeft(cost,
        m_axBuildingProgress[int(eBuilding)] + m_xProductionOverflow, rate);
}

// Linux XP2 RVA 0x2855160
int BuildQueue::GetTurnsLeft(GameCore::DistrictTypes eDistrict, GameCore::FeatureTypes eFeature,
    GameCore::ResourceTypes eResource, GameCore::FixedPoint extraProductionModifier,
    const GameCore::Map::Plot::Instance * forcePlot) const {
    if (eDistrict <= DistrictTypes::NO_DISTRICT) return 0;
    auto rate = GetProductionYield(ProductionKind::DISTRICT);
    if (IsZoningPlotRiver(eDistrict)) rate *= m_xRiverDistrictProductionMultiplier;
    FixedPoint adjacent = IsZoningPlotValidAdjacentNaturalWonder(eDistrict);
    if (adjacent > FixedPoint(1)) rate *= adjacent;
    adjacent = GetAdjacentCityRiverDistrictProductionMultiplierCalculated(eDistrict, forcePlot);
    if (adjacent > FixedPoint(1)) rate *= adjacent;
    rate *= GetDistrictProductionMultiplier(eDistrict);
    if (!extraProductionModifier.IsZero()) rate *= extraProductionModifier;
    const int cost = GetDistrictProductionCost(eDistrict, eFeature, eResource);
    return Utilities::ComputeTurnsLeft(cost,
        m_axDistrictProgress[int(eDistrict)] + m_xProductionOverflow, rate);
}

// Linux XP2 RVA 0x28552f0
int BuildQueue::GetTurnsLeft(GameCore::ProjectTypes eProject, GameCore::FixedPoint extraProductionModifier) const {
    if (eProject <= ProjectTypes::NO_PROJECT) return 0;
    auto rate = GetProductionYield();
    rate *= GetProjectProductionMultiplier(eProject);
    const int cost = GetProjectProductionCost(eProject);
    return Utilities::ComputeTurnsLeft(cost,
        m_axProjectProgress[int(eProject)] + m_xProductionOverflow,
        rate * (extraProductionModifier + FixedPoint(1)));
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28553d0
int GameCore::City::BuildQueue::GetUnitProductionCost(
    GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    int cost = 0;
    const auto& playerUnits = GameCore::Context::Globals::GetPlayer(GetCity().GetOwner()).GetUnits();
    const auto* unit = GameCore::Definitions::GetUnitDefinitions().At(uint(eUnit));
    if (unit) {
        switch (eMilitaryFormation) {
        case GameCore::MilitaryFormationTypes::NO_MILITARY_FORMATION:
        case GameCore::MilitaryFormationTypes::STANDARD_MILITARY_FORMATION:
            cost = playerUnits.GetCost(eUnit);
            break;
        case GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION:
            cost = GetUnitCorpsProductionCost(eUnit);
            break;
        case GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION:
            cost = GetUnitArmyProductionCost(eUnit);
            break;
        default:
            break;
        }
        if (cost > 0 && GameCore::Definition::Utility::NameToFormationClassType(
                unit->GetFormationClassHash()) != GameCore::FormationClassTypes::FORMATION_CLASS_CIVILIAN &&
            playerUnits.GetFavoredProductionYield() == GameCore::YIELD_PRODUCTION &&
            playerUnits.GetFavoredProductionYieldModifier() != GameCore::FixedPoint(0)) {
            cost -= (playerUnits.GetFavoredProductionYieldModifier() * GameCore::FixedPoint(cost)).AsInt();
        }
    }
    return cost;
}

namespace GameCore::City {

// Linux XP2 RVA 0x28557c0
int BuildQueue::GetUnitCorpsProductionCost(GameCore::UnitTypes eUnit) const {
    const auto index = Types::GetIndex(eUnit);
    if (index != UnitTypes::NO_UNIT) {
        const unsigned cost = Context::Globals::GetPlayer(GetCity().GetOwner()).GetUnits().GetCost(index) * 2u;
        const auto discount = m_axCorpsArmyDiscount[int(index)] * FixedPoint(int(cost));
        return static_cast<int>(cost - discount.AsInt());
    }
    return -1;
}

// Linux XP2 RVA 0x2855860
int BuildQueue::GetUnitArmyProductionCost(GameCore::UnitTypes eUnit) const {
    const auto index = Types::GetIndex(eUnit);
    if (index != UnitTypes::NO_UNIT) {
        const unsigned cost = Context::Globals::GetPlayer(GetCity().GetOwner()).GetUnits().GetCost(index) * 3u;
        const auto discount = m_axCorpsArmyDiscount[int(index)] * FixedPoint(int(cost));
        return static_cast<int>(cost - discount.AsInt());
    }
    return -1;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28524c0
int GameCore::City::BuildQueue::GetUnitResourceCost(
    GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    const auto* unit = GameCore::Definitions::GetUnitDefinitions().At(uint(eUnit));
    int result = 0;
    if (unit && unit->GetStrategicResource()) {
        const auto& units = GameCore::Context::Globals::GetPlayer(GetCity().GetOwner()).GetUnits();
        int cost = units.GetResourceCost(eUnit, eMilitaryFormation);
        GameCore::FixedPoint discount(0);
        if (eMilitaryFormation == GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION ||
            eMilitaryFormation == GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION) {
            discount = m_axCorpsArmyDiscount[int(eUnit)] * GameCore::FixedPoint(cost);
        }
        cost -= discount.AsInt();
        cost -= (m_xStrategicResourceRequirementModifier * GameCore::FixedPoint(cost)).Round();
        if (cost < 1)
            result = 1;
        else
            result = cost;
    }
    return result;
}

// Linux XP2 RVA 0x2854870
int GameCore::City::BuildQueue::GetBuildingProductionCost(GameCore::BuildingTypes eBuilding,
    GameCore::FeatureTypes eFeatureToRemove, GameCore::ResourceTypes eResourceToHarvest) const {
    const Definition::BuildingReference pBuildingInfo = Definitions::GetBuildingDefinitions().At(uint(eBuilding));
    if (pBuildingInfo) {
        const Configuration::Game::Instance* const pconfig = Context::Globals::GetConfiguration();

        FixedPoint xProductionRate = FixedPoint(Player::Initializer::GetProductionRate(*pconfig));
        FixedPoint xProductionEraMultiplier = (FixedPoint(100) - xProductionRate) / FixedPoint(100);

        int iBaseCost = pBuildingInfo->GetCost();
        const Definition::Building_XP2* const buildingDefXp2 =
            Definitions::GetBuilding_XP2Definitions().Find(pBuildingInfo->GetBuildingTypeHash());
        if (buildingDefXp2 && buildingDefXp2->GetCostMultiplierPerTile() > 0 &&
            buildingDefXp2->GetCostMultiplierPerSeaLevel() > 0) {
            iBaseCost *= Game::Climate::Manager::Get().GetFloodBarrierCostMultiplier(
                &GetCity(), buildingDefXp2->GetCostMultiplierPerTile(), buildingDefXp2->GetCostMultiplierPerSeaLevel());
        }

        int iCost = (FixedPoint(Rules::Economic::Get().AdjustForGameSpeed(iBaseCost)) * xProductionEraMultiplier).AsInt();
        if (eFeatureToRemove != FeatureTypes::NO_FEATURE) {
            const Definition::Feature* const pFeatureInfo =
                Definitions::GetFeatureDefinitions().At(uint(eFeatureToRemove));
            bool bFeatureRemoval = false;
            const auto& kFeatureRemoveCollection = pFeatureInfo->GetFeatureRemoveCollection();
            if (kFeatureRemoveCollection.GetCount() > 0) bFeatureRemoval = true;

            if (pFeatureInfo && !bFeatureRemoval) {
                const uint builderHash = Utilities::MakeHash("UNIT_BUILDER");
                const Definition::Unit* const pBuilderInfo = Definitions::GetUnitDefinitions().Find(builderHash);
                if (pBuilderInfo) {
                    const int iBuilderCost = GetUnitProductionCost(UnitTypes(pBuilderInfo->GetCollectionIndex()),
                        MilitaryFormationTypes::STANDARD_MILITARY_FORMATION);
                    iCost += iBuilderCost / 2;
                }
            }
        }
        return iCost;
    }
    return -1;
}

// Linux XP2 RVA 0x2855510
int GameCore::City::BuildQueue::GetDistrictProductionCost(
    GameCore::DistrictTypes eDistrict, GameCore::FeatureTypes eFeature, GameCore::ResourceTypes) const {
    const auto* district = GetCity().GetDistricts().GetDistrict(eDistrict, false);
    if (district) {
        const int districtCost = district->GetCost();
        if (districtCost > 0) return districtCost;
    }

    const auto& player = GameCore::Context::Globals::GetPlayer(GetCity().GetOwner());
    if (!GameCore::Definitions::GetDistrictDefinitions().At(uint(eDistrict))) return -1;
    int result = player.GetDistricts().GetCost(eDistrict);

    if (eFeature != GameCore::FeatureTypes(-1)) {
        const auto* feature = GameCore::Definitions::GetFeatureDefinitions().At(uint(eFeature));
        const auto & removedFeatureCount = feature->GetFeatureRemoveCollection().GetCount();
        if (feature && !removedFeatureCount) {
            const auto builderHash = GameCore::Utilities::MakeHash("UNIT_BUILDER");
            const auto* builder = GameCore::Definitions::GetUnitDefinitions().Find(builderHash);
            if (builder) {
                const auto builderType = GameCore::UnitTypes(builder->GetCollectionIndex());
                result += GetUnitProductionCost(
                    builderType, GameCore::MilitaryFormationTypes::STANDARD_MILITARY_FORMATION) / 2;
            }
        }
    }
    return result;
}

// Linux XP2 RVA 0x2855620
int GameCore::City::BuildQueue::GetProjectProductionCost(GameCore::ProjectTypes eProject) const {
    const auto& player = GameCore::Context::Globals::GetPlayer(GetCity().GetOwner());
    const auto* project = GameCore::Definitions::GetProjectDefinitions().At(uint(eProject));
    if (!project) {
        return -1;
    }

    if (project->IsOuterDefenseRepair()) {
        const int healPerTurn = GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_CITY_OUTER_DEFENSES();
        int cost = GetCity().GetCombat().GetHighestOuterDefenseDamage();
        if (healPerTurn > 0) cost /= healPerTurn;
        return GameCore::Rules::Economic::Get().AdjustForGameSpeed(cost);
    }

    using Model = GameCore::CostProgressionModels;
    int cost = project->GetCost();
    const auto model = GameCore::Definition::Utility::NameToCostProgressionModel(
        project->GetCostProgressionModelHash());
    if (model != Model::NO_COST_PROGRESSION) {
        switch (model) {
        case Model::COST_PROGRESSION_GAME_PROGRESS: {
            const int parameter = project->GetCostProgressionParam1();
            const int progress = player.GetTechs().GetPercentCompleteAllTechs() >
                player.GetCulture().GetPercentCompleteAllCivics()
                ? player.GetTechs().GetPercentCompleteAllTechs()
                : player.GetCulture().GetPercentCompleteAllCivics();
            cost = GameCore::Rules::Economic::Get().ComputeCostEscalation(
                model, cost, parameter, progress, &player);
            break;
        }
        default:
            if (model == Model::COST_PROGRESSION_PREVIOUS_GROUP_COPIES) {
                const int parameter = project->GetCostProgressionParam1();
                const uint group = GameCore::Rules::Economic::Shared::Instance::GetProjectCostGroup(eProject);
                if (group) {
                    const int completed = player.GetDynamicProperties().GetVariant(group);
                    if (completed > 0) {
                        cost = GameCore::Rules::Economic::Get().ComputeCostEscalation(
                            model, cost, parameter, completed, &player);
                    }
                }
            }
            break;
        }
    }
    return GameCore::Rules::Economic::Get().AdjustForGameSpeed(cost);
}

namespace GameCore::City {

// Linux XP2 RVA 0x2852450
GameCore::FixedPoint BuildQueue::GetUnitProductionMultiplier(GameCore::UnitTypes eUnit) const {
    const Player::Instance& player = Context::Globals::GetPlayer(GetCity().GetOwner());
    return player.GetUnits().GetUnitProductionMultiplier(eUnit) + m_axUnitProductionMultiplier[int(eUnit)];
}

// Linux XP2 RVA 0x2854680
GameCore::FixedPoint BuildQueue::GetProjectProductionMultiplier(GameCore::ProjectTypes eProject) const {
    FixedPoint xMultiplier = m_axProjectProductionMultiplier[int(eProject)];

    // Projects that create a building also get that building's production bonuses.
    const Definition::Project* const pkProjectInfo = Definitions::GetProjectDefinitions().Find(uint(eProject));
    if (pkProjectInfo) {
        const Definition::Project_XP2* const pkProjectXP2Info =
            Definitions::GetProject_XP2Definitions().Find(pkProjectInfo->GetProjectTypeHash());
        if (pkProjectXP2Info && pkProjectXP2Info->GetCreateBuildingReference()) {
            const BuildingTypes eBuildingCreated = BuildingTypes(pkProjectXP2Info->GetCreateBuildingReference()->GetCollectionIndex());
            if (eBuildingCreated != BuildingTypes::NO_BUILDING) {
                xMultiplier *= GetBuildingProductionMultiplier(eBuildingCreated);
            }
        }
    }

    return xMultiplier;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28527b0
GameCore::FixedPoint GameCore::City::BuildQueue::GetAdjacentCityRiverBuildingProductionMultiplierCalclulated(
    GameCore::BuildingTypes eBuilding) const {
    const GameCore::FixedPoint multiplier = GetAdjacentCityRiverBuildingProductionMultiplier();
    if (multiplier <= GameCore::FixedPoint(1)) return GameCore::FixedPoint(1);

    const auto* constructionPlot = GameCore::Context::Globals::GetMap()->GetPlot(
        GetConstructionPlot(eBuilding));
    const auto* cityPlot = GetCity().GetPlot();
    if (constructionPlot && cityPlot) {
        if (constructionPlot->IsAdjacent(cityPlot) == true) {
            const auto* map = GameCore::Context::Globals::GetMap();
            if (cityPlot->IsRiverCrossing(map->GetDirectionToPlot(cityPlot->GetLocation(), constructionPlot->GetLocation()))) return multiplier;
        }
    }
    return GameCore::FixedPoint(1);
}

// Linux XP2 RVA 0x2853480
GameCore::FixedPoint GameCore::City::BuildQueue::GetAdjacentCityRiverDistrictProductionMultiplierCalculated(
    GameCore::DistrictTypes eDistrict, const GameCore::Map::Plot::Instance * forcePlot) const {
    const GameCore::FixedPoint multiplier = GetAdjacentCityRiverDistrictProductionMultiplier();
    if (multiplier <= GameCore::FixedPoint(1)) return GameCore::FixedPoint(1);

    const auto* mapPlot = GameCore::Context::Globals::GetMap()->GetPlot(GetZoningPlot(eDistrict));
    const auto* zoningPlot = mapPlot;
    if (!zoningPlot && forcePlot) zoningPlot = forcePlot;
    const auto* cityPlot = GetCity().GetPlot();
    if (!zoningPlot || !cityPlot) return GameCore::FixedPoint(1);
    if (zoningPlot->IsAdjacent(cityPlot) == true) {
        const auto* map = GameCore::Context::Globals::GetMap();
        const auto direction = map->GetDirectionToPlot(cityPlot->GetLocation(), zoningPlot->GetLocation());
        if (cityPlot->IsRiverCrossing(direction)) return multiplier;
    }
    return GameCore::FixedPoint(1);
}

namespace GameCore::City {

// Linux XP2 RVA 0x28528c0
GameCore::FixedPoint BuildQueue::GetTotalDistrictBuildingModifier(GameCore::DistrictTypes eDistrictType) const {
    FixedPoint amount(0.0f);
    for (const auto& row : m_aDistrictBuildingProductionModifiers)
        if (row.m_eDistrict == eDistrictType) amount += FixedPoint(row.m_iModifier * 0.01f);
    return FixedPoint(1.0f) + amount;
}

// Linux XP2 RVA 0x2855980
void BuildQueue::AddDistrictBuildingModifier(GameCore::DistrictTypes eDistrictType, int iModifier) {
    const DistrictBuildingProductionModifier modifier{eDistrictType, iModifier};
    m_aDistrictBuildingProductionModifiers.push_back(modifier);
}

// Linux XP2 RVA 0x28559a0
void BuildQueue::RemoveDistrictBuildingModifier(GameCore::DistrictTypes eDistrictType, int iModifier) {
    for (auto it = m_aDistrictBuildingProductionModifiers.begin(); it != m_aDistrictBuildingProductionModifiers.end(); ++it) {
        if (it->m_eDistrict == eDistrictType && it->m_iModifier == iModifier) {
            m_aDistrictBuildingProductionModifiers.erase(it);
            break;
        }
    }
}

// Linux XP2 RVA 0x2855a10
int BuildQueue::GetPercentComplete(GameCore::HashID eProductionHash) const {
    if (!eProductionHash.IsHash()) return 0;
    const auto& kBuildingDefinitions = Definitions::GetBuildingDefinitions();
    const auto* pkBuilding = kBuildingDefinitions.Find(eProductionHash);
    if (pkBuilding) return GetPercentComplete(BuildingTypes(pkBuilding->GetCollectionIndex()));
    const auto& kUnitDefinitions = Definitions::GetUnitDefinitions();
    const auto* pkUnit = kUnitDefinitions.Find(eProductionHash);
    if (pkUnit) return GetPercentComplete(UnitTypes(pkUnit->GetCollectionIndex()));
    const auto& kDistrictDefinitions = Definitions::GetDistrictDefinitions();
    const auto* pkDistrict = kDistrictDefinitions.Find(eProductionHash);
    if (pkDistrict) return GetPercentComplete(DistrictTypes(pkDistrict->GetCollectionIndex()));
    const auto& kProjectDefinitions = Definitions::GetProjectDefinitions();
    const auto* pkProject = kProjectDefinitions.Find(eProductionHash);
    if (pkProject) return GetPercentComplete(ProjectTypes(pkProject->GetCollectionIndex()));
    return 0;

}

// Linux XP2 RVA 0x2855b20
int BuildQueue::GetPercentComplete(GameCore::UnitTypes eUnit) const {
    const int cost = GetUnitProductionCost(eUnit, MilitaryFormationTypes::STANDARD_MILITARY_FORMATION);
    return Utilities::ComputePercentComplete(cost, m_axUnitProgress[int(eUnit)] + m_xProductionOverflow);
}

// Linux XP2 RVA 0x2853260
int BuildQueue::GetPercentComplete(GameCore::BuildingTypes eBuilding) const {
    const int cost = GetBuildingProductionCost(eBuilding, FeatureTypes(-1), ResourceTypes(-1));
    return Utilities::ComputePercentComplete(cost, m_axBuildingProgress[int(eBuilding)] + m_xProductionOverflow);
}

// Linux XP2 RVA 0x28535a0
int BuildQueue::GetPercentComplete(GameCore::DistrictTypes eDistrict) const {
    const int cost = GetDistrictProductionCost(eDistrict, FeatureTypes(-1), ResourceTypes(-1));
    return Utilities::ComputePercentComplete(cost, m_axDistrictProgress[int(eDistrict)] + m_xProductionOverflow);
}

// Linux XP2 RVA 0x2854730
int BuildQueue::GetPercentComplete(GameCore::ProjectTypes eProject) const {
    const int cost = GetProjectProductionCost(eProject);
    return Utilities::ComputePercentComplete(cost, m_axProjectProgress[int(eProject)] + m_xProductionOverflow);
}

// Linux XP2 RVA 0x2855b80
int BuildQueue::GetProgress(GameCore::HashID eProductionHash) const {
    const auto& buildings = Definitions::GetBuildingDefinitions();
    if (const auto* def = buildings.Find(eProductionHash))
        return GetProgress(BuildingTypes(def->GetCollectionIndex()));
    const auto& units = Definitions::GetUnitDefinitions();
    if (const auto* def = units.Find(eProductionHash))
        return GetProgress(UnitTypes(def->GetCollectionIndex()));
    const auto& districts = Definitions::GetDistrictDefinitions();
    if (const auto* def = districts.Find(eProductionHash))
        return GetProgress(DistrictTypes(def->GetCollectionIndex()));
    const auto& projects = Definitions::GetProjectDefinitions();
    if (const auto* def = projects.Find(eProductionHash))
        return GetProgress(ProjectTypes(def->GetCollectionIndex()));
    return 0;
}

// Linux XP2 RVA 0x2855c90
int BuildQueue::GetProgress(GameCore::UnitTypes eUnit) const {
    return m_axUnitProgress[int(eUnit)].AsInt();
}

// Linux XP2 RVA 0x2855c70
int BuildQueue::GetProgress(GameCore::BuildingTypes eBuilding) const {
    return m_axBuildingProgress[int(eBuilding)].AsInt();
}

// Linux XP2 RVA 0x2855cb0
int BuildQueue::GetProgress(GameCore::DistrictTypes eDistrict) const {
    return m_axDistrictProgress[int(eDistrict)].AsInt();
}

// Linux XP2 RVA 0x2855cd0
int BuildQueue::GetProgress(GameCore::ProjectTypes eProject) const {
    return m_axProjectProgress[int(eProject)].AsInt();
}

// Linux XP2 RVA 0x284f760
GameCore::FixedPoint BuildQueue::GetCurrentBuildProgress() const {
    FixedPoint progress(0);
    const auto* node = Front();
    if (node) {
        if (node->eDirective == OrderTypes::ORDER_TRAIN) {
            progress = m_axUnitProgress[int(node->GetUnitType())];
        } else if (node->eDirective == OrderTypes::ORDER_CONSTRUCT) {
            progress = m_axBuildingProgress[int(node->GetBuildingType())];
        } else if (node->eDirective == OrderTypes::ORDER_ZONE) {
            progress = m_axDistrictProgress[int(node->GetDistrictType())];
        } else if (node->eDirective == OrderTypes::ORDER_ADVANCE) {
            progress = m_axProjectProgress[int(node->GetProjectType())];
        }
    }
    return progress;
}

// Linux XP2 RVA 0x2855cf0
bool BuildQueue::IsValidDomainForUnit(GameCore::UnitTypes eUnit) const {
    const auto* def = Definitions::GetUnitDefinitions().At(uint(eUnit));
    if (!def) return false;
    if (std::strcmp(def->GetDomain(), "DOMAIN_SEA") == 0 &&
        !GetCity().CanBuildUnitsOfDomain(DomainTypes::DOMAIN_SEA)) return false;
    return true;
}

// Linux XP2 RVA 0x2851040
bool BuildQueue::CanTrain(UnitTypes eUnit, bool bIsExclusionTest,
    GameCore::City::Operations::ResultsType * pkResults, MilitaryFormationTypes eMilitaryFormation,
    bool ignorePrereqs, bool ignoreResourceRequirements) const {
    if (GetCity().IsDelayedDeath()) return false;

    auto & kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
    if (!kPlayer.GetUnits().CanEverTrain(eUnit)) return false;
    if (kPlayer.GetUnits().IsBuildDisabled(eUnit)) return false;
    const auto * pUnitInfo = Definitions::GetUnitDefinitions().At(uint(eUnit));
    if (!pUnitInfo) return false;
    if (!IsValidDomainForUnit(eUnit)) return false;

    const auto * pUnitXP2Info = Definitions::GetUnit_XP2Definitions().Find(pUnitInfo->GetTypeHash());
    if (pUnitXP2Info && pUnitXP2Info->IsMajorCivOnly() && !kPlayer.IsMajor()) return false;

    bool bTechValid = true;
    const auto * prereqTech = pUnitInfo->GetPrereqTechReference();
    if (prereqTech && !ignorePrereqs) {
        const auto eTech = TechTypes(prereqTech->GetCollectionIndex());
        bTechValid = kPlayer.GetTechs().HasTech(eTech);
    }
    if (!bTechValid) return false;
    bool bCivicValid = true;
    const auto * prereqCivic = pUnitInfo->GetPrereqCivicReference();
    if (prereqCivic && !ignorePrereqs) {
        const auto eCivic = CivicTypes(prereqCivic->GetCollectionIndex());
        bCivicValid = kPlayer.GetCulture().HasCivic(eCivic);
    }
    if (!bCivicValid) return false;

    if (Rules::Units::Get().IsUnitObsolete(eUnit, kPlayer) && !ignorePrereqs) return false;

    for (const auto * const & pkUpgradeInfo : pUnitInfo->GetUpgradeUnitCollection()) {
        if (!pkUpgradeInfo) continue;
        const auto * pUpgradeUnitReference = pkUpgradeInfo->GetUpgradeUnitReference();
        auto eUpgradeUnit = UnitTypes(pUpgradeUnitReference->GetCollectionIndex());
        const auto * pUpgradeUnitInfo = Definitions::GetUnitDefinitions().At(uint(eUpgradeUnit));
        const auto eReplacementUnit = Rules::Units::Get().HasAvailableReplacementForUnit(eUpgradeUnit, kPlayer);
        const bool bReplacementAvailable = eReplacementUnit != UnitTypes(-1);
        if (bReplacementAvailable) {
            pUpgradeUnitInfo = Definitions::GetUnitDefinitions().At(uint(eReplacementUnit));
            eUpgradeUnit = eReplacementUnit;
        }

        const auto * prereqUpgradeTech = pUpgradeUnitInfo->GetPrereqTechReference();
        bool bUpgradeTechValid = true;
        if (prereqUpgradeTech) {
            const auto eTech = TechTypes(prereqUpgradeTech->GetCollectionIndex());
            bUpgradeTechValid = kPlayer.GetTechs().HasTech(eTech);
        }
        const auto * prereqUpgradeCivic = pUpgradeUnitInfo->GetPrereqCivicReference();
        bool bUpgradeCivicValid = true;
        if (prereqUpgradeCivic) {
            const auto eCivic = CivicTypes(prereqUpgradeCivic->GetCollectionIndex());
            bUpgradeCivicValid = kPlayer.GetCulture().HasCivic(eCivic);
        }
        if (kPlayer.GetUnits().CanEverTrain(eUpgradeUnit) && bUpgradeTechValid && bUpgradeCivicValid) {
            if (kPlayer.IsMajor()) {
                const auto * strategicResource = pUpgradeUnitInfo->GetStrategicResourceReference();
                if (!strategicResource || CanIgnoreStrategicResourceRequirements()) return false;

                const auto & kPlayerResources = kPlayer.GetResources();
                const auto eResource = ResourceTypes(strategicResource->GetCollectionIndex());
                const int iAvailableAmount = kPlayerResources.GetResourceAmount(eResource,
                    ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
                if (iAvailableAmount >= GetUnitResourceCost(eUpgradeUnit, eMilitaryFormation)) return false;
            }
        }
    }

    bool bPrereqBuildingOK = pUnitInfo->GetPrereqBuildingCollection().GetCount() == 0 || ignorePrereqs;
    for (const auto * const & pBuildingInfo : pUnitInfo->GetPrereqBuildingCollection()) {
        if (pBuildingInfo && !ignorePrereqs) {
            const auto ePrereqBuilding = BuildingTypes(pBuildingInfo->GetCollectionIndex());
            if (GetCity().GetBuildings().HasBuilding(ePrereqBuilding) &&
                !GetCity().GetBuildings().IsPillaged(ePrereqBuilding)) {
                const int iNumSupported = GetCity().GetBuildings().GetNumUnitsSupported(ePrereqBuilding);
                if (iNumSupported == -1) {
                    bPrereqBuildingOK = true;
                } else if (iNumSupported > kPlayer.GetUnits().GetNumUnitsFromCity(eUnit, GetCity().GetID()) &&
                    (GetCity().GetBuildings().GetNumGreatWorkSlots(ePrereqBuilding) == 0 ||
                        GetCity().GetBuildings().GetFreeSlot(ePrereqBuilding) != -1)) {
                    bPrereqBuildingOK = true;
                }
            }
        }
    }
    if (!bPrereqBuildingOK) return false;

    const auto & kHeroesManager = Game::HeroesManager::Get();
    if (kHeroesManager.GetUnitHeroClassType(eUnit) != HeroClassTypes(-1) &&
        !kHeroesManager.CanTrain(GetCity(), eUnit, bIsExclusionTest, pkResults)) return false;

    if (pUnitInfo->IsEnabledByReligion()) {
        const auto & kReligion = kPlayer.GetReligion();
        if (kReligion.GainsAllFollowerBeliefs()) {
            bool bReligionFound = false;
            const auto & kCollection = Definitions::GetReligionDefinitions();
            for (const auto * const & pkReligionInfo : kCollection) {
                const auto eReligion = ReligionTypes(pkReligionInfo->GetCollectionIndex());
                if (!Game::Religion::Get().IsEnabledByThisReligion(eReligion, eUnit)) continue;
                bReligionFound = true;
                if (m_pCity->GetReligion().GetNumFollowers(eReligion) < 1) return false;
            }
            if (!bReligionFound) return false;
        } else {
            const auto eReligion = GetCity().GetReligion().GetMajorityReligion();
            if (eReligion == ReligionTypes(-1) ||
                !Game::Religion::Get().IsEnabledByThisReligion(eReligion, eUnit)) return false;
        }
    }
    if (pUnitInfo->GetReligiousStrength() > 0 &&
        GetCity().GetReligion().GetMajorityReligion() == ReligionTypes(-1)) return false;
    if (pUnitInfo->IsRequiresInquisition() && !kPlayer.GetReligion().HasLaunchedInquisition()) return false;

    if (pUnitInfo->IsSpy()) {
        const int spiesAllowed = kPlayer.GetEspionage().GetSpyCapacity();
        int otherSpies = kPlayer.GetStats().GetNumUnitsOfType(eUnit, MilitaryFormationTypes(0), false, true) +
            kPlayer.GetEspionage().GetNumSpiesOffMap();
        const auto currentProduction = GetCurrentProductionUnit();
        if (currentProduction != UnitTypes(-1) && currentProduction == eUnit) --otherSpies;
        if (spiesAllowed <= otherSpies) return false;
    }

    if (bIsExclusionTest || ignorePrereqs) return true;

    if (pUnitInfo->IsMakeTradeRoute()) {
        if (kPlayer.IsFreeCities()) return false;
        const int routesAllowed = kPlayer.GetTrade().GetOutgoingRouteCapacity();
        int otherTraders = kPlayer.GetStats().GetNumUnitsOfType(
            eUnit, MilitaryFormationTypes(0), false, true);
        const auto currentProduction = GetCurrentProductionUnit();
        if (currentProduction != UnitTypes(-1) && currentProduction == eUnit) --otherTraders;
        if (routesAllowed <= otherTraders) {
            if (!pkResults) return false;
            Localization::String szString("LOC_UNIT_TRAIN_FULL_TRADE_ROUTE_CAPACITY");
            Reporting::AddString(*pkResults, 0x87150719u, szString);
            return false;
        }
    }

    const bool bHasBuildCharges = pUnitInfo->GetBuildCharges() > 0;
    const auto & pCityDistricts = GetCity().GetDistricts();
    bool bDistrictValid = false;
    bool bDistrictIsPillaged = false;
    bool bDistrictIsContaminated = false;
    bool bDistrictOccupied = false;
    const auto * prereqDistrict = pUnitInfo->GetPrereqDistrictReference();
    if (prereqDistrict) {
        const auto eDistrict = DistrictTypes(prereqDistrict->GetCollectionIndex());
        if (pCityDistricts.HasDistrict(eDistrict, true, false)) {
            if (pCityDistricts.AreAllPillaged(eDistrict)) {
                if (pkResults) {
                    Localization::String szString = Localization::Lookup("LOC_UNIT_TRAIN_REQUIRED_DISTRICT_DESTROYED");
                    Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                bDistrictIsPillaged = true;
            }
            if (pCityDistricts.IsContaminated(eDistrict)) {
                if (pkResults) {
                    Localization::String szString = Localization::Lookup("LOC_UNIT_TRAIN_REQUIRED_DISTRICT_CONTAMINATED");
                    Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                bDistrictIsContaminated = true;
            }
            if (pCityDistricts.IsOccupiedByEnemy(eDistrict)) {
                if (pkResults) {
                    Localization::String szString = Localization::Lookup("LOC_UNIT_TRAIN_REQUIRED_DISTRICT_OCCUPIED_BY_ENEMY");
                    Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                bDistrictOccupied = true;
            }
            if (!bDistrictIsPillaged && !bDistrictIsContaminated && !bDistrictOccupied) {
                bDistrictValid = true;
            }
            if (std::strcmp(pUnitInfo->GetDomain(), "DOMAIN_AIR") == 0 && bDistrictValid) {
                const auto * pkDistrict = pCityDistricts.GetDistrict(
                    DistrictTypes(prereqDistrict->GetCollectionIndex()), false);
                if (pkDistrict) {
                    const int iSlotsOccupied =
                        ObjectPairing::Manager::GetInstance().GetChildren(pkDistrict->GetComponentID()).size();
                    if (pkDistrict->GetAirSlots() <= iSlotsOccupied) {
                        if (!pkResults) return false;
                        Localization::String szString = Localization::Lookup("LOC_UNIT_TRAIN_NO_EMPTY_AIR_SLOTS");
                        Reporting::AddString(*pkResults, 0x87150719u, szString);
                        return false;
                    }
                }
            }
        } else {
            if (!pkResults) return false;
            Localization::String szString = Localization::Lookup("LOC_UNIT_TRAIN_REQUIRES_DISTRICT");
            szString << Definitions::GetDistrictDefinitions().At(prereqDistrict->GetCollectionIndex())->GetName();
            Reporting::AddString(*pkResults, 0x87150719u, szString);
            return false;
        }
    } else {
        const auto & kDistricts = GetCity().GetDistricts();
        const bool bCityCenterTrainWhenContaminated =
            Context::Globals::GetParameters()->CITY_CENTER_TRAIN_WHEN_CONTAMINATED();
        bool bCityCenterPillaged = false;
        bool bCityCenterContaminated = false;
        bool bCityCenterOccupied = false;
        if (GetCity().HasDistrict()) {
            const auto & kCityCenterDistrict = GetCity().GetDistrict();
            if (pCityDistricts.AreAllPillaged(kCityCenterDistrict.GetType())) bCityCenterPillaged = true;
            if (pCityDistricts.IsContaminated(kCityCenterDistrict.GetType()) &&
                !bCityCenterTrainWhenContaminated) bCityCenterContaminated = true;
            if (pCityDistricts.IsOccupiedByEnemy(kCityCenterDistrict.GetType())) bCityCenterOccupied = true;
        }

        bool bHasMilitaryDistrict = false;
        if (pUnitInfo->GetCombat() > 0 || pUnitInfo->GetRangedCombat() > 0 ||
            pUnitInfo->GetBombard() > 0) {
            const auto eUnitDomain = Definition::Utility::NameToDomainType(pUnitInfo->GetDomainHash());
            for (auto it = kDistricts.Begin(); it != kDistricts.End(); ++it) {
                const auto * pDistrict = kDistricts.Find(*it);
                if (pDistrict && pDistrict->IsComplete()) {
                    if (pDistrict->GetMilitaryDomain() == eUnitDomain) {
                        bHasMilitaryDistrict = true;
                        bool bMilitaryDistrictPillaged = false;
                        bool bMilitaryDistrictContaminated = false;
                        bool bMilitaryDistrictOccupied = false;
                        if (pCityDistricts.AreAllPillaged(pDistrict->GetType())) bMilitaryDistrictPillaged = true;
                        if (pCityDistricts.IsContaminated(pDistrict->GetType())) bMilitaryDistrictContaminated = true;
                        if (pCityDistricts.IsOccupiedByEnemy(pDistrict->GetType())) bMilitaryDistrictOccupied = true;
                        bool bOnlyConsiderMilitaryDistrict = false;
                        if (pDistrict->GetMilitaryDomain() == DomainTypes::DOMAIN_SEA) {
                            // Training at a military district assumes the city is placed.
                            const auto * pkPlot = GetCity().GetPlot();
                            if (pkPlot->HasCityAttributes() &&
                                !pkPlot->GetCityAttributes().IsDomainValid(DomainMask::DOMAIN_MASK_SEA)) {
                                bOnlyConsiderMilitaryDistrict = true;
                            }
                        }

                        if (bMilitaryDistrictPillaged &&
                                (bCityCenterPillaged || bOnlyConsiderMilitaryDistrict)) {
                            if (pkResults) {
                                const char * szKey = bOnlyConsiderMilitaryDistrict ?
                                    "LOC_UNIT_TRAIN_REQUIRED_DISTRICT_DESTROYED" : "LOC_UNIT_TRAIN_REQUIRED_DISTRICTS_DESTROYED";
                                Localization::String szString = Localization::Lookup(szKey);
                                Reporting::AddString(*pkResults, 0x87150719u, szString);
                            }
                            bDistrictIsPillaged = true;
                        }
                        if (bMilitaryDistrictContaminated &&
                                (bCityCenterContaminated || bOnlyConsiderMilitaryDistrict)) {
                            if (pkResults) {
                                Localization::String szString = Localization::Lookup(
                                    "LOC_UNIT_TRAIN_REQUIRED_DISTRICTS_CONTAMINATED");
                                Reporting::AddString(*pkResults, 0x87150719u, szString);
                            }
                            bDistrictIsContaminated = true;
                        }
                        if (bMilitaryDistrictOccupied &&
                                (bCityCenterOccupied || bOnlyConsiderMilitaryDistrict)) {
                            if (pkResults) {
                                Localization::String szString = Localization::Lookup(
                                    "LOC_UNIT_TRAIN_REQUIRED_DISTRICTS_OCCUPIED_BY_ENEMY");
                                Reporting::AddString(*pkResults, 0x87150719u, szString);
                            }
                            bDistrictOccupied = true;
                        }
                    }
                }
            }
        }

        if (!bHasMilitaryDistrict) {
            if (bCityCenterPillaged) {
                if (!bHasBuildCharges && pkResults) {
                    Localization::String szString = Localization::Lookup("LOC_UNIT_TRAIN_REQUIRED_DISTRICT_DESTROYED");
                    Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                bDistrictIsPillaged = true;
            }
            if (bCityCenterContaminated) {
                if (!bHasBuildCharges && pkResults) {
                    Localization::String szString = Localization::Lookup("LOC_UNIT_TRAIN_REQUIRED_DISTRICT_CONTAMINATED");
                    Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                bDistrictIsContaminated = true;
            }
        }
    }

    if ((bDistrictIsPillaged && !bDistrictIsContaminated) || bDistrictOccupied) return false;
    if (bDistrictIsContaminated && !bHasBuildCharges) return false;

    int iPopulationNeeded = pUnitInfo->GetPrereqPopulation().IsValid() ?
        pUnitInfo->GetPrereqPopulation().Get() : 0;
    if (pUnitInfo->GetPopulationCost().IsValid()) {
        const int iPopulationCost = pUnitInfo->GetPopulationCost().Get();
        if (iPopulationCost + 1 > iPopulationNeeded) iPopulationNeeded = iPopulationCost + 1;
    }
    if (iPopulationNeeded > GetCity().GetPopulation()) {
        if (!pkResults) return false;
        Localization::String szString = Localization::Lookup("LOC_UNIT_TRAIN_REQUIRES_POPULATION");
        szString << iPopulationNeeded;
        Reporting::AddString(*pkResults, 0x87150719u, szString);
        return false;
    }

    if (kPlayer.IsMajor() && !CanIgnoreStrategicResourceRequirements()) {
        const auto * strategic = pUnitInfo->GetStrategicResourceReference();
        if (strategic && !ignoreResourceRequirements && m_axUnitProgress[int(eUnit)] <= FixedPoint(0)) {
            const auto & kPlayerResources = kPlayer.GetResources();
            const auto eResource = ResourceTypes(strategic->GetCollectionIndex());
            const int iUnitResourceCost = GetUnitResourceCost(eUnit, eMilitaryFormation);
            const int iAvailableResourceAmount = kPlayerResources.GetResourceAmount(eResource,
                ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
            if (iAvailableResourceAmount < iUnitResourceCost) {
                if (!pkResults) return false;
                Localization::String szString;
                if (iAvailableResourceAmount > 0) {
                    szString = Localization::Lookup(
                        "LOC_UNIT_TRAIN_REQUIRES_RESOURCE_AMOUNT_PARTIAL");
                    szString << iUnitResourceCost - iAvailableResourceAmount;
                } else {
                    szString = Localization::Lookup(
                        "LOC_UNIT_TRAIN_REQUIRES_RESOURCE_AMOUNT");
                    szString << iUnitResourceCost;
                }
                szString << strategic->GetName();
                String::Basic resourceIcon("[ICON_");
                resourceIcon.Append(strategic->GetTypeName());
                resourceIcon.AppendLiteral("]");
                szString << resourceIcon.c_str();
                Reporting::AddString(*pkResults, 0x87150719u, szString);
                return false;
            }
        }
    }

    if (pUnitInfo->GetCombat() > 0) {
        bool bCanTrainCorps = false;
        bool bCanTrainArmy = false;
        bool bCorpsArmiesEnabled = true;
        const auto eDomain = Definition::Utility::NameToDomainType(pUnitInfo->GetDomainHash());
        const auto * pUnitXP2Info =
            Definitions::GetUnit_XP2Definitions().Find(pUnitInfo->GetTypeHash());
        if (pUnitXP2Info) {
            if (!pUnitXP2Info->IsCanFormMilitaryFormation()) {
                bCorpsArmiesEnabled = false;
            }
        }

        if (bCorpsArmiesEnabled) {
            const auto * pFormCorpsCommandInfo =
                Definitions::GetUnitCommandDefinitions().Find(0x1d13421du);
            if (pFormCorpsCommandInfo && Rules::Units::Get().CanFormMilitaryFormation(
                    GetCity().GetOwner(), eDomain, MilitaryFormationTypes::CORPS_MILITARY_FORMATION, nullptr) &&
                GetCorpsArmiesProductionDiscount(eUnit) > FixedPoint(0)) {
                bCanTrainCorps = true;
                if (pkResults) pkResults->SetVariant(0x3652555au, true);
            }
            const auto * pFormArmyCommandInfo =
                Definitions::GetUnitCommandDefinitions().Find(0xae2337d1u);
            if (pFormArmyCommandInfo && Rules::Units::Get().CanFormMilitaryFormation(
                    GetCity().GetOwner(), eDomain, MilitaryFormationTypes::ARMY_MILITARY_FORMATION, nullptr) &&
                GetCorpsArmiesProductionDiscount(eUnit) > FixedPoint(0)) {
                bCanTrainArmy = true;
                if (pkResults) pkResults->SetVariant(0x5b6ee26bu, true);
            }
        }

        if (eMilitaryFormation == MilitaryFormationTypes::CORPS_MILITARY_FORMATION && !bCanTrainCorps)
            return false;
        if (eMilitaryFormation == MilitaryFormationTypes::ARMY_MILITARY_FORMATION && !bCanTrainArmy)
            return false;
    } else if (eMilitaryFormation != MilitaryFormationTypes::NO_MILITARY_FORMATION &&
        eMilitaryFormation != MilitaryFormationTypes::STANDARD_MILITARY_FORMATION) {
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2855d50
GameCore::MilitaryFormationTypes BuildQueue::GetBestFormationFor(GameCore::UnitTypes eUnit) const {
    if (CanTrain(eUnit, false, nullptr, MilitaryFormationTypes::ARMY_MILITARY_FORMATION, false, false))
        return MilitaryFormationTypes::ARMY_MILITARY_FORMATION;
    return CanTrain(eUnit, false, nullptr, MilitaryFormationTypes::CORPS_MILITARY_FORMATION, false, false)
        ? MilitaryFormationTypes::CORPS_MILITARY_FORMATION : MilitaryFormationTypes::STANDARD_MILITARY_FORMATION;
}

// Linux XP2 RVA 0x284e410
bool BuildQueue::CanConstruct(BuildingTypes eBuilding, Requirements::Results & kResults,
    bool bIgnoreTechPrereq, bool bIgnoreCivicPrereq, bool bIgnoreBuildingPrereq,
    bool bAllowUniqueOverride, bool bIgnoreResourceRequirements) const {
    if (GetCity().IsDelayedDeath()) return false;

    auto & kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
    if (bAllowUniqueOverride) eBuilding = kPlayer.GetCities().GetBuildBuilding(eBuilding);
    const auto * pBuildingInfo = Definitions::GetBuildingDefinitions().At(uint(eBuilding));
    if (!pBuildingInfo) {
        kResults.FullFailure = true;
        return false;
    }
    if (pBuildingInfo->IsInternalOnly()) {
        kResults.FullFailure = true;
        return false;
    }
    if (!kPlayer.GetCities().CanEverConstruct(eBuilding)) {
        kResults.FullFailure = true;
        return false;
    }
    if (kPlayer.GetCities().IsCityProductionBanned(eBuilding)) {
        kResults.FullFailure = true;
        return false;
    }
    if (pBuildingInfo->IsCapital()) {
        kResults.FullFailure = true;
        return false;
    }
    if (pBuildingInfo->GetPrereqDistrict()) {
        const auto ePrereqDistrict = DistrictTypes(pBuildingInfo->GetPrereqDistrictReference()->GetCollectionIndex());
        if (kPlayer.GetCities().IsDistrictBuildingBanned(ePrereqDistrict)) {
            kResults.FullFailure = true;
            return false;
        }
    }

    kResults.MeetsRequirements = true;
    if (!bIgnoreTechPrereq) {
        const auto * prereqTech = pBuildingInfo->GetPrereqTechReference();
        if (prereqTech) {
            const auto eTech = TechTypes(prereqTech->GetCollectionIndex());
            if (kResults.NeededTech == TechTypes(-1) && !kPlayer.GetTechs().HasTech(eTech)) {
                kResults.NeededTech = eTech;
                kResults.MeetsRequirements = false;
            }
        }
    }
    if (!bIgnoreCivicPrereq) {
        const auto * prereqCivic = pBuildingInfo->GetPrereqCivicReference();
        if (prereqCivic) {
            const auto eCivic = CivicTypes(prereqCivic->GetCollectionIndex());
            if (kResults.NeededCivic == CivicTypes(-1) && !kPlayer.GetCulture().HasCivic(eCivic)) {
                kResults.NeededCivic = eCivic;
                kResults.MeetsRequirements = false;
            }
        }
    }

    const auto & kCityBuildings = GetCity().GetBuildings();
    const auto & kCityDistricts = GetCity().GetDistricts();
    for (const auto * const & sharedIt : pBuildingInfo->GetPrereqBuildingCollection()) {
        if (!sharedIt) continue;
        const auto ePrereqBuilding = kPlayer.GetCities().GetBuildBuilding(
            BuildingTypes(sharedIt->GetCollectionIndex()));
        const auto * pPrereqBuildingInfo = Definitions::GetBuildingDefinitions().At(uint(ePrereqBuilding));
        if (!pPrereqBuildingInfo || !pPrereqBuildingInfo->GetOuterDefenseHitPoints().IsValid() ||
            pPrereqBuildingInfo->GetOuterDefenseHitPoints().Get() <= 0 || bIgnoreBuildingPrereq) continue;
        if (!kCityBuildings.HasBuilding(ePrereqBuilding)) {
            kResults.FullFailure = true;
            return false;
        }
        if (GetCity().GetCombat().GetHighestOuterDefenseDamage() > 0) {
            kResults.NeededBuilding = ePrereqBuilding;
            kResults.MeetsRequirements = false;
            return false;
        }
    }

    DistrictTypes eAdjacentDistrict = DistrictTypes(-1);
    const District::Instance * pkAdjacentDistrict = nullptr;
    const auto * prereqAdjacentDistrict = pBuildingInfo->GetAdjacentDistrictReference();
    if (prereqAdjacentDistrict) {
        eAdjacentDistrict = DistrictTypes(prereqAdjacentDistrict->GetCollectionIndex());
        pkAdjacentDistrict = GetCity().GetDistricts().GetDistrict(eAdjacentDistrict, false);
        if (!pkAdjacentDistrict) {
            eAdjacentDistrict = kPlayer.GetDistricts().GetBuildDistrict(eAdjacentDistrict);
            pkAdjacentDistrict = GetCity().GetDistricts().GetDistrict(eAdjacentDistrict, false);
        }
    }
    kResults.NeededAdjacentDistrict = eAdjacentDistrict;
    if (eAdjacentDistrict != DistrictTypes(-1) && pkAdjacentDistrict && pkAdjacentDistrict->IsComplete() &&
        kPlayer.GetDistricts().CanEverZone(eAdjacentDistrict)) {
        kResults.NeededAdjacentDistrict = DistrictTypes(-1);
        if (kCityDistricts.AreAllPillaged(eAdjacentDistrict)) {
            kResults.DistrictIsPillaged = true;
            kResults.MeetsRequirements = false;
        }
        if (kCityDistricts.IsContaminated(eAdjacentDistrict)) {
            kResults.LocationIsContaminated = true;
            kResults.MeetsRequirements = false;
        }
        if (kCityDistricts.IsOccupiedByEnemy(eAdjacentDistrict)) {
            kResults.IsOccupied = true;
            kResults.MeetsRequirements = false;
        }
    }

    if (kCityBuildings.HasBuilding(eBuilding)) {
        bool bFlooded = false;
        const int iPlotIndex = kCityBuildings.GetBuildingLocation(eBuilding);
        if (iPlotIndex >= 0) {
            bFlooded = Map::Terrain::Manager::Get().IsFlooded(iPlotIndex);
        }
        if (!kCityBuildings.IsPillaged(eBuilding) || bFlooded) {
            kResults.FullFailure = true;
            kResults.AlreadyExists = true;
            return false;
        }

        DistrictTypes eDistrict = DistrictTypes(-1);
        const District::Instance * pkDistrict = nullptr;
        const auto * prereqDistrict = pBuildingInfo->GetPrereqDistrictReference();
        if (prereqDistrict) {
            eDistrict = DistrictTypes(prereqDistrict->GetCollectionIndex());
            const int iBuildingPlot = kCityBuildings.GetBuildingLocation(eBuilding);
            pkDistrict = GetCity().GetDistricts().GetDistrictAt(iBuildingPlot);
            if (!pkDistrict || (pkDistrict->GetType() != eDistrict &&
                    pkDistrict->GetType() != kPlayer.GetDistricts().GetBuildDistrict(eDistrict))) {
                pkDistrict = GetCity().GetDistricts().GetDistrict(eDistrict, false);
                if (!pkDistrict) {
                    eDistrict = kPlayer.GetDistricts().GetBuildDistrict(eDistrict);
                    pkDistrict = GetCity().GetDistricts().GetDistrict(eDistrict, false);
                }
            }
            if (pkDistrict && pkDistrict->GetType() == kPlayer.GetDistricts().GetBuildDistrict(eDistrict))
                eDistrict = kPlayer.GetDistricts().GetBuildDistrict(eDistrict);
        }
        kResults.NeededDistrict = eDistrict;
        if (eDistrict != DistrictTypes(-1) && pkDistrict && pkDistrict->IsComplete() &&
            kPlayer.GetDistricts().CanEverZone(eDistrict)) {
            kResults.NeededDistrict = DistrictTypes(-1);
            if (kCityDistricts.IsPillaged(pkDistrict)) {
                kResults.DistrictIsPillaged = true;
                kResults.MeetsRequirements = false;
            }
            if (kCityDistricts.IsContaminated(pkDistrict)) {
                kResults.LocationIsContaminated = true;
                kResults.MeetsRequirements = false;
            }
            if (kCityDistricts.IsOccupiedByEnemy(pkDistrict)) {
                kResults.IsOccupied = true;
                kResults.MeetsRequirements = false;
            }
        }

        bool bHasRequiredBuildings = true;
        uint ij = 0;
        for (const auto * const & sharedIt : pBuildingInfo->GetPrereqBuildingCollection()) {
            if (!sharedIt) continue;
            bHasRequiredBuildings = false;
            const auto ePrereqBuilding = kPlayer.GetCities().GetBuildBuilding(
                BuildingTypes(sharedIt->GetCollectionIndex()));
            if (ePrereqBuilding == BuildingTypes(-1)) continue;
            switch (ij) {
            case 0: kResults.NeededBuilding = ePrereqBuilding; break;
            case 1: kResults.NeededBuildingTheSecond = ePrereqBuilding; break;
            case 2: kResults.NeededBuildingTheThird = ePrereqBuilding; break;
            }
            if (GetCity().GetBuildings().HasBuilding(ePrereqBuilding) &&
                !GetCity().GetBuildings().IsPillaged(ePrereqBuilding)) {
                kResults.NeededBuilding = BuildingTypes(-1);
                kResults.NeededBuildingTheSecond = BuildingTypes(-1);
                kResults.NeededBuildingTheThird = BuildingTypes(-1);
                bHasRequiredBuildings = true;
                break;
            }
            ++ij;
        }
        if (!bHasRequiredBuildings) kResults.MeetsRequirements = false;
        return kResults.MeetsRequirements;
    }

    if (pBuildingInfo->GetMaxPlayerInstances() > -1) {
        int iNumInstances = kPlayer.GetCities().GetNumBuildings(eBuilding);
        for (const auto & kCity : kPlayer.GetCities()) {
            if (kCity.GetComponentID() != GetCity().GetComponentID()) {
                if (kCity.GetBuildQueue().GetCurrentProductionBuilding() == eBuilding) {
                    ++iNumInstances;
                }
            }
        }
        if (iNumInstances >= pBuildingInfo->GetMaxPlayerInstances()) {
            kResults.FullFailure = true;
            return false;
        }
    }

    [[maybe_unused]] auto * pGame = Context::Globals::GetGame();
    if (pBuildingInfo->GetMaxWorldInstances() > -1) {
        int iWorldInstances = City::Manager::GetNumBuildings(eBuilding);
        for (const auto & kCity : kPlayer.GetCities()) {
            if (kCity.GetComponentID() != GetCity().GetComponentID()) {
                if (kCity.GetBuildQueue().GetCurrentProductionBuilding() == eBuilding) ++iWorldInstances;
                else if (kCity.GetBuildQueue().GetConstructionPlot(eBuilding) != -1) ++iWorldInstances;
            }
        }
        if (iWorldInstances >= pBuildingInfo->GetMaxWorldInstances()) {
            kResults.FullFailure = true;
            return false;
        }
    }

    for (const auto * const & sharedIt : pBuildingInfo->GetMutuallyExclusiveBuildingReference()) {
        if (!sharedIt) continue;
        const auto * exclusiveBuilding = sharedIt->GetMutuallyExclusiveBuildingReference();
        const auto eExclusiveBuilding = BuildingTypes(exclusiveBuilding->GetCollectionIndex());
        if (GetCity().GetBuildings().HasBuilding(kPlayer.GetCities().GetBuildBuilding(eExclusiveBuilding))) {
            kResults.FullFailure = true;
            return false;
        }
    }

    const int iConstructionPlot = GetConstructionPlot(eBuilding);
    if (HasProductionProgress(eBuilding) && iConstructionPlot != -1) {
        for (const auto * const & sharedIt : pBuildingInfo->GetPrereqBuildingCollection()) {
            if (!sharedIt) continue;
            const auto ePrereqBuilding = kPlayer.GetCities().GetBuildBuilding(
                BuildingTypes(sharedIt->GetCollectionIndex()));
            if (ePrereqBuilding != BuildingTypes(-1) && GetCity().GetBuildings().HasBuilding(ePrereqBuilding) &&
                GetCity().GetBuildings().IsPillaged(ePrereqBuilding)) {
                kResults.NeededBuilding = ePrereqBuilding;
                kResults.MeetsRequirements = false;
                return false;
            }
        }
        const auto * pkDistrict = m_pCity->GetDistricts().GetDistrictAt(iConstructionPlot);
        if (Map::Terrain::Manager::Get().IsFlooded(iConstructionPlot) ||
            (pkDistrict && pkDistrict->IsPillaged())) {
            kResults.DistrictIsPillaged = true;
            kResults.MeetsRequirements = false;
        } else if (Game::Fallout::Manager::Get().GetFalloutTurnsRemaining(iConstructionPlot) > 0) {
            kResults.LocationIsContaminated = true;
            kResults.MeetsRequirements = false;
        } else if (Rules::Movement::Get().IsOccupiedByEnemy(m_pCity->GetOwner(), iConstructionPlot, true)) {
            kResults.IsOccupied = true;
            kResults.MeetsRequirements = false;
        } else {
            kResults.MeetsRequirements = true;
            kResults.FullFailure = false;
            kResults.bInProgress = true;
            return true;
        }
    }
    if (pBuildingInfo->IsRequiresAdjacentRiver() && !GetCity().GetPlot()->IsRiver()) {
        kResults.FullFailure = true;
        return false;
    }
    if (pBuildingInfo->GetCityAdjacentTerrain()) {
        const auto eAdjacentTerrain = TerrainTypes(pBuildingInfo->GetCityAdjacentTerrainReference()->GetCollectionIndex());
        bool bFound = false;
        for (int iI = 0; iI < 6; ++iI) {
            const auto * pAdjacentPlot = Context::Globals::GetMap()->GetAdjacentPlot(GetCity().GetX(), GetCity().GetY(), DirectionTypes(iI));
            if (pAdjacentPlot && pAdjacentPlot->GetTerrainType() == eAdjacentTerrain) bFound = true;
        }
        if (!bFound) {
            kResults.FullFailure = true;
            return false;
        }
    }

    if (pBuildingInfo->IsEnabledByReligion()) {
        const auto & cityBuildings = m_pCity->GetBuildings();
        for (auto * const & building : Definitions::GetBuildingDefinitions()) {
            const auto eBuildingType = BuildingTypes(building->GetCollectionIndex());
            if (cityBuildings.HasBuilding(eBuildingType) && building->IsEnabledByReligion()) {
                kResults.FullFailure = true;
                return false;
            }
        }
        const auto eReligion = GetCity().GetReligion().GetMajorityReligion();
        if (eReligion == ReligionTypes(-1) || !Game::Religion::Get().IsEnabledByThisReligion(eReligion, eBuilding)) {
            kResults.FullFailure = true;
            return false;
        }
    }
    if (pBuildingInfo->IsRequiresReligion() && !kPlayer.GetReligion().HasCreatedReligion()) {
        kResults.FullFailure = true;
        return false;
    }
    if (pBuildingInfo->GetOuterDefenseStrength() > 0 && kPlayer.GetCities().GetCityUrbanDefenses() > 0) {
        kResults.FullFailure = true;
        return false;
    }

    if (!bIgnoreBuildingPrereq) {
        uint ij = 0;
        for (const auto * const & sharedIt : pBuildingInfo->GetPrereqBuildingCollection()) {
            if (!sharedIt) continue;
            const auto ePrereqBuilding = kPlayer.GetCities().GetBuildBuilding(
                BuildingTypes(sharedIt->GetCollectionIndex()));
            if (ePrereqBuilding == BuildingTypes(-1)) continue;
            switch (ij) {
            case 0: kResults.NeededBuilding = ePrereqBuilding; break;
            case 1: kResults.NeededBuildingTheSecond = ePrereqBuilding; break;
            case 2: kResults.NeededBuildingTheThird = ePrereqBuilding; break;
            }
            if (GetCity().GetBuildings().HasBuilding(ePrereqBuilding) &&
                !GetCity().GetBuildings().IsPillaged(ePrereqBuilding)) {
                kResults.NeededBuilding = BuildingTypes(-1);
                kResults.NeededBuildingTheSecond = BuildingTypes(-1);
                kResults.NeededBuildingTheThird = BuildingTypes(-1);
                break;
            }
            ++ij;
        }
        if (kResults.NeededBuilding != BuildingTypes(-1)) kResults.MeetsRequirements = false;
    }

    const auto * prereqDistrict = pBuildingInfo->GetPrereqDistrictReference();
    if (prereqDistrict) {
        const auto eDistrict = DistrictTypes(prereqDistrict->GetCollectionIndex());
        const auto eUniqueDistrict = kPlayer.GetDistricts().GetBuildDistrict(eDistrict);
        const auto * pkDistrict = GetCity().GetDistricts().GetDistrict(eUniqueDistrict, false);
        if (pkDistrict && pkDistrict->IsComplete()) {
            kResults.NeededDistrict = DistrictTypes(-1);
            if (kCityDistricts.AreAllPillaged(eUniqueDistrict)) {
                kResults.DistrictIsPillaged = true;
                kResults.MeetsRequirements = false;
            }
            if (kCityDistricts.IsContaminated(eUniqueDistrict)) {
                kResults.LocationIsContaminated = true;
                kResults.MeetsRequirements = false;
            }
            if (kCityDistricts.IsOccupiedByEnemy(eUniqueDistrict)) {
                kResults.IsOccupied = true;
                kResults.MeetsRequirements = false;
            }
            // IsOccupiedByEnemy just read the same completed district's plot.
            const int iPlotIndex = pkDistrict->GetPlot()->GetIndex();
            if (iPlotIndex >= 0 && Map::Terrain::Manager::Get().IsFlooded(iPlotIndex)) {
                kResults.DistrictIsPillaged = true;
                kResults.MeetsRequirements = false;
            }
        } else if (kPlayer.GetDistricts().CanEverZone(eUniqueDistrict)) {
            kResults.MeetsRequirements = false;
            kResults.NeededDistrict = eUniqueDistrict;
        } else {
            kResults.MeetsRequirements = false;
            kResults.FullFailure = true;
        }
    }

    if (pBuildingInfo->GetGovernmentTierRequirement()) {
        const auto * pBuildingReqTier = Definitions::GetGovernmentTierDefinitions().Find(
            Utilities::MakeHash(pBuildingInfo->GetGovernmentTierRequirement()));
        const auto * pGovDef = Definitions::GetGovernmentDefinitions().Find(
            uint(kPlayer.GetCulture().GetCurrentGovernment()));
        const char * pReqTier = pGovDef ? pGovDef->GetTier() : nullptr;
        if (!pReqTier) {
            kResults.FullFailure = true;
            return false;
        }
        const auto * pGovTier = Definitions::GetGovernmentTierDefinitions().Find(
            Utilities::MakeHash(pReqTier));
        if (pGovTier->GetSorting() < pBuildingReqTier->GetSorting()) {
            kResults.FullFailure = true;
            return false;
        }
    }

    const auto * buildingDefXp2 = Definitions::GetBuilding_XP2Definitions().Find(pBuildingInfo->GetBuildingTypeHash());
    if (buildingDefXp2 && buildingDefXp2->IsBlocksCoastalFlooding()) {
        auto kCityID = GetCity().GetComponentID();
        auto & kCoastalLowlands = Map::Terrain::Manager::Edit().EditCoastalLowlands();
        bool bFoundLowland = false;
        // Linux XP2 RVA 0x2855e00
        auto checkAtLeastOneValidTile = [kCityID, &bFoundLowland](PlotCoord kLocation) {
            const auto * pPlot = Map::GetInstance().GetPlot(kLocation);
            if (!pPlot || !(pPlot->GetCityAttributes().GetOwningCity() == kCityID)) return;
            const auto eLowland = Map::Terrain::Manager::Get().GetCoastalLowlandType(pPlot->GetIndex());
            if (eLowland != CoastalLowlandTypes::NO_COASTAL_LOWLAND &&
                !Map::Terrain::Manager::Get().IsSubmerged(pPlot->GetIndex()))
                bFoundLowland = true;
        };
        kCoastalLowlands.EnumerateCityCoastalLowlands(kCityID, checkAtLeastOneValidTile);
        if (!bFoundLowland) {
            kResults.FullFailure = true;
            return false;
        }
    }

    if (!bIgnoreResourceRequirements) {
        for (auto * const pkResourceCostInfo : Definitions::GetBuilding_ResourceCostDefinitions()) {
            if (!pkResourceCostInfo || !pkResourceCostInfo->GetBuildingReference() ||
                !pkResourceCostInfo->GetResourceReference() ||
                uint(eBuilding) != pkResourceCostInfo->GetBuildingReference()->GetCollectionIndex()) continue;
            const auto eResource = ResourceTypes(pkResourceCostInfo->GetResourceReference()->GetCollectionIndex());
            const auto & kPlayerResources = kPlayer.GetResources();
            const int iNumResourcesNeeded = pkResourceCostInfo->GetStartProductionCost();
            if (kPlayerResources.GetResourceAmount(eResource,
                    ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) < iNumResourcesNeeded) {
                kResults.NeedsResources = true;
                kResults.MeetsRequirements = false;
            }
        }
    }

    kResults.MeetsRequirements &= kResults.NeededDistrict == DistrictTypes(-1);
    return kResults.MeetsRequirements && !kResults.FullFailure;
}

// Linux XP2 RVA 0x2855e60
bool BuildQueue::CanConstruct(BuildingTypes eBuilding, bool bIsExclusionTest,
    const GameCore::PlotCoord & kLocation, GameCore::City::Operations::ResultsType * pkResults,
    bool bIgnoreTechPrereq, bool bIgnoreCivicPrereq, bool bIgnoreBuildingPrereq,
    bool bAllowUniqueOverride, bool bIgnoreResourceRequirements) const {
    if (GetCity().IsDelayedDeath()) return false;

    auto & kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
    if (bAllowUniqueOverride) eBuilding = kPlayer.GetCities().GetBuildBuilding(eBuilding);

    Requirements::Results queueResults;
    CanConstruct(eBuilding, queueResults, bIgnoreTechPrereq, bIgnoreCivicPrereq,
        bIgnoreBuildingPrereq, bAllowUniqueOverride, bIgnoreResourceRequirements);
    if (queueResults.bInProgress || queueResults.FullFailure || bIsExclusionTest) {
        return !queueResults.FullFailure
                && (queueResults.NeededTech == TechTypes(-1) || bIgnoreTechPrereq)
                && (queueResults.NeededCivic == CivicTypes(-1) || bIgnoreCivicPrereq)
                && queueResults.NeededDistrict == DistrictTypes(-1);
    }

    if (queueResults.NeededDistrict != DistrictTypes(-1)) {
        if (pkResults) {
            Localization::String szString = Localization::Lookup("LOC_BUILDING_CONSTRUCT_REQUIRES_DISTRICT");
            const auto * pDistrictInfo = Definitions::GetDistrictDefinitions().At(uint(queueResults.NeededDistrict));
            szString << pDistrictInfo->GetName();
            Reporting::AddString(*pkResults, 0x87150719u, szString);
        }
        return false;
    } else {
        if (queueResults.DistrictIsPillaged) {
            if (pkResults) {
                Localization::String szString = Localization::Lookup("LOC_BUILDING_CONSTRUCT_DISTRICT_IS_PILLAGED");
                Reporting::AddString(*pkResults, 0x87150719u, szString);
            }
            return false;
        }
        if (queueResults.LocationIsContaminated) {
            if (pkResults) {
                Localization::String szString = Localization::Lookup("LOC_BUILDING_CONSTRUCT_DISTRICT_IS_CONTAMINATED");
                Reporting::AddString(*pkResults, 0x87150719u, szString);
            }
            return false;
        }
        if (queueResults.DistrictIsOccupied) {
            if (pkResults) {
                Localization::String szString = Localization::Lookup("LOC_BUILDING_CONSTRUCT_DISTRICT_IS_OCCUPIED_BY_ENEMY");
                Reporting::AddString(*pkResults, 0x87150719u, szString);
            }
            return false;
        }
    }
    if (queueResults.NeededAdjacentDistrict != DistrictTypes(-1)) {
        if (pkResults) {
            Localization::String szString = Localization::Lookup(
                "LOC_TOOLTIP_BUILDING_REQUIRES_ADJACENT_DISTRICT");
            const auto * pDistrictInfo = Definitions::GetDistrictDefinitions().At(
                uint(queueResults.NeededAdjacentDistrict));
            szString << pDistrictInfo->GetName();
            Reporting::AddString(*pkResults, 0x87150719u, szString);
        }
    } else {
        if (queueResults.DistrictIsPillaged) {
            if (pkResults) {
                Localization::String szString = Localization::Lookup("LOC_BUILDING_CONSTRUCT_DISTRICT_IS_PILLAGED");
                Reporting::AddString(*pkResults, 0x87150719u, szString);
            }
        }
        if (queueResults.LocationIsContaminated) {
            if (pkResults) {
                Localization::String szString = Localization::Lookup("LOC_BUILDING_CONSTRUCT_DISTRICT_IS_CONTAMINATED");
                Reporting::AddString(*pkResults, 0x87150719u, szString);
            }
        }
        if (queueResults.DistrictIsOccupied) {
            if (pkResults) {
                Localization::String szString = Localization::Lookup("LOC_BUILDING_CONSTRUCT_DISTRICT_IS_OCCUPIED_BY_ENEMY");
                Reporting::AddString(*pkResults, 0x87150719u, szString);
            }
        }
    }

    if (queueResults.NeededBuilding != BuildingTypes(-1) && !bIgnoreBuildingPrereq) {
        if (pkResults) {
            const auto & buildings = Definitions::GetBuildingDefinitions();
            if (queueResults.NeededBuildingTheThird != BuildingTypes(-1)) {
                Localization::String szString = Localization::Lookup(
                    "LOC_BUILDING_CONSTRUCT_REQUIRES_THREE_BUILDINGS");
                szString << buildings.At(uint(queueResults.NeededBuilding))->GetName();
                szString << buildings.At(uint(queueResults.NeededBuildingTheSecond))->GetName();
                szString << buildings.At(uint(queueResults.NeededBuildingTheThird))->GetName();
                Reporting::AddString(*pkResults, 0x87150719u, szString);
            } else if (queueResults.NeededBuildingTheSecond != BuildingTypes(-1)) {
                Localization::String szString = Localization::Lookup(
                    "LOC_BUILDING_CONSTRUCT_REQUIRES_TWO_BUILDINGS");
                szString << buildings.At(uint(queueResults.NeededBuilding))->GetName();
                szString << buildings.At(uint(queueResults.NeededBuildingTheSecond))->GetName();
                Reporting::AddString(*pkResults, 0x87150719u, szString);
            } else {
                const auto * pPrereqBuildingInfo = buildings.At(uint(queueResults.NeededBuilding));
                // XP2 expects NeededBuilding to identify a real building even in the fallback message.
                if (pPrereqBuildingInfo && pPrereqBuildingInfo->GetOuterDefenseHitPoints().IsValid() &&
                    pPrereqBuildingInfo->GetOuterDefenseHitPoints().Get() > 0) {
                    if (!bIgnoreBuildingPrereq && GetCity().GetCombat().GetHighestOuterDefenseDamage() > 0) {
                        Localization::String repairString = Localization::Lookup(
                            "LOC_BUILDING_CONSTRUCT_REQUIRE_WALL_REPAIR");
                        repairString << pPrereqBuildingInfo->GetName();
                        Reporting::AddString(*pkResults, 0x87150719u, repairString);

                        const int iLastDamageTurn = GetCity().GetCombat().GetLastTurnAnyDistrictDamaged();
                        if (Context::Globals::GetGame()->GetCurrentGameTurn() < iLastDamageTurn +
                                Context::Globals::GetParameters()->COMBAT_HEAL_OUTER_DEFENSES_COOLDOWN()) {
                            repairString = Localization::Lookup("LOC_BUILDING_CONSTRUCT_TURNS_UNTIL_CAN_BE_REPAIRED");
                            repairString << pPrereqBuildingInfo->GetName();
                            const int iTurnsToRepair = iLastDamageTurn +
                                Context::Globals::GetParameters()->COMBAT_HEAL_OUTER_DEFENSES_COOLDOWN() -
                                Context::Globals::GetGame()->GetCurrentGameTurn();
                            repairString << iTurnsToRepair;
                            Reporting::AddString(*pkResults, 0x87150719u, repairString);
                        }
                    }
                } else {
                    Localization::String szString = Localization::Lookup("LOC_BUILDING_CONSTRUCT_REQUIRES_BUILDING");
                    szString << pPrereqBuildingInfo->GetName();
                    Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
            }
        }
        return false;
    }

    if (queueResults.IsOccupied == true) {
        if (!pkResults) return false;
        Localization::String szString = Localization::Lookup(
            "LOC_BUILDING_CONSTRUCT_DISTRICT_IS_OCCUPIED_BY_ENEMY");
        Reporting::AddString(*pkResults, 0x87150719u, szString);
        return false;
    }

    if (queueResults.NeedsResources && !bIgnoreResourceRequirements) {
        if (!pkResults) return false;
        for (auto * const pkResourceCostInfo : Definitions::GetBuilding_ResourceCostDefinitions()) {
            if (!pkResourceCostInfo || !pkResourceCostInfo->GetBuildingReference() ||
                !pkResourceCostInfo->GetResourceReference() ||
                uint(eBuilding) != pkResourceCostInfo->GetBuildingReference()->GetCollectionIndex()) continue;

            const auto eResource = ResourceTypes(
                pkResourceCostInfo->GetResourceReference()->GetCollectionIndex());
            const auto & kPlayerResources = kPlayer.GetResources();
            const int iRequiredAmount = pkResourceCostInfo->GetStartProductionCost();
            const int iAvailableAmount = kPlayerResources.GetResourceAmount(eResource,
                ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
            if (iAvailableAmount >= iRequiredAmount) continue;

            if (iAvailableAmount > 0) {
                Localization::String szString = Localization::Lookup(
                    "LOC_BUILDING_CONSTRUCT_REQUIRES_RESOURCE_AMOUNT_PARTIAL");
                szString << iRequiredAmount - iAvailableAmount;
                szString << pkResourceCostInfo->GetResourceReference()->GetName();
                String::Basic resourceIcon("[ICON_");
                resourceIcon.Append(pkResourceCostInfo->GetResourceReference()->GetTypeName());
                resourceIcon.AppendLiteral("]");
                szString << resourceIcon.c_str();
                Reporting::AddString(*pkResults, 0x87150719u, szString);
            } else {
                Localization::String szString = Localization::Lookup(
                    "LOC_BUILDING_CONSTRUCT_REQUIRES_RESOURCE_AMOUNT");
                szString << iRequiredAmount;
                szString << pkResourceCostInfo->GetResourceReference()->GetName();
                String::Basic resourceIcon("[ICON_");
                resourceIcon.Append(pkResourceCostInfo->GetResourceReference()->GetTypeName());
                resourceIcon.AppendLiteral("]");
                szString << resourceIcon.c_str();
                Reporting::AddString(*pkResults, 0x87150719u, szString);
            }
        }
        return false;
    }

    // The requirements pass above rejected missing building definitions.
    const auto * pBuildingInfo = Definitions::GetBuildingDefinitions().At(uint(eBuilding));
    const GameCore::City::Buildings & kCityBuildings = GetCity().GetBuildings();
    const bool bHasBuilding = kCityBuildings.HasBuilding(eBuilding);
    if (pBuildingInfo->IsRequiresPlacement() && !kLocation.IsValid() &&
        !HasBeenPlaced(eBuilding)) {
        if (bHasBuilding) return true;

        const auto * pkMap = Context::Globals::GetMap();
        const auto & kBuilder = pkMap->GetImprovementBuilder();
        const auto & kTerrainBuilder = pkMap->GetTerrainBuilder();
        ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>> aTargetPlots;
        ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>> aBlockedPlots;
        ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>> aMountainPlots;
        aTargetPlots.reserve(CityHexspace::GetNumPlots());
        aBlockedPlots.reserve(CityHexspace::GetNumPlots());
        aMountainPlots.reserve(CityHexspace::GetNumPlots());
        for (uint iPlotLoop = 0; iPlotLoop < CityHexspace::GetNumPlots(); ++iPlotLoop) {
            if (iPlotLoop != 0) {
                const auto * pLoopPlot = CityHexspace::GetPlotFromCityIndex(m_pCity.get(), int(iPlotLoop));
                if (pLoopPlot) {
                    bool modifiedValidFeature = GetValidFeatureForWonder(pLoopPlot->GetFeatureType());
                    bool canAutomaticallyRemoveFeature = kTerrainBuilder.CanCityRemoveFeature(pLoopPlot, GetCity(), false);
                    bool canAutomaticallyHarvestResource = Map::Resource::Manager::CanCityAutoHarvestResource(pLoopPlot, GetCity(), false);
                    if (kBuilder.CanHaveWonder(pLoopPlot, eBuilding, GetCity().GetOwner(), false, canAutomaticallyRemoveFeature, canAutomaticallyHarvestResource, false, modifiedValidFeature, m_pCity.get())) {
                        aTargetPlots.push_back(pLoopPlot->GetIndex());
                    } else if (pLoopPlot->GetOwner() == GetCity().GetOwner()) {
                        if (pLoopPlot->IsMountain()) {
                            aMountainPlots.push_back(pLoopPlot->GetIndex());
                        }

                        if (kBuilder.CanHaveWonder(pLoopPlot, eBuilding, GetCity().GetOwner(), true, true, true, false, modifiedValidFeature, m_pCity.get())) {
                            aBlockedPlots.push_back(pLoopPlot->GetIndex());
                        }
                    }
                }
            }
        }

        if (aMountainPlots.size() > 0 && pkResults)
            pkResults->SetVariant(0x2c755c3au, &aMountainPlots.front(), aMountainPlots.size());
        if (aBlockedPlots.size() > 0 && pkResults)
            pkResults->SetVariant(0xb66e0de5u, &aBlockedPlots.front(), aBlockedPlots.size());
        if (aTargetPlots.size() > 0) {
            if (pkResults) pkResults->SetVariant(0x7341ab55u, &aTargetPlots.front(), aTargetPlots.size());
            return true;
        }
        if (pkResults) {
            Localization::String szString("LOC_BUILDING_CONSTRUCT_NO_SUITABLE_LOCATION");
            Reporting::AddString(*pkResults, 0x87150719u, szString);
            pkResults->SetVariant(0x42fe8848u, true);
        }
        return false;
    }

    if (pBuildingInfo->IsRequiresPlacement() && !HasBeenPlaced(eBuilding)) {
        if (kLocation.IsValid()) {
            const auto * pkMap = Context::Globals::GetMap();
            const auto & kImprovementBuilder = pkMap->GetImprovementBuilder();
            const auto & kTerrainBuilder = pkMap->GetTerrainBuilder();
            const auto * pkPlot = pkMap->GetPlot(kLocation);

            // Like district zoning, explicit wonder placement expects an on-map plot.
            bool modifiedValidFeature = GetValidFeatureForWonder(pkPlot->GetFeatureType());
            bool canAutomaticallyRemoveFeature = kTerrainBuilder.CanCityRemoveFeature(pkPlot, GetCity(), false);
            bool canAutomaticallyHarvestResource = Map::Resource::Manager::CanCityAutoHarvestResource(pkPlot, GetCity(), false);
            if (pkPlot && kImprovementBuilder.CanHaveWonder(pkPlot, eBuilding, GetCity().GetOwner(), false, canAutomaticallyRemoveFeature, canAutomaticallyHarvestResource, false, modifiedValidFeature, m_pCity.get())) {
                if (pkResults) {
                    ImprovementTypes eImprovement = pkPlot->GetImprovementType();
                    FeatureTypes eFeatureToRemove = FeatureTypes(-1);
                    ResourceTypes eResourceToHarvest = ResourceTypes(-1);
                    bool canHaveWithoutRemovingFeature = kImprovementBuilder.CanHaveWonder(pkPlot, eBuilding, GetCity().GetOwner(), false, false, canAutomaticallyHarvestResource, false, modifiedValidFeature, m_pCity.get());
                    bool canHaveWithoutHarvestingResource = kImprovementBuilder.CanHaveWonder(pkPlot, eBuilding, GetCity().GetOwner(), false, canAutomaticallyRemoveFeature, false, false, modifiedValidFeature, m_pCity.get());
                    if (!canHaveWithoutRemovingFeature) {
                        eFeatureToRemove = pkPlot->GetFeatureType();
                        if (eFeatureToRemove != FeatureTypes(-1)) {
                            Localization::String szString = Localization::Lookup("LOC_DISTRICT_ZONE_WILL_REMOVE_FEATURE");
                            szString << Definitions::GetFeatureDefinitions().At(uint(eFeatureToRemove))->GetName();
                            Reporting::AddString(*pkResults, 0x65b91e04u, szString);
                        }
                    }
                    if (!canHaveWithoutHarvestingResource && pkPlot->GetResourceType() != ResourceTypes(-1)) {
                        eResourceToHarvest = pkPlot->GetResourceType();
                        if (eResourceToHarvest != ResourceTypes(-1)) {
                            Localization::String szString = Localization::Lookup("LOC_DISTRICT_ZONE_WILL_HARVEST_RESOURCE");
                            szString << Definitions::GetResourceDefinitions().At(uint(eResourceToHarvest))->GetName();
                            Reporting::AddString(*pkResults, 0x65b91e04u, szString);
                        }
                    }
                    if (eImprovement != ImprovementTypes(-1)) {
                        Localization::String szString = Localization::Lookup("LOC_DISTRICT_ZONE_WILL_REMOVE_IMPROVEMENT");
                        szString << Definitions::GetImprovementDefinitions().At(uint(eImprovement))->GetName();
                        Reporting::AddString(*pkResults, 0x65b91e04u, szString);
                    }

                    int iExtraProductionCost = GetBuildingProductionCost(eBuilding, eFeatureToRemove, eResourceToHarvest) - GetBuildingProductionCost(eBuilding, FeatureTypes(-1), ResourceTypes(-1));
                    if (iExtraProductionCost > 0) {
                        int iExtraTurns = GetTurnsLeft(eBuilding, FixedPoint(0), eFeatureToRemove, eResourceToHarvest) - GetTurnsLeft(eBuilding, FixedPoint(0), FeatureTypes(-1), ResourceTypes(-1));
                        Localization::String szString = Localization::Lookup("LOC_DISTRICT_ZONE_WILL_COST_EXTRA_PRODUCTION");
                        szString << iExtraTurns;
                        szString << iExtraProductionCost;
                        Reporting::AddString(*pkResults, 0x65b91e04u, szString);
                    }
                }
            } else {
                if (pkResults) {
                    pkResults->SetVariant(0x42fe8848u, true);
                }
                return false;
            }
        }
    }

    return true;
}

// Linux XP2 RVA 0x2857170
bool BuildQueue::CanZone(GameCore::DistrictTypes eDistrict, const GameCore::PlotCoord & kLocation,
    GameCore::Requirements::Results & kResults, bool bIgnoreTechPrereq, bool bIgnoreCivicPrereq,
    bool bIgnoreLocValidation) const {
    bool bResult = true;
    if (GetCity().IsDelayedDeath()) return false;

    const auto & kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
    eDistrict = DistrictTypes(Types::GetIndex(eDistrict));
    const auto * const pDistrictInfo = Definitions::GetDistrictDefinitions().At(uint(eDistrict));
    if (!pDistrictInfo || pDistrictInfo->IsInternalOnly()) {
        kResults.FullFailure = true;
        return false;
    }

    if (pDistrictInfo->IsOnePerCity()) {
        const auto & kCityDistricts = GetCity().GetDistricts();
        if (kCityDistricts.HasDistrict(eDistrict, false, false)) {
            const auto * pkDistrict = kCityDistricts.GetDistrict(eDistrict, false);
            if (pkDistrict) {
                if (kCityDistricts.IsComplete(pkDistrict)) {
                    if (!kLocation.IsValid() || pkDistrict->GetLocation() == kLocation) {
                        bool bFlooded = false;
                        if (pkDistrict->GetLocation().IsValid()) {
                            bFlooded = Map::Terrain::Manager::Get().IsFlooded(
                                Map::GetInstance().GetPlotIndex(pkDistrict->GetLocation()));
                        }
                        if (kCityDistricts.IsPillaged(pkDistrict) && !bFlooded) {
                            const auto & plotUnits = Context::Globals::GetMap()->GetUnits().GetUnits(
                                pkDistrict->GetLocation(), uint(0));
                            for (GameCore::Player::ComponentID unit : plotUnits) {
                                const auto * plotUnit = Unit::CManager::GetUnit(unit);
                                auto & kOwner = Context::Globals::GetPlayer(pkDistrict->GetOwner());
                                if (kOwner.IsAtWarWith(plotUnit->GetOwner())) {
                                    kResults.IsOccupied = true;
                                    return false;
                                }
                            }

                            if (kCityDistricts.IsContaminated(eDistrict)) kResults.LocationIsContaminated = true;
                            kResults.MeetsRequirements = true;
                            return true;
                        }
                    }
                    kResults.FullFailure = true;
                    kResults.AlreadyExists = true;
                    return false;
                } else {
                    if (!kLocation.IsValid() ||
                        GetZoningPlot(eDistrict) == Context::Globals::GetMap()->GetPlotIndex(kLocation)) {
                        kResults.MeetsRequirements = true;
                        return true;
                    }
                    kResults.FullFailure = true;
                    kResults.AlreadyExists = true;
                    return false;
                }
            }
        }
        if (HasBeenPlaced(eDistrict)) return false;
    }

    for (const auto * const & sharedIt : pDistrictInfo->GetMutuallyExclusiveDistrictReference()) {
        if (!sharedIt) continue;
        const auto * pDistrictToCheck = sharedIt->GetMutuallyExclusiveDistrictReference();
        DistrictTypes eExclusiveDistrict = DistrictTypes(pDistrictToCheck->GetCollectionIndex());
        if (GetCity().GetDistricts().HasDistrict(kPlayer.GetDistricts().GetBuildDistrict(eExclusiveDistrict), false, false)) {
            kResults.FullFailure = true;
            return false;
        }
    }

    if (!bIgnoreTechPrereq) {
        if (!kPlayer.GetDistricts().HaveTechToZone(eDistrict, &kResults.NeededTech)) bResult = false;
    }
    if (!bIgnoreCivicPrereq) {
        if (!kPlayer.GetDistricts().HaveCivicToZone(eDistrict, &kResults.NeededCivic)) bResult = false;
    }

    if (pDistrictInfo->IsRequiresPopulation()) {
        int iCurNumDistricts = GetCity().GetDistricts().GetNumDistricts(true, false, true, false, false);
        if (GetCity().GetDistricts().GetNumAllowedDistricts() <= iCurNumDistricts && !HasBeenPlaced(eDistrict)) {
            const int iNeededPopulation = Context::Globals::GetParameters()->DISTRICT_POPULATION_REQUIRED_PER() *
                (iCurNumDistricts + 1);
            if (GetCity().GetPopulation() < iNeededPopulation) {
                kResults.NeededPopulation = iNeededPopulation;
                bResult = false;
            }
        }
    }

    if (!kLocation.IsValid()) {
        if (GetCity().HasCityBuildAI() && !GetCity().GetCityBuildAI().GetBestLocationFor(eDistrict, false)) {
            kResults.FullFailure = true;
            return false;
        }
    } else {
        const auto * pkMap = Context::Globals::GetMap();
        const auto & kImprovementBuilder = pkMap->GetImprovementBuilder();
        const auto & kTerrainBuilder = pkMap->GetTerrainBuilder();
        const auto * pkPlot = pkMap->GetPlot(kLocation);
        const bool canAutomaticallyRemoveFeature =
            kTerrainBuilder.CanCityRemoveFeature(pkPlot, GetCity(), false);
        const bool canAutomaticallyHarvestResource =
            Map::Resource::Manager::CanCityAutoHarvestResource(pkPlot, GetCity(), false);
        // XP2 expects a map plot for an explicit location, even when bypassing validation.
        const bool modifiedValidFeature = GetValidFeatureForDistrict(eDistrict, pkPlot->GetFeatureType());
        if (bIgnoreLocValidation || (pkPlot && kImprovementBuilder.CanHaveDistrict(pkPlot, eDistrict,
                GetCity().GetOwner(), false, canAutomaticallyRemoveFeature,
                canAutomaticallyHarvestResource, modifiedValidFeature, m_pCity.get())))
            return bResult;
        kResults.FullFailure = true;
        return false;
    }
    return bResult;
}

// Linux XP2 RVA 0x28577e0
bool BuildQueue::CanZone(GameCore::DistrictTypes eDistrict, bool bIsExclusionTest,
    const GameCore::PlotCoord & kLocation, GameCore::City::Operations::ResultsType * pkResults) const {
    if (GetCity().IsDelayedDeath()) return false;

    GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
    eDistrict = GameCore::DistrictTypes(GameCore::Types::GetIndex(eDistrict));
    const GameCore::Map::Instance * pkMap = Context::Globals::GetMap();
    const auto pDistrictInfo = Definitions::GetDistrictDefinitions().At(uint(eDistrict));
    if (!pDistrictInfo) return false;

    if (!kPlayer.GetDistricts().HaveTechAndCivicToZone(eDistrict, pkResults)) return false;
    if (!kPlayer.GetDistricts().CanEverZone(eDistrict)) return false;
    if (kPlayer.GetCities().IsCityProductionBanned(eDistrict)) return false;
    if (pDistrictInfo->IsInternalOnly()) return false;

    const GameCore::City::Districts & kCityDistricts = GetCity().GetDistricts();
    const GameCore::District::Instance * pkExistingDistrict =
        kCityDistricts.GetNext(eDistrict, kCityDistricts.GetMatchPillaged(), uint(0));
    bool bIsPillaged = pkExistingDistrict != nullptr;
    if (!bIsPillaged) pkExistingDistrict = kCityDistricts.GetDistrict(eDistrict, false);

    bool bHasDistrict = pkExistingDistrict != nullptr;
    bool bFlooded = false;
    bool bContaminated = false;
    bool bCanalWonderExtensionBeingBuilt = false;
    if (bHasDistrict) {
        bFlooded = Map::Terrain::Manager::Get().IsFlooded(
            Map::GetInstance().GetPlotIndex(pkExistingDistrict->GetLocation()));
        bContaminated = GetCity().GetDistricts().IsContaminated(pkExistingDistrict);
        bCanalWonderExtensionBeingBuilt = Rules::Cities::Get().IsAdjacentToCanalWonder(
            pkExistingDistrict->GetLocation(), false);
    }

    if (pDistrictInfo->GetMaxPerPlayer() > -1.0f) {
        const int iPlayerDistrictCount = kPlayer.GetDistricts().GetNumDistrictsOfType(eDistrict, true, true);
        if (float(iPlayerDistrictCount) >= pDistrictInfo->GetMaxPerPlayer() && !bHasDistrict)
            return false;
    }

    if (pDistrictInfo->IsOnePerCity() && bHasDistrict) {
        const GameCore::District::Instance * pkDistrict = kCityDistricts.GetDistrict(eDistrict, false);
        if (pkDistrict && pkDistrict->IsComplete() && !bIsPillaged) return false;
    }

    const auto & kExclusiveDistricts = pDistrictInfo->GetMutuallyExclusiveDistrictReference();
    for (const auto * const & sharedIt : kExclusiveDistricts) {
        if (sharedIt) {
            const auto * pDistrictToCheck = sharedIt->GetMutuallyExclusiveDistrictReference();
            GameCore::DistrictTypes eExclusiveDistrict =
                GameCore::DistrictTypes(pDistrictToCheck->GetCollectionIndex());
            const GameCore::DistrictTypes eBuildDistrict = kPlayer.GetDistricts().GetBuildDistrict(eExclusiveDistrict);
            if (kCityDistricts.HasDistrict(eBuildDistrict, false, false)) return false;
        }
    }

    if (bCanalWonderExtensionBeingBuilt) return false;
    if (bIsExclusionTest) return true;

    if (bFlooded) {
        if (pkResults) {
            Localization::String szString = Localization::Lookup("LOC_DISTRICT_REPAIR_LOCATION_FLOODED");
            Reporting::AddString(*pkResults, 0x87150719u, szString);
        }
        return false;
    }
    if (bContaminated) {
        if (!pkResults) return false;
        const GameCore::District::Instance * pkRepairDistrict = kCityDistricts.GetDistrict(eDistrict, false);
        if (pkRepairDistrict) {
            Localization::String szString = Localization::Lookup("LOC_DISTRICT_REPAIR_LOCATION_CONTAMINATED");
            const int iFalloutTurns = Game::Fallout::Manager::Get().GetFalloutTurnsRemaining(
                pkRepairDistrict->GetPlot()->GetIndex());
            szString << iFalloutTurns;
            Reporting::AddString(*pkResults, 0x87150719u, szString);
        }
        return false;
    }
    const auto & pCityDistricts = GetCity().GetDistricts();
    if (pCityDistricts.IsOccupiedByEnemy(eDistrict)) {
        if (!pkResults) return false;
        Localization::String szString = Localization::Lookup("LOC_BUILDING_CONSTRUCT_IS_OCCUPIED");
        Reporting::AddString(*pkResults, 0x87150719u, szString);
        return false;
    }

    if (pDistrictInfo->IsRequiresPopulation() && !bIsPillaged) {
        int iDistrictCount = kCityDistricts.GetNumDistricts(true, false, true, false, false);
        if (kCityDistricts.GetNumAllowedDistricts() <= iDistrictCount && !bHasDistrict) {
            if (pkResults) {
                Localization::String szString = Localization::Lookup("LOC_DISTRICT_ZONE_POPULATION_TOO_LOW_SHORT");
                int iNextPopThreshold =
                    (iDistrictCount - GetCity().GetDistricts().GetExtraDistricts()) *
                        Context::Globals::GetParameters()->DISTRICT_POPULATION_REQUIRED_PER() + 1;
                szString << iNextPopThreshold;
                Reporting::AddString(*pkResults, 0x87150719u, szString);
            }
            return false;
        }
    }

    if (!kLocation.IsValid() && !HasBeenPlaced(eDistrict)) {
        const auto & kImprovementBuilder = pkMap->GetImprovementBuilder();
        const auto & kTerrainBuilder = pkMap->GetTerrainBuilder();
        ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>> aTargetPlots;
        ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>> aBlockedPlots;
        ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>> aMountainPlots;
        aTargetPlots.reserve(CityHexspace::GetNumPlots());
        aBlockedPlots.reserve(CityHexspace::GetNumPlots());
        aMountainPlots.reserve(CityHexspace::GetNumPlots());
        for (uint iPlotLoop = 0; iPlotLoop < CityHexspace::GetNumPlots(); ++iPlotLoop) {
            if (iPlotLoop != 0) {
                const auto * pLoopPlot = CityHexspace::GetPlotFromCityIndex(m_pCity.get(), iPlotLoop);
                if (!pLoopPlot) continue;

                bool canAutomaticallyRemoveFeature =
                    kTerrainBuilder.CanCityRemoveFeature(pLoopPlot, GetCity(), false);
                bool canAutomaticallyHarvestResource =
                    Map::Resource::Manager::CanCityAutoHarvestResource(pLoopPlot, GetCity(), false);
                bool modifiedValidFeature = GetValidFeatureForDistrict(eDistrict, pLoopPlot->GetFeatureType());
                if (kImprovementBuilder.CanHaveDistrict(pLoopPlot, eDistrict, GetCity().GetOwner(), false,
                        canAutomaticallyRemoveFeature, canAutomaticallyHarvestResource,
                        modifiedValidFeature, m_pCity.get())) {
                    aTargetPlots.push_back(pLoopPlot->GetIndex());
                } else if (pLoopPlot->GetOwner() == GetCity().GetOwner()) {
                    if (pLoopPlot->IsMountain()) aMountainPlots.push_back(pLoopPlot->GetIndex());
                    if (kImprovementBuilder.CanHaveDistrict(pLoopPlot, eDistrict, GetCity().GetOwner(), true,
                            true, true, modifiedValidFeature, m_pCity.get()))
                        aBlockedPlots.push_back(pLoopPlot->GetIndex());
                }
            }
        }

        if (aMountainPlots.size() > 0 && pkResults)
            pkResults->SetVariant(0x2c755c3au, &aMountainPlots.front(), aMountainPlots.size());
        if (aBlockedPlots.size() > 0 && pkResults)
            pkResults->SetVariant(0xb66e0de5u, &aBlockedPlots.front(), aBlockedPlots.size());
        if (aTargetPlots.size() > 0) {
            if (pkResults) pkResults->SetVariant(0x7341ab55u, &aTargetPlots.front(), aTargetPlots.size());
            return true;
        }
        if (pkResults) {
            Localization::String szString("LOC_DISTRICT_ZONE_NO_SUITABLE_LOCATION");
            Reporting::AddString(*pkResults, 0x87150719u, szString);
        }
        return false;
    }

    if (!kLocation.IsValid()) return true;
    if (bHasDistrict && bIsPillaged && kLocation == pkExistingDistrict->GetLocation()) return true;
    {
        const auto * pkLocationMap = Context::Globals::GetMap();
        const auto & kImprovementBuilder = pkLocationMap->GetImprovementBuilder();
        const auto & kTerrainBuilder = pkLocationMap->GetTerrainBuilder();
        const GameCore::Map::Plot::Instance * pkPlot = pkLocationMap->GetPlot(kLocation);

        bool canAutomaticallyRemoveFeature =
            kTerrainBuilder.CanCityRemoveFeature(pkPlot, GetCity(), false);
        bool canAutomaticallyHarvestResource =
            Map::Resource::Manager::CanCityAutoHarvestResource(pkPlot, GetCity(), false);
        // XP2 reads the feature before checking the placement plot.
        bool modifiedValidFeature = GetValidFeatureForDistrict(eDistrict, pkPlot->GetFeatureType());
        if (!pkPlot || !kImprovementBuilder.CanHaveDistrict(pkPlot, eDistrict,
            GetCity().GetOwner(), false, canAutomaticallyRemoveFeature,
            canAutomaticallyHarvestResource, modifiedValidFeature, m_pCity.get())) return false;
        if (!pkResults) return true;

        GameCore::ImprovementTypes eImprovementToRemove = pkPlot->GetImprovementType();
        GameCore::FeatureTypes eFeatureToRemove = GameCore::FeatureTypes(-1);
        GameCore::ResourceTypes eResourceToHarvest = GameCore::ResourceTypes(-1);
        bool canHaveDistrictWithoutFeatureRemoval = kImprovementBuilder.CanHaveDistrict(pkPlot,
            eDistrict, GetCity().GetOwner(), false, false, canAutomaticallyHarvestResource,
            modifiedValidFeature, m_pCity.get());
        bool canHaveDistrictWithoutHarvestingResource = kImprovementBuilder.CanHaveDistrict(pkPlot,
            eDistrict, GetCity().GetOwner(), false, canAutomaticallyRemoveFeature, false,
            modifiedValidFeature, m_pCity.get());

        if (!canHaveDistrictWithoutFeatureRemoval) {
            eFeatureToRemove = pkPlot->GetFeatureType();
            if (eFeatureToRemove != GameCore::FeatureTypes(-1)) {
                Localization::String szString = Localization::Lookup("LOC_DISTRICT_ZONE_WILL_REMOVE_FEATURE");
                const auto * pFeatureInfo = Definitions::GetFeatureDefinitions().At(uint(eFeatureToRemove));
                szString << pFeatureInfo->GetName();
                Reporting::AddString(*pkResults, 0x65b91e04u, szString);
            }
        }
        if (!canHaveDistrictWithoutHarvestingResource &&
            pkPlot->GetResourceType() != GameCore::ResourceTypes(-1)) {
            eResourceToHarvest = pkPlot->GetResourceType();
            if (eResourceToHarvest != GameCore::ResourceTypes(-1)) {
                Localization::String szString = Localization::Lookup("LOC_DISTRICT_ZONE_WILL_HARVEST_RESOURCE");
                const auto * pResourceInfo = Definitions::GetResourceDefinitions().At(uint(eResourceToHarvest));
                szString << pResourceInfo->GetName();
                Reporting::AddString(*pkResults, 0x65b91e04u, szString);
            }
        }
        if (eImprovementToRemove != GameCore::ImprovementTypes(-1)) {
            Localization::String szString = Localization::Lookup("LOC_DISTRICT_ZONE_WILL_REMOVE_IMPROVEMENT");
            const auto * pImprovementInfo = Definitions::GetImprovementDefinitions().At(uint(eImprovementToRemove));
            szString << pImprovementInfo->GetName();
            Reporting::AddString(*pkResults, 0x65b91e04u, szString);
        }

        int iExtraProductionCost = GetDistrictProductionCost(eDistrict, eFeatureToRemove, eResourceToHarvest) -
            GetDistrictProductionCost(eDistrict, GameCore::FeatureTypes(-1), GameCore::ResourceTypes(-1));
        if (iExtraProductionCost > 0) {
            int iExtraTurns = GetTurnsLeft(eDistrict, eFeatureToRemove, eResourceToHarvest,
                FixedPoint(0), nullptr) - GetTurnsLeft(eDistrict, GameCore::FeatureTypes(-1),
                GameCore::ResourceTypes(-1), FixedPoint(0), nullptr);
            Localization::String szString = Localization::Lookup("LOC_DISTRICT_ZONE_WILL_COST_EXTRA_PRODUCTION");
            szString << iExtraTurns;
            szString << iExtraProductionCost;
            Reporting::AddString(*pkResults, 0x65b91e04u, szString);
        }
    }
    return true;
}

// Linux XP2 RVA 0x2853600
bool BuildQueue::CanAdvance(GameCore::ProjectTypes eProject, bool bIsExclusionTest,
    GameCore::City::Operations::ResultsType * pkResults, bool ignoreResourceRequirements) const {
    if (GetCity().IsDelayedDeath()) return false;

    auto & kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
    const GameCore::Definition::ProjectReference pProjectInfo =
        Definitions::GetProjectDefinitions().At(uint(eProject));
    if (!pProjectInfo) return false;
    if (kPlayer.GetCities().IsCityProductionBanned(eProject)) return false;
    if (pProjectInfo->IsUnlocksFromEffect()) {
        if (!kPlayer.GetSpecialAllowedProject(eProject)) return false;
    }

    const GameCore::Definition::Project_XP1 *const pProjectXP1Info =
        Definitions::GetProject_XP1Definitions().Find(pProjectInfo->GetTypeHash());
    if (pProjectXP1Info) {
        if (pProjectXP1Info->IsUnlocksFromEffect()) {
            if (!kPlayer.GetSpecialAllowedProject(eProject)) return false;
        }
    }
    const GameCore::Definition::Project_XP2 *const pProjectXP2Info =
        Definitions::GetProject_XP2Definitions().Find(pProjectInfo->GetTypeHash());
    if (pProjectXP2Info) {
        if (pProjectXP2Info->IsUnlocksFromEffect()) {
            if (!kPlayer.GetSpecialAllowedProject(eProject)) return false;
        }
        if (pProjectXP2Info->GetMaxSimultaneousInstances().IsValid()) {
            bool bNumActiveValid = true;
            int iNumInstances = 0;
            for (const auto & kCity : kPlayer.GetCities()) {
                if (kCity.GetComponentID() != GetCity().GetComponentID()) {
                    if (kCity.GetBuildQueue().GetCurrentProductionProject() == eProject) ++iNumInstances;
                }
            }
            bNumActiveValid = iNumInstances < pProjectXP2Info->GetMaxSimultaneousInstances().Get();
            if (!bNumActiveValid) return false;
        }
    }

    bool bNumCompletionsValid = true;
    if (pProjectInfo->GetMaxPlayerInstances().IsValid()) {
        int iNumInstances = kPlayer.GetStats().GetNumProjectsAdvanced(eProject);
        for (const auto & kCity : kPlayer.GetCities()) {
            if (kCity.GetComponentID() != GetCity().GetComponentID()) {
                if (kCity.GetBuildQueue().GetCurrentProductionProject() == eProject) ++iNumInstances;
            }
        }
        bNumCompletionsValid = iNumInstances < pProjectInfo->GetMaxPlayerInstances().Get();
    }
    if (!bNumCompletionsValid) return false;

    const auto & kHeroesManager = Game::HeroesManager::Get();
    if (kHeroesManager.IsHeroProject(eProject)) {
        if (!kHeroesManager.CanAdvanceProject(GetCity(), eProject, bIsExclusionTest, pkResults)) return false;
    }

    bool bPrereqProjectsValid = true;
    for (const GameCore::Definition::ProjectPrereq *const pPrereqsInfo :
         pProjectInfo->GetPrereqProjectCollectionReference()) {
        if (pPrereqsInfo) {
            const GameCore::Definition::ProjectReference pPrereqProjectInfo =
                pPrereqsInfo->GetPrereqProjectReference();
            if (pPrereqProjectInfo) {
                const auto ePrereqProject = ProjectTypes(pPrereqProjectInfo->GetCollectionIndex());
                if (kPlayer.GetStats().GetNumProjectsAdvanced(ePrereqProject) <
                    pPrereqsInfo->GetMinimumPlayerInstances()) bPrereqProjectsValid = false;
            }
        }
    }
    if (!bPrereqProjectsValid) return false;

    bool bTechValid = true;
    const GameCore::Definition::Technology *const prereqTech = pProjectInfo->GetPrereqTechReference();
    if (prereqTech) {
        const auto eTech = TechTypes(prereqTech->GetCollectionIndex());
        bTechValid = kPlayer.GetTechs().HasTech(eTech);
    }
    if (!bTechValid) return false;
    bool bCivicValid = true;
    const GameCore::Definition::Civic *const prereqCivic = pProjectInfo->GetPrereqCivicReference();
    if (prereqCivic) {
        const auto eCivic = CivicTypes(prereqCivic->GetCollectionIndex());
        bCivicValid = kPlayer.GetCulture().HasCivic(eCivic);
    }
    if (!bCivicValid) return false;

    bool bDistrictValid = true;
    DistrictTypes ePrereqDistrict = DistrictTypes(-1);
    const GameCore::Definition::District *const prereqDistrict = pProjectInfo->GetPrereqDistrictReference();
    if (prereqDistrict) {
        ePrereqDistrict = DistrictTypes(prereqDistrict->GetCollectionIndex());
        bDistrictValid = false;
        if (GetCity().GetDistricts().HasDistrict(ePrereqDistrict, true, false)) {
            bDistrictValid = true;
        } else {
            const GameCore::Definition::DistrictReplaceReferenceCollection & replacementDistricts =
                prereqDistrict->GetReplacedByCollection();
            for (const GameCore::Definition::DistrictReplace *const & replacementDistrictRef : replacementDistricts) {
                // CollectionPropertyBuilder stores only resolved rows. Their targets can be absent.
                const GameCore::Definition::District *const replacementDistrict =
                    replacementDistrictRef->GetReplacementDistrictReference();
                if (replacementDistrict) {
                    const auto eReplacementDistrict = DistrictTypes(replacementDistrict->GetCollectionIndex());
                    if (kPlayer.GetDistricts().CanEverZone(eReplacementDistrict)) {
                        ePrereqDistrict = eReplacementDistrict;
                        break;
                    }
                }
            }
            if (GetCity().GetDistricts().HasDistrict(ePrereqDistrict, true, false)) {
                bDistrictValid = true;
            }
        }
    }
    if (!bDistrictValid) return false;

    const auto & kCityBuildings = GetCity().GetBuildings();
    bool bConsumeBuildingValid = true;
    for (GameCore::Definition::Project_BuildingCost *const pProjectBuildingCostInfo :
         Definitions::GetProject_BuildingCostDefinitions()) {
        // DefinitionCollectionBuilder indexes each cost row before insertion.
        if (pProjectInfo->GetProjectTypeHash() == pProjectBuildingCostInfo->GetProjectTypeHash() &&
            pProjectBuildingCostInfo->GetConsumedBuildingReference()) {
            bConsumeBuildingValid = false;
            auto eConsumeBuilding = BuildingTypes(
                pProjectBuildingCostInfo->GetConsumedBuildingReference()->GetCollectionIndex());
            if (eConsumeBuilding != BuildingTypes::NO_BUILDING && kCityBuildings.HasBuilding(eConsumeBuilding)) {
                bConsumeBuildingValid = true;
                break;
            }
        }
    }
    if (!bConsumeBuildingValid) return false;

    if (pProjectXP2Info) {
        bool bRequiredBuildingValid = true;
        const GameCore::Definition::Building *const pRequiredBuildingInfo =
            pProjectXP2Info->GetRequiredBuildingReference();
        if (pRequiredBuildingInfo) {
            auto eRequiredBuilding = BuildingTypes(pRequiredBuildingInfo->GetCollectionIndex());
            eRequiredBuilding = kPlayer.GetCities().GetBuildBuilding(eRequiredBuilding);
            bRequiredBuildingValid =
                eRequiredBuilding == BuildingTypes::NO_BUILDING || kCityBuildings.HasBuilding(eRequiredBuilding);
        }
        if (!bRequiredBuildingValid) return false;
    }

    if (pProjectXP2Info) {
        bool bCreateBuildingValid = true;
        if (pProjectXP2Info->GetCreateBuildingReference()) {
            auto eCreateBuilding = BuildingTypes(
                pProjectXP2Info->GetCreateBuildingReference()->GetCollectionIndex());
            auto & kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
            bCreateBuildingValid = !kPlayer.GetCities().IsCityProductionBanned(eCreateBuilding);
        }
        if (!bCreateBuildingValid) return false;
    }

    if (kPlayer.GetMoveCapitalProject() == eProject) {
        if (GetCity().IsCapital()) return false;
        if (GetCity().GetOriginalOwner() != kPlayer.GetID()) return false;
        bool bStillOwnsOriginalCapital = false;
        for (const auto & city : kPlayer.GetCities()) {
            if (city.IsOriginalCapital() && city.GetOriginalOwner() == kPlayer.GetID()) {
                bStillOwnsOriginalCapital = true;
            }
        }
        if (!bStillOwnsOriginalCapital) return false;
    }

    if (pProjectInfo->IsOuterDefenseRepair()) {
        if (GetCity().GetCombat().GetOuterDefenseHitPoints() == 0 ||
            GetCity().GetCombat().GetHighestOuterDefenseDamage() == 0) return false;
        const int iLastDamageTurn = GetCity().GetCombat().GetLastTurnAnyDistrictDamaged();
        if (Context::Globals::GetGame()->GetCurrentGameTurn() < iLastDamageTurn +
            Context::Globals::GetParameters()->COMBAT_HEAL_OUTER_DEFENSES_COOLDOWN()) return false;
    }

    const auto * projectMODEdef = Definitions::GetProject_MODEDefinitions().Find(pProjectInfo->GetTypeHash());
    if (projectMODEdef) {
        if (!Game::Economic::Manager::Get().IsAllowedToUse(GetCity().GetOwner())) return false;
        const auto * requiredResourceDef = Definitions::GetResourceDefinitions().Find(projectMODEdef->GetResourceTypeHash());
        if (requiredResourceDef) {
            if (!Game::Economic::Manager::Get().CityHasResourceCorporation(
                    m_pCity.get(), ResourceTypes(requiredResourceDef->GetCollectionIndex()), false, nullptr))
                return false;
        }
    }
    if (bIsExclusionTest) return true;

    const auto & kCityDistricts = GetCity().GetDistricts();
    if (ePrereqDistrict == DistrictTypes(-1)) {
        if (GetCity().HasDistrict()) ePrereqDistrict = GetCity().GetDistrict().GetType();
    }
    if (kCityDistricts.AreAllPillaged(ePrereqDistrict)) {
        if (!pkResults) return false;
        Localization::String szString = Localization::Lookup("LOC_PROJECT_ADVANCE_LOCATION_PILLAGED");
        Reporting::AddString(*pkResults, 0x87150719u, szString);
        return false;
    }
    if (kCityDistricts.IsContaminated(ePrereqDistrict)) {
        if (!pkResults) return false;
        Localization::String szString = Localization::Lookup("LOC_PROJECT_ADVANCE_LOCATION_CONTAMINATED");
        Reporting::AddString(*pkResults, 0x87150719u, szString);
        return false;
    }

    if (!ignoreResourceRequirements) {
        const GameCore::Definition::Resource *const prereqResource = pProjectInfo->GetPrereqResourceReference();
        if (prereqResource) {
            const auto eResource = ResourceTypes(prereqResource->GetCollectionIndex());
            if (!Map::Resource::Manager::CanAccessResourceForProjectProduction(GetCity(), eResource)) {
                if (!pkResults) return false;
                Localization::String szString = Localization::Lookup("LOC_PROJECT_FAILED_RESOURCE_REQUIREMENT");
                szString << Definitions::GetResourceDefinitions().At(prereqResource->GetCollectionIndex())->GetName();
                Reporting::AddString(*pkResults, 0x87150719u, szString);
                return false;
            }
        }

        const auto & kResourceCosts = Definitions::GetProject_ResourceCostDefinitions();
        for (GameCore::Definition::Project_ResourceCost *const pkResourceCostInfo : kResourceCosts) {
            if (!pkResourceCostInfo || !pkResourceCostInfo->GetProjectReference() ||
                !pkResourceCostInfo->GetResourceReference() ||
                uint(eProject) != pkResourceCostInfo->GetProjectReference()->GetCollectionIndex()) continue;
            const auto eResource = ResourceTypes(pkResourceCostInfo->GetResourceReference()->GetCollectionIndex());
            const auto & kPlayerResources = kPlayer.GetResources();
            int iNumResourcesNeeded = pkResourceCostInfo->GetStartProductionCost();
            iNumResourcesNeeded = Rules::Economic::Get().AdjustForGameSpeed(iNumResourcesNeeded);
            int iAvailableResourceAmount = kPlayerResources.GetResourceAmount(
                eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
            if (iAvailableResourceAmount < iNumResourcesNeeded) {
                if (!pkResults) return false;
                if (iAvailableResourceAmount > 0) {
                    Localization::String szString = Localization::Lookup(
                        "LOC_PROJECT_ADVANCE_REQUIRES_RESOURCE_AMOUNT_PARTIAL");
                    szString << iNumResourcesNeeded - iAvailableResourceAmount;
                    szString << pkResourceCostInfo->GetResourceReference()->GetName();
                    String::Basic resourceIcon("[ICON_");
                    resourceIcon.Append(pkResourceCostInfo->GetResourceReference()->GetTypeName());
                    resourceIcon.AppendLiteral("]");
                    szString << resourceIcon.c_str();
                    Reporting::AddString(*pkResults, 0x87150719u, szString);
                } else {
                    Localization::String szString = Localization::Lookup(
                        "LOC_PROJECT_ADVANCE_REQUIRES_RESOURCE_AMOUNT");
                    szString << iNumResourcesNeeded;
                    szString << pkResourceCostInfo->GetResourceReference()->GetName();
                    String::Basic resourceIcon("[ICON_");
                    resourceIcon.Append(pkResourceCostInfo->GetResourceReference()->GetTypeName());
                    resourceIcon.AppendLiteral("]");
                    szString << resourceIcon.c_str();
                    Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                return false;
            }
        }

        const auto * kRequiredBuilding = pProjectInfo->GetRequiredBuildingReference();
        if (kRequiredBuilding) {
            const auto * pRequiredBuildingInfo = pProjectInfo->GetRequiredBuildingReference();
            if (pRequiredBuildingInfo) {
                auto eRequiredBuilding = BuildingTypes(pRequiredBuildingInfo->GetCollectionIndex());
                eRequiredBuilding = kPlayer.GetCities().GetBuildBuilding(eRequiredBuilding);
                if (eRequiredBuilding != BuildingTypes(-1)) {
                    const GameCore::Definition::Building *const pRequiredBuilding =
                        Definitions::GetBuildingDefinitions().At(uint(eRequiredBuilding));
                    if (!kCityBuildings.HasBuilding(eRequiredBuilding)) {
                        if (!pRequiredBuilding || !pkResults) return false;
                        Localization::String szString = Localization::Lookup("LOC_PROJECT_FAILED_RESOURCE_REQUIREMENT");
                        szString << pRequiredBuilding->GetName();
                        Reporting::AddString(*pkResults, 0x87150719u, szString);
                        return false;
                    }
                    if (kCityBuildings.IsPillaged(eRequiredBuilding)) {
                        if (!pRequiredBuilding || !pkResults) return false;
                        Localization::String szString = Localization::Lookup("LOC_PROJECT_FAILED_PREREQ_PILLAGED");
                        szString << pRequiredBuilding->GetName();
                        Reporting::AddString(*pkResults, 0x87150719u, szString);
                        return false;
                    }
                }
            }
        }
    }

    if (projectMODEdef && Game::Economic::Manager::Get().IsAllowedToUse(GetCity().GetOwner())) {
        const auto * requiredResourceDef = Definitions::GetResourceDefinitions().Find(projectMODEdef->GetResourceTypeHash());
        if (requiredResourceDef) {
            if (!Game::Economic::Manager::Get().CanCreateNewProduct(GetCity().GetOwner(),
                    ResourceTypes(requiredResourceDef->GetCollectionIndex()))) {
                if (!pkResults) return false;
                Localization::String szString = Localization::Lookup("LOC_PROJECT_FAILURE_MAX_PRODUCTS_REACHED");
                Reporting::AddString(*pkResults, 0x87150719u, szString);
                return false;
            }
            if (!Game::Economic::Manager::Get().HasAvailableBuildingForProduct(GetCity().GetOwner())) {
                if (!pkResults) return false;
                Localization::String szString = Localization::Lookup("LOC_PROJECT_FAILURE_NO_BUILDING_FOR_PRODUCT");
                Reporting::AddString(*pkResults, 0x87150719u, szString);
                return false;
            }
            if (!Game::Economic::Manager::Get().CityHasResourceCorporation(m_pCity.get(),
                    ResourceTypes(requiredResourceDef->GetCollectionIndex()), true, pkResults)) return false;
        }
    }

    return true;
}

// Linux XP2 RVA 0x2858620
bool BuildQueue::HasProductionProgress(GameCore::UnitTypes eUnit) const {
    if (uint(eUnit) >= m_axUnitProgress.size()) return false;
    return m_axUnitProgress[int(eUnit)] > FixedPoint(0);
}

// Linux XP2 RVA 0x2855db0
bool BuildQueue::HasProductionProgress(GameCore::BuildingTypes eBuilding) const {
    if (uint(eBuilding) >= m_axBuildingProgress.size()) return false;
    return m_axBuildingProgress[int(eBuilding)] > FixedPoint(0);
}

// Linux XP2 RVA 0x2858670
bool BuildQueue::HasProductionProgress(GameCore::DistrictTypes eDistrict) const {
    if (uint(eDistrict) >= m_axDistrictProgress.size()) return false;
    return m_axDistrictProgress[int(eDistrict)] > FixedPoint(0);
}

// Linux XP2 RVA 0x28586c0
bool BuildQueue::HasProductionProgress(GameCore::ProjectTypes eProject) const {
    if (uint(eProject) >= m_axProjectProgress.size()) return false;
    return m_axProjectProgress[int(eProject)] > FixedPoint(0);
}

// Linux XP2 RVA 0x28570f0
bool BuildQueue::HasBeenPlaced(GameCore::BuildingTypes eBuilding) const {
    if (static_cast<uint>(eBuilding) >= m_aiConstructionPlot.size()) return false;
    return m_aiConstructionPlot[int(eBuilding)] >= 0;
}

// Linux XP2 RVA 0x2857740
bool BuildQueue::HasBeenPlaced(GameCore::DistrictTypes eDistrict) const {
    if (static_cast<uint>(eDistrict) >= m_aiZoningPlot.size()) return false;
    return m_aiZoningPlot[int(eDistrict)] >= 0;
}

// Linux XP2 RVA 0x2858710
void BuildQueue::SetConstructionPlot(GameCore::BuildingTypes eBuilding, int plotID) {
    if (static_cast<uint>(eBuilding) < m_aiConstructionPlot.size())
        m_aiConstructionPlot[int(eBuilding)] = static_cast<short>(plotID);
}

// Linux XP2 RVA 0x2855900
int BuildQueue::GetConstructionPlot(GameCore::BuildingTypes eBuilding) const {
    if (static_cast<uint>(eBuilding) >= m_aiConstructionPlot.size()) return -1;
    return m_aiConstructionPlot[int(eBuilding)];
}

// Linux XP2 RVA 0x28525f0
bool BuildQueue::IsConstructionPlotRiver(GameCore::BuildingTypes eBuilding) const {
    if (uint(eBuilding) >= m_aiConstructionPlot.size()) return false;
    const auto* plot = Context::Globals::GetMap()->GetPlot(m_aiConstructionPlot[int(eBuilding)]);
    return plot && plot->IsRiver();
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2852660
GameCore::FixedPoint GameCore::City::BuildQueue::IsConstructionPlotValidAdjacentNaturalWonder(
    GameCore::BuildingTypes eBuilding) const {
    if (static_cast<uint>(eBuilding) >= m_aiConstructionPlot.size()) return FixedPoint(0);

    FixedPoint iReturn(1);
    const auto* pMap = GameCore::Context::Globals::GetMap();
    if (pMap) {
        const auto* pkPlot = GameCore::Context::Globals::GetMap()->GetPlot(m_aiConstructionPlot[int(eBuilding)]);
        if (pkPlot) {
            // Linux XP2 RVA 0x285e5e0
            auto checkNeighborFcn = [&iReturn, factors = m_axWonderAdjacentNaturalWonderProductionModifier](
                const GameCore::Map::Plot::Instance * pNeighbor) {
                if (pNeighbor->GetFeatureType() != GameCore::FeatureTypes::NO_FEATURE) {
                    const auto feature = pNeighbor->GetFeatureType();
                    const auto& multiplier = factors[int(feature)];
                    if (multiplier > FixedPoint(1)) iReturn *= factors[int(feature)];
                }
            };
            pMap->IterateNeighbors(pkPlot, 1, decltype(checkNeighborFcn){checkNeighborFcn});
        }
    }
    return iReturn;
}

namespace GameCore::City {

// Linux XP2 RVA 0x28587e0
void BuildQueue::SetZoningPlot(GameCore::DistrictTypes eDistrict, int plotID) {
    if (static_cast<uint>(eDistrict) < m_aiZoningPlot.size())
        m_aiZoningPlot[int(eDistrict)] = static_cast<short>(plotID);
}

// Linux XP2 RVA 0x2855940
int BuildQueue::GetZoningPlot(GameCore::DistrictTypes eDistrict) const {
    if (static_cast<uint>(eDistrict) >= m_aiZoningPlot.size()) return -1;
    return m_aiZoningPlot[int(eDistrict)];
}

// Linux XP2 RVA 0x28532c0
bool BuildQueue::IsZoningPlotRiver(GameCore::DistrictTypes eDistrict) const {
    if (uint(eDistrict) >= m_aiZoningPlot.size()) return false;
    const auto* plot = Context::Globals::GetMap()->GetPlot(m_aiZoningPlot[int(eDistrict)]);
    return plot && plot->IsRiver();
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2853330
GameCore::FixedPoint GameCore::City::BuildQueue::IsZoningPlotValidAdjacentNaturalWonder(
    GameCore::DistrictTypes eDistrict) const {
    if (static_cast<uint>(eDistrict) >= m_aiZoningPlot.size()) return FixedPoint(0);

    FixedPoint iReturn(1);
    const auto* pMap = GameCore::Context::Globals::GetMap();
    if (pMap) {
        const auto* pkPlot = GameCore::Context::Globals::GetMap()->GetPlot(m_aiZoningPlot[int(eDistrict)]);
        if (pkPlot) {
            // Linux XP2 RVA 0x285e7d0
            auto checkNeighborFcn = [&iReturn, factors = m_axDistrictAdjacentNaturalWonderProductionModifier](
                const GameCore::Map::Plot::Instance * pNeighbor) {
                if (pNeighbor->GetFeatureType() != GameCore::FeatureTypes::NO_FEATURE) {
                    const auto feature = pNeighbor->GetFeatureType();
                    const auto& multiplier = factors[int(feature)];
                    if (multiplier > FixedPoint(1)) iReturn *= factors[int(feature)];
                }
            };
            pMap->IterateNeighbors(pkPlot, 1, decltype(checkNeighborFcn){checkNeighborFcn});
        }
    }
    return iReturn;
}

namespace GameCore::City {

// Linux XP2 RVA 0x28588b0
void BuildQueue::ChangeExtraUnitCopy(GameCore::UnitTypes eUnit, int iChange) {
    if (static_cast<uint>(eUnit) < m_aiExtraUnitCopy.size())
        m_aiExtraUnitCopy[int(eUnit)] += iChange;
}

// Linux XP2 RVA 0x28588f0
void BuildQueue::ChangeExtraUnitCopyTag(std::string sTag, int iChange) {
    const auto& units = Definitions::GetUnitDefinitions();
    for (auto unitIt = units.begin(); unitIt != units.end(); ++unitIt) {
        const char* typeName = (*unitIt)->GetTypeName();
        const int collectionIndex = (*unitIt)->GetCollectionIndex();
        if (Context::Globals::GetTags()->HasTag(typeName, sTag)) {
            m_aiExtraUnitCopy[collectionIndex] += iChange;
        }
    }
}

// Linux XP2 RVA 0x2858990
int BuildQueue::GetExtraUnitCopy(GameCore::UnitTypes eUnit) const {
    if (uint(eUnit) >= m_aiExtraUnitCopy.size()) return 0;
    const Player::Instance & kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
    return kPlayer.GetUnits().GetExtraUnitCopy(eUnit) + m_aiExtraUnitCopy[int(eUnit)];
}

// Linux XP2 RVA 0x284f800
int BuildQueue::GetCurrentBuildProgressRequired() const {
#ifndef _MSC_VER
    Context::Globals::GetPlayer(GetCity().GetOwner());
#endif
    const auto * pFront = Front();
    if (pFront) {
        if (pFront->eDirective == OrderTypes::ORDER_TRAIN) {
            const auto eFormationType = pFront->GetMilitaryFormationType();
            return GetUnitProductionCost(pFront->GetUnitType(), eFormationType);
        } else if (pFront->eDirective == OrderTypes::ORDER_CONSTRUCT) {
            return GetBuildingProductionCost(pFront->GetBuildingType(), FeatureTypes(-1), ResourceTypes(-1));
        } else if (pFront->eDirective == OrderTypes::ORDER_ZONE) {
            return GetDistrictProductionCost(pFront->GetDistrictType(), FeatureTypes(-1), ResourceTypes(-1));
        } else if (pFront->eDirective == OrderTypes::ORDER_ADVANCE) {
            return GetProjectProductionCost(pFront->GetProjectType());
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2850eb0
bool BuildQueue::CheckIfBuildFinished(GameCore::City::BuildQueue::BuildProgressStatus & kCompletetionStatus) {
    const auto* node = Front();
    if (!node) return false;
    if (node->eDirective == OrderTypes::ORDER_TRAIN) {
        return CheckIfUnitFinished(node, kCompletetionStatus);
    } else if (node->eDirective == OrderTypes::ORDER_CONSTRUCT) {
        return CheckIfBuildingFinished(node, kCompletetionStatus);
    } else if (node->eDirective == OrderTypes::ORDER_ZONE) {
        return CheckIfDistrictFinished(node, kCompletetionStatus);
    } else if (node->eDirective == OrderTypes::ORDER_ADVANCE) {
        return CheckIfProjectFinished(node, kCompletetionStatus);
    }
    return false;
}

// Linux XP2 RVA 0x2858a00
bool BuildQueue::CheckIfUnitFinished(const GameCore::City::BuildQueueNode * pFront,
    GameCore::City::BuildQueue::BuildProgressStatus & kCompletetionStatus) {
    kCompletetionStatus.bIsComplete = false;
    if (pFront->eDirective == OrderTypes::ORDER_TRAIN) {
        const int iProgressRequired = GetCurrentBuildProgressRequired();
        kCompletetionStatus.iRequiredProgress = iProgressRequired;
        auto& kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
        const auto eUnitType = pFront->GetUnitType();
        const GameCore::Definition::UnitReference pUnitInfo =
            Definitions::GetUnitDefinitions().At(uint(eUnitType));
        if (pUnitInfo) {
            kCompletetionStatus.xCurrentProgress = m_axUnitProgress[int(eUnitType)];
            if (kCompletetionStatus.xCurrentProgress >= FixedPoint(iProgressRequired)) {
                auto eMilitaryFormation = pFront->GetMilitaryFormationType();
                if (eMilitaryFormation == MilitaryFormationTypes(-1))
                    eMilitaryFormation = MilitaryFormationTypes(0);

                for (int iI = 0; iI < GetExtraUnitCopy(eUnitType) + 1; ++iI) {
                    if (pUnitInfo->GetFormationClass() &&
                        Definition::Utility::NameToFormationClassType(pUnitInfo->GetFormationClassHash()) !=
                            FormationClassTypes::FORMATION_CLASS_CIVILIAN) {
                        const auto& kYieldTypes = Definitions::GetYieldDefinitions();
                        for (const auto* pYieldDef : kYieldTypes) {
                            const auto eYield = YieldTypes(pYieldDef->GetCollectionIndex());
                            if (EditCity().GetYieldPerUnitComplete(eYield) > 0) {
                                const FixedPoint xCost(
                                    Rules::Economic::Get().AdjustForGameSpeed(pUnitInfo->GetCost()));
                                const FixedPoint xAmount = xCost.ScaleByPercentage(
                                    FixedPoint(EditCity().GetYieldPerUnitComplete(eYield)), nullptr);
                                kPlayer.GrantYield(eYield, xAmount);
                            }
                        }
                    }

                    auto* pUnit = Manager::CreateUnit(m_pCity.edit(), eUnitType, GetCity().GetLocation(),
                        eMilitaryFormation, false);
                    if (m_pCity.get() && pUnit) {
                        Context::Globals::GetGame()->GetSignals().OnUnitCreatedInCity.Dispatch(pUnit, m_pCity.get());
                        kPlayer.GetSignals().OnUnitCreatedInCity.Dispatch(pUnit, GetCity().GetID());
                    }
                }

                if (pUnitInfo->GetPopulationCost().IsValid() && GetCity().GetSettlerConsumePop()) {
                    const int iPopulationToRemove = pUnitInfo->GetPopulationCost().Get() < GetCity().GetPopulation() - 1
                        ? pUnitInfo->GetPopulationCost().Get()
                        : GetCity().GetPopulation() - 1;
                    EditCity().ChangePopulation(-iPopulationToRemove);
                }

                const int iChange = GetCity().GetPopulationUnitCreated(eUnitType);
                if (GetCity().GetPopulation() + iChange > 1) EditCity().ChangePopulation(iChange);

                JustPopFront();
                m_axUnitProgress[int(eUnitType)] = 0;
                m_uiPreviousProductionTypeHash = pUnitInfo->GetTypeHash();
                Reporting::Event::Send(0x3182bc8e, GetCity().GetComponentID(), 0,
                    int(eUnitType), int(eMilitaryFormation));
                kCompletetionStatus.bIsComplete = true;
            }
        }
    }
    return kCompletetionStatus.bIsComplete;
}

// Linux XP2 RVA 0x2858e80
bool BuildQueue::CheckIfBuildingFinished(const GameCore::City::BuildQueueNode * pFront,
    GameCore::City::BuildQueue::BuildProgressStatus & kCompletetionStatus) {
    kCompletetionStatus.bIsComplete = false;
    if (pFront->eDirective == OrderTypes::ORDER_CONSTRUCT) {
        const int iProgressRequired = GetCurrentBuildProgressRequired();
        kCompletetionStatus.iRequiredProgress = iProgressRequired;
        Context::Globals::GetPlayer(GetCity().GetOwner());
        const auto eBuilding = pFront->GetBuildingType();
        const auto* pBuildingInfo = Definitions::GetBuildingDefinitions().At(uint(eBuilding));
        if (pBuildingInfo) {
            kCompletetionStatus.xCurrentProgress = m_axBuildingProgress[int(eBuilding)];
            if (kCompletetionStatus.xCurrentProgress >= FixedPoint(iProgressRequired)) {
                JustPopFront();
                m_uiPreviousProductionTypeHash = pBuildingInfo->GetTypeHash();
                auto& kBuildings = EditCity().EditBuildings();
                if (kBuildings.IsPillaged(eBuilding)) {
                    kBuildings.SetPillaged(eBuilding, false, false, PlayerTypes(-1));
                    SetConstructionPlot(eBuilding, -1);
                    kBuildings.SetEraCreatedToGameEra(eBuilding);
                } else {
                    const int iConstructionPlotIndex = GetConstructionPlot(eBuilding);
                    if (iConstructionPlotIndex != -1) {
                        const auto kLocation = Map::GetInstance().GetPlotXY(iConstructionPlotIndex);
                        PostCreateBuilding(*pBuildingInfo, kLocation);
                    }
                }
                m_axBuildingProgress[int(eBuilding)] = 0;
                kCompletetionStatus.bIsComplete = true;
            }
        }
    }
    return kCompletetionStatus.bIsComplete;
}

// Linux XP2 RVA 0x2859020
bool BuildQueue::CheckIfDistrictFinished(const GameCore::City::BuildQueueNode * pFront,
    GameCore::City::BuildQueue::BuildProgressStatus & kCompletetionStatus) {
    kCompletetionStatus.bIsComplete = false;
    if (pFront->eDirective == OrderTypes::ORDER_ZONE) {
        int iProgressRequired = GetCurrentBuildProgressRequired();
        kCompletetionStatus.iRequiredProgress = iProgressRequired;
        auto& kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
        GameCore::DistrictTypes eDistrict = pFront->GetDistrictType();
        const auto* const pDistrictInfo = Definitions::GetDistrictDefinitions().At(uint(eDistrict));
        if (pDistrictInfo) {
            kCompletetionStatus.xCurrentProgress = m_axDistrictProgress[int(eDistrict)];
            if (kCompletetionStatus.xCurrentProgress >= FixedPoint(iProgressRequired)) {
                auto& kDistricts = EditCity().EditDistricts();
                auto* pkExistingDistrict = kDistricts.EditNext(eDistrict, kDistricts.GetMatchPillaged(), 0);
                if (pkExistingDistrict) {
                    kDistricts.SetPillaged(pkExistingDistrict, false, PlayerTypes(-1), CityTransferTypes(-1));
                    JustPopFront();
                    m_uiPreviousProductionTypeHash = pDistrictInfo->GetTypeHash();
                    Reporting::Event::Send(0x3182bc8e, GetCity().GetComponentID(),
                        2, int(eDistrict));
                } else {
                    const auto* pkMap = Context::Globals::GetMap();
                    int iZoningPlot = GetZoningPlot(eDistrict);
                    PostCreateDistrict(*pDistrictInfo, pkMap->GetPlotXY(iZoningPlot), true);
                    JustPopFront();
                    m_uiPreviousProductionTypeHash = pDistrictInfo->GetTypeHash();
                    Reporting::Event::Send(0x3182bc8e, GetCity().GetComponentID(),
                        2, int(eDistrict));

                    GameCore::UnitTypes eUnit = kPlayer.GetDistricts().GetDistrictCreationUnit(eDistrict);
                    if (eUnit != UnitTypes::NO_UNIT) {
                        const auto* const pUnitInfo = Definitions::GetUnitDefinitions().At(uint(eUnit));
                        if (!pUnitInfo->GetReligiousStrength() ||
                            GetCity().GetReligion().GetMajorityReligion() != ReligionTypes::NO_RELIGION) {
                            Manager::CreateUnit(&EditCity(), eUnit, GetCity().GetLocation(),
                                MilitaryFormationTypes::STANDARD_MILITARY_FORMATION, true);
                        }
                    }

                    auto&& v_ = Definitions::GetDistrict_XP2Definitions();
                    const auto* pDistrictXP2Info = v_.Find(
                        pDistrictInfo->GetDistrictTypeHash());
                    if (pDistrictXP2Info && pDistrictXP2Info->IsOnePerRiver()) {
                        GameCore::NamedRiverTypes eRiver =
                            Map::River::Manager::Edit().GetRiverForFloodplain(iZoningPlot);
                        Manager::RemoveOnePerRiverDistrictFromCities(
                            eDistrict, eRiver, GetCity().GetComponentID());
                    }
                    if (!pDistrictInfo->IsOnePerCity()) SetZoningPlot(eDistrict, -1);
                }
                kCompletetionStatus.bIsComplete = true;
            }
        }
    }
    return kCompletetionStatus.bIsComplete;
}

// Linux XP2 RVA 0x2859360
bool BuildQueue::CheckIfProjectFinished(const GameCore::City::BuildQueueNode * pFront,
    GameCore::City::BuildQueue::BuildProgressStatus & kCompletetionStatus) {
    kCompletetionStatus.bIsComplete = false;
    if (pFront->eDirective == OrderTypes::ORDER_ADVANCE) {
        const int iProgressRequired = GetCurrentBuildProgressRequired();
        kCompletetionStatus.iRequiredProgress = iProgressRequired;
        const auto& kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
        const auto eProject = pFront->GetProjectType();
        const auto* pProjectInfo = Definitions::GetProjectDefinitions().At(uint(eProject));
        if (pProjectInfo) {
            kCompletetionStatus.xCurrentProgress = m_axProjectProgress[int(eProject)];
            kCompletetionStatus.bIsComplete = m_axProjectProgress[int(eProject)] >= FixedPoint(iProgressRequired);
            if (pProjectInfo->IsOuterDefenseRepair()) {
                kCompletetionStatus.bIsComplete = false;
                const FixedPoint xRepairAmount = m_axProjectProgress[int(eProject)] * FixedPoint(
                    Context::Globals::GetParameters()->COMBAT_HEAL_CITY_OUTER_DEFENSES());
                m_axProjectProgress[int(eProject)] = 0;
                kCompletetionStatus.bIsComplete = EditCity().EditCombat().ApplyOuterDefenseHealing(xRepairAmount);
            }

            if (kCompletetionStatus.bIsComplete) {
                if (kPlayer.GetMoveCapitalProject() == eProject)
                    Manager::MoveCapital(kPlayer.GetID(), &EditCity());
                m_axProjectProgress[int(eProject)] = 0;
                JustPopFront();
                m_uiPreviousProductionTypeHash = pProjectInfo->GetTypeHash();
#ifdef _MSC_VER
                PostCreateProject(*pProjectInfo, true);
#else
                PostCreateProject(*pProjectInfo, false);
#endif
            }
        }
    }
    return kCompletetionStatus.bIsComplete;
}

// Linux XP2 RVA 0x284f6e0
void BuildQueue::CheckProduction() {
    if (GetCity().IsDelayedDeath() || Front()) return;
    Reporting::Notification::Send(GetCity().GetOwner(), 0x40fb81ed, GetCity().GetComponentID());
}

// Linux XP2 RVA 0x285a170
void BuildQueue::CheckActiveProduction() {
    if (GetCity().IsDelayedDeath()) return;
    DoNewFrontCheck();
    CheckProduction();
}

// Linux XP2 RVA 0x285a1a0
void BuildQueue::RemoveReservedResources(GameCore::City::BuildQueueNode * pFront) {
    if (!pFront) return;
    if (!Context::Globals::GetPlayer(GetCity().GetOwner()).IsMajor()) return;

    UnitTypes eUnitType = pFront->GetUnitType();
    if (UnitTypes::NO_UNIT != eUnitType && !HasProductionProgress(eUnitType)) {
        GameCore::Definition::UnitReference pUnitInfo =
            Definitions::GetUnitDefinitions().At(uint(eUnitType));
        if (pUnitInfo) {
            const auto* pResourceInfo = pUnitInfo->GetStrategicResourceReference();
            if (pResourceInfo) {
                const auto eFormation = pFront->GetMilitaryFormationType();
                const auto eResource = ResourceTypes(pResourceInfo->GetCollectionIndex());
                int iResourceCost = GetUnitResourceCost(eUnitType, eFormation);
                auto& kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
                auto& kPlayerResources = kPlayer.EditResources();
                kPlayerResources.ChangeReservedResourceAmount(eResource, -iResourceCost);
            }
        }
    }

    BuildingTypes eBuildingType = pFront->GetBuildingType();
    if (eBuildingType != BuildingTypes::NO_BUILDING && !HasProductionProgress(eBuildingType)) {
        for (const auto* pResourceCostInfo : Definitions::GetBuilding_ResourceCostDefinitions()) {
            if (!pResourceCostInfo || !pResourceCostInfo->GetBuildingReference() ||
                !pResourceCostInfo->GetResourceReference()) continue;
            if (uint(eBuildingType) != pResourceCostInfo->GetBuildingReference()->GetCollectionIndex()) continue;

            const auto eResourceType = ResourceTypes(pResourceCostInfo->GetResourceReference()->GetCollectionIndex());
            auto& kPlayerResources = Context::Globals::GetPlayer(GetCity().GetOwner()).EditResources();
            kPlayerResources.ChangeReservedResourceAmount(eResourceType,
                -pResourceCostInfo->GetStartProductionCost());
        }
    }

    ProjectTypes eProjectType = pFront->GetProjectType();
    if (eProjectType != ProjectTypes::NO_PROJECT && !HasProductionProgress(eProjectType)) {
        for (const auto* pResourceCostInfo : Definitions::GetProject_ResourceCostDefinitions()) {
            if (!pResourceCostInfo || !pResourceCostInfo->GetProjectReference() ||
                !pResourceCostInfo->GetResourceReference()) continue;
            if (uint(eProjectType) != pResourceCostInfo->GetProjectReference()->GetCollectionIndex()) continue;

            const auto eResourceType = ResourceTypes(pResourceCostInfo->GetResourceReference()->GetCollectionIndex());
            auto& kPlayerResources = Context::Globals::GetPlayer(GetCity().GetOwner()).EditResources();
            int iAmount = Rules::Economic::Get().AdjustForGameSpeed(
                pResourceCostInfo->GetStartProductionCost());
            kPlayerResources.ChangeReservedResourceAmount(eResourceType, -iAmount);
        }
    }
}

// Linux XP2 RVA 0x285a4b0
int BuildQueue::NumEntries(GameCore::UnitTypes eUnit) const {
    const auto index = Types::GetIndex(eUnit);
    if (GetSize() == 0) return 0;
    uint i = 0;
    int count = 0;
    do {
        const auto* node = GetAt(i);
        if (node->eDirective == OrderTypes::ORDER_TRAIN && node->GetUnitType() == index) ++count;
        ++i;
    } while (i < GetSize());
    return count;
}

// Linux XP2 RVA 0x285a530
int BuildQueue::NumEntries(GameCore::BuildingTypes eBuilding) const {
    const auto index = Types::GetIndex(eBuilding);
    uint i = 0;
    int count = 0;
    while (i < GetSize()) {
        const auto* node = GetAt(i);
        if (node->eDirective == OrderTypes::ORDER_CONSTRUCT && node->GetBuildingType() == index) ++count;
        ++i;
    }
    return count;
}

// Linux XP2 RVA 0x285a5b0
int BuildQueue::NumEntries(GameCore::DistrictTypes eDistrict) const {
    const auto index = Types::GetIndex(eDistrict);
    if (GetSize() == 0) return 0;
    uint i = 0;
    int count = 0;
    do {
        const auto* node = GetAt(i);
        if (node->eDirective == OrderTypes::ORDER_ZONE && node->GetDistrictType() == index) ++count;
        ++i;
    } while (i < GetSize());
    return count;
}

// Linux XP2 RVA 0x285a630
int BuildQueue::NumEntries(GameCore::ProjectTypes eProject) const {
    const auto index = Types::GetIndex(eProject);
    if (GetSize() == 0) return 0;
    uint i = 0;
    int count = 0;
    do {
        const auto* node = GetAt(i);
        if (node->eDirective == OrderTypes::ORDER_ADVANCE && node->GetProjectType() == index) ++count;
        ++i;
    } while (i < GetSize());
    return count;
}

// Linux XP2 RVA 0x285a6b0
int BuildQueue::NumEntries(GameCore::HashID eProductionHash) const {
    if (!eProductionHash.IsHash()) return 0;
    if (const auto* def = Definitions::GetBuildingDefinitions().Find(eProductionHash))
        return NumEntries(BuildingTypes(def->GetCollectionIndex()));
    if (const auto* def = Definitions::GetUnitDefinitions().Find(eProductionHash))
        return NumEntries(UnitTypes(def->GetCollectionIndex()));
    if (const auto* def = Definitions::GetDistrictDefinitions().Find(eProductionHash))
        return NumEntries(DistrictTypes(def->GetCollectionIndex()));
    if (const auto* def = Definitions::GetProjectDefinitions().Find(eProductionHash))
        return NumEntries(ProjectTypes(def->GetCollectionIndex()));
    return 0;
}

// Linux XP2 RVA 0x284ddd0
void BuildQueue::CopyFromOperationNode(GameCore::City::BuildQueueNode & kDestNode, const GameCore::City::Operations::Operation & kSourceNode) {
    const auto* params = Operations::Build::GetParameters(kSourceNode);
    kDestNode.eDirective = OrderTypes(kSourceNode.eDirective);
    kDestNode.eUnitType = params->eUnitType;
    kDestNode.eBuildingType = params->eBuildingType;
    kDestNode.eDistrictType = params->eDistrictType;
    kDestNode.eProjectType = params->eProjectType;
    kDestNode.eMilitaryFormationType = params->eMilitaryFormationType;
    kDestNode.uiModifiers = params->uiModifiers;
    kDestNode.kLocation = params->kLocation;
}

// Linux XP2 RVA 0x285a7c0
bool BuildQueue::Add(const GameCore::City::Operations::Operation & kNode,
    GameCore::City::Operations::Request::InsertMode eMode,
    int iDestinationLocation, int iSourceLocation) {
    using InsertMode = GameCore::City::Operations::Request::InsertMode;

    if (eMode == InsertMode::POP_FRONT || eMode == InsertMode::POP_BACK || eMode == InsertMode::REMOVE_AT) {
        Remove(eMode, iDestinationLocation);
        return true;
    }
    if (eMode == InsertMode::EXCLUSIVE) Clear();

    GameCore::City::BuildQueueNode kNewNode;
    CopyFromOperationNode(kNewNode, kNode);
    bool bIsFirst = IsEmpty();
    if (bIsFirst) m_uiPreviousProductionTypeHash = 0;

    if (eMode == InsertMode::INSERT_AT) {
        iDestinationLocation = iDestinationLocation < int(GetSize()) ? iDestinationLocation : int(GetSize());
        iDestinationLocation = iDestinationLocation < 0 ? 0 : iDestinationLocation;
        if (iDestinationLocation == 0) eMode = InsertMode::PREPEND;
        else if (iDestinationLocation == int(GetSize())) eMode = InsertMode::APPEND;
        else InsertAt(uint(iDestinationLocation), kNewNode);
    } else if (eMode == InsertMode::REPLACE_AT) {
        iDestinationLocation = iDestinationLocation < int(GetSize()) ? iDestinationLocation : int(GetSize());
        iDestinationLocation = iDestinationLocation < 0 ? 0 : iDestinationLocation;
        if (iDestinationLocation >= int(GetSize())) eMode = InsertMode::APPEND;
    }

    if (eMode == InsertMode::EXCLUSIVE || eMode == InsertMode::APPEND) {
        iDestinationLocation = int(GetQueue().GetSize());
        GetQueue().PushBack(kNewNode);
    } else if (eMode == InsertMode::PREPEND) {
        bIsFirst = true;
        GetQueue().PushFront(kNewNode);
    } else if (eMode == InsertMode::SWAP) {
        if (iSourceLocation != iDestinationLocation && uint(iSourceLocation) < GetSize() &&
            uint(iDestinationLocation) < GetSize()) {
            bIsFirst = iDestinationLocation == 0 || iSourceLocation == 0;
            if (bIsFirst) OnRemoveFrontEntry();
            GetQueue().Swap(uint(iSourceLocation), uint(iDestinationLocation));
        } else {
            return false;
        }
    } else if (eMode == InsertMode::MOVE_TO) {
        if (iSourceLocation != iDestinationLocation && uint(iSourceLocation) < GetSize() &&
            uint(iDestinationLocation) < GetSize()) {
            bIsFirst = iDestinationLocation == 0 || iSourceLocation == 0;
            if (bIsFirst) OnRemoveFrontEntry();
            GetQueue().Move(uint(iSourceLocation), uint(iDestinationLocation));
        } else {
            return false;
        }
    } else if (eMode == InsertMode::REPLACE_AT) {
        if (uint(iDestinationLocation) < GetSize()) {
            bIsFirst = iDestinationLocation == 0;
            if (bIsFirst) OnRemoveFrontEntry();
            GetQueue().RemoveAt(uint(iDestinationLocation));
            InsertAt(uint(iDestinationLocation), kNewNode);
        } else {
            return false;
        }
    }

    if (bIsFirst) {
        m_bRequiresFrontCheck = true;
        const bool bReturnValue = DoNewFrontCheck();
        return bReturnValue;
    } else {
        Reporting::Event::Send(0x92492f56, GetCity().GetComponentID(),
            0xd3a03c77, iDestinationLocation);
    }
    return true;
}

// Linux XP2 RVA 0x285aad0
void BuildQueue::Remove(GameCore::City::Operations::Request::InsertMode eMode, int iRemoveLocation) {
    if (!GetSize()) return;

    if (1 == GetSize()) {
        RemoveAll();
    } else {
        using NodeQueue = GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>;
        auto& nodeQueue = static_cast<NodeQueue&>(*this);
        if (eMode == GameCore::City::Operations::Request::POP_BACK) {
            iRemoveLocation = int(GetQueue().GetSize());
            nodeQueue.PopBack();
        } else if (eMode == GameCore::City::Operations::Request::POP_FRONT) {
            iRemoveLocation = 0;
            JustPopFront();
        } else if (eMode == GameCore::City::Operations::Request::REMOVE_AT) {
            if (iRemoveLocation >= int(GetSize()) - 1) iRemoveLocation = int(GetSize()) - 1;
            if (iRemoveLocation >= 0) {
                if (iRemoveLocation == 0) {
                    JustPopFront();
                } else {
                    nodeQueue.RemoveAt(uint(iRemoveLocation));
                }
            }
        }
        Reporting::Event::Send(0x92492f56, GetCity().GetComponentID(), 0x2b00ae42, iRemoveLocation);
        DoNewFrontCheck();
    }
    CheckProduction();
}

// Linux XP2 RVA 0x284d880
void BuildQueue::RemoveAll() {
    if (GetSize()) Clear();
}

// Linux XP2 RVA 0x284dcd0
bool BuildQueue::OnNewFrontEntry() {
    bool bResult = false;
    if (GetSize() > 0) {
        const auto & kNode = *Front();
        if (kNode.eDirective == OrderTypes::ORDER_TRAIN) {
            bResult = OnNewFrontUnit();
        } else if (kNode.eDirective == OrderTypes::ORDER_CONSTRUCT) {
            bResult = OnNewFrontBuilding();
        } else if (kNode.eDirective == OrderTypes::ORDER_ZONE) {
            bResult = OnNewFrontDistrict();
        } else if (kNode.eDirective == OrderTypes::ORDER_ADVANCE) {
            bResult = OnNewFrontProject();
        }
        bResult = DoNewFrontCheck() ? true : bResult;
    }
    return bResult;
}

// Linux XP2 RVA 0x285abd0
bool BuildQueue::OnNewFrontUnit() {
    bool bResult = false;
    const auto* pFront = Front();
    GameCore::UnitTypes eUnit = pFront->GetUnitType();
    const int eChangedEventOptionType = int(pFront->GetMilitaryFormationType());
    const auto eDirective = pFront->eDirective;
    const GameCore::Definition::UnitReference pUnitInfo =
        Definitions::GetUnitDefinitions().At(uint(eUnit));
    if (pUnitInfo) {
        const auto eMilitaryFormation = pFront->GetMilitaryFormationType();
        bResult = true;
        if (!CanTrain(eUnit, false, nullptr, eMilitaryFormation, false, true)) {
            JustPopFront();
            bResult = false;
        } else {
            if (pUnitInfo->GetStrategicResource() &&
                !HasProductionProgress(UnitTypes(pUnitInfo->GetCollectionIndex()))) {
                const auto* pResourceInfo = pUnitInfo->GetStrategicResourceReference();
                if (pResourceInfo) {
                    ResourceTypes eResource = ResourceTypes(pResourceInfo->GetCollectionIndex());
                    auto& kPlayer = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner());
                    auto& kPlayerResources = kPlayer.EditResources();
                    int iRequiredResourceAmount =
                        GetUnitResourceCost(eUnit, pFront->GetMilitaryFormationType());
                    if (kPlayerResources.GetResourceAmount(eResource,
                            ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) >= iRequiredResourceAmount) {
                        kPlayerResources.ChangeReservedResourceAmount(eResource, iRequiredResourceAmount);
                    } else {
                        GetQueue().PopFront();
                        if (GetQueue().GetSize() > 0) m_bRequiresFrontCheck = true;
                        bResult = false;
                    }
                }
            }
        }
    }

    Reporting::Event::Send(0x2842ce14, GetCity().GetComponentID(),
        int(eDirective), int(eUnit), eChangedEventOptionType);
    return bResult;
}

// Linux XP2 RVA 0x285ada0
bool BuildQueue::OnNewFrontBuilding() {
    bool bResult = false;
    const auto* pFront = Front();
    GameCore::BuildingTypes eBuilding = pFront->GetBuildingType();
    const auto eDirective = pFront->eDirective;
    const GameCore::Definition::BuildingReference pBuildingInfo =
        Definitions::GetBuildingDefinitions().At(uint(eBuilding));
    if (pBuildingInfo) {
        bResult = true;
        Requirements::Results kResults;
        if (!CanConstruct(eBuilding, kResults, false, false, false, false, true)) {
            JustPopFront();
            bResult = false;
        } else {
            auto& kPlayer = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner());
            auto& kPlayerResources = kPlayer.EditResources();
            for (auto * const pResourceCostInfo : Definitions::GetBuilding_ResourceCostDefinitions()) {
                if (!pResourceCostInfo) continue;
                if (!pResourceCostInfo->GetBuildingReference() ||
                    !pResourceCostInfo->GetResourceReference()) continue;
                if (uint(eBuilding) != pResourceCostInfo->GetBuildingReference()->GetCollectionIndex()) continue;

                ResourceTypes eResource =
                    ResourceTypes(pResourceCostInfo->GetResourceReference()->GetCollectionIndex());
                int iRequiredResourceAmount = pResourceCostInfo->GetStartProductionCost();
                if (kPlayerResources.GetResourceAmount(eResource,
                        ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) >= iRequiredResourceAmount) {
                    kPlayerResources.ChangeReservedResourceAmount(eResource, iRequiredResourceAmount);
                } else {
                    JustPopFront();
                    bResult = false;
                }
            }

            if (bResult) {
                if (pBuildingInfo->IsRequiresPlacement()) {
                    const auto* pkMap = Context::Globals::GetMap();
                    const Map::Plot::Instance* pkWonderPlot = nullptr;
                    if (pFront->GetLocation().IsValid()) {
                        pkWonderPlot = pkMap->GetPlot(pFront->GetLocation());
                        if (pkWonderPlot) {
                            const auto& kImprovementBuilder = pkMap->GetImprovementBuilder();
                            const auto& kTerrainBuilder = pkMap->GetTerrainBuilder();
                            bool modifiedValidFeature = GetValidFeatureForWonder(pkWonderPlot->GetFeatureType());
                            bool canAutomaticallyRemoveFeature =
                                kTerrainBuilder.CanCityRemoveFeature(pkWonderPlot, GetCity(), false);
                            bool canAutomaticallyHarvestResource =
                                Map::Resource::Manager::CanCityAutoHarvestResource(pkWonderPlot, GetCity(), false);
                            if (!kImprovementBuilder.CanHaveWonder(pkWonderPlot, eBuilding,
                                    GetCity().GetOwner(), false, canAutomaticallyRemoveFeature,
                                    canAutomaticallyHarvestResource, false, modifiedValidFeature,
                                    m_pCity.get())) {
                                JustPopFront();
                                bResult = false;
                            }
                        } else {
                            JustPopFront();
                            bResult = false;
                        }
                    }
                    if (bResult) {
                        if (!pkWonderPlot)
                            pkWonderPlot = Rules::Cities::Get().GetBestWonderLocation(m_pCity.get(), eBuilding);
                        if (pkWonderPlot) {
                            bResult = PreCreateBuilding(*pBuildingInfo, pkWonderPlot->GetLocation());
                        } else {
                            JustPopFront();
                            bResult = false;
                        }
                    }
                } else {
                    bResult = PreCreateBuilding(*pBuildingInfo, pFront->GetLocation());
                }
            }
        }
    }

    Reporting::Event::Send(0x2842ce14, GetCity().GetComponentID(),
        int(eDirective), int(eBuilding), -1);
    return bResult;
}

// Linux XP2 RVA 0x285b190
bool BuildQueue::OnNewFrontDistrict() {
    bool bResult = false;
    BuildQueueNode& kNode = *GetQueue().Front();
    const DistrictTypes eDistrict = kNode.GetDistrictType();
    const int eChangedEventObjectType = static_cast<int>(eDistrict);
    const int eChangedEventOptionType = -1;
    const uint eChangedEventDirective = static_cast<uint>(kNode.eDirective);

    const auto* pDistrictInfo = Definitions::GetDistrictDefinitions().At(static_cast<uint>(eDistrict));
    if (pDistrictInfo) {
        if (pDistrictInfo->IsRequiresPlacement() && !kNode.GetLocation().IsValid()) {
            if (HasBeenPlaced(eDistrict)) {
                kNode.SetLocation(Map::GetInstance().GetPlotXY(GetConstructionPlot(eDistrict)));
            }
        }

        Requirements::Results kResults;
        if (!CanZone(eDistrict, kNode.GetLocation(), kResults, false, false, false)) {
            JustPopFront();
            bResult = false;
        } else {
            const Map::Instance* pkMap = Context::Globals::GetMap();
            const auto& kImprovementBuilder = pkMap->GetImprovementBuilder();
            (void)kImprovementBuilder;
            const auto& kTerrainBuilder = pkMap->GetTerrainBuilder();
            const Map::Plot::Instance* pkDistrictPlot = nullptr;
            if (kNode.GetLocation().IsValid()) {
                pkDistrictPlot = pkMap->GetPlot(kNode.GetLocation());
                const bool canAutomaticallyRemoveFeature = kTerrainBuilder.CanCityRemoveFeature(pkDistrictPlot, GetCity(), false);
                const bool canAutomaticallyHarvestResource = Map::Resource::Manager::CanCityAutoHarvestResource(pkDistrictPlot, GetCity(), false);
                const bool modifiedValidFeature = GetValidFeatureForDistrict(eDistrict, pkDistrictPlot->GetFeatureType());
                (void)canAutomaticallyRemoveFeature;
                (void)canAutomaticallyHarvestResource;
                (void)modifiedValidFeature;
            }

            if (pkDistrictPlot != nullptr) {
                bResult = PreCreateDistrict(*pDistrictInfo, pkDistrictPlot->GetLocation());
            }
        }
    }

    Reporting::Event::Send(0x2842ce14, GetCity().GetComponentID(), static_cast<int>(eChangedEventDirective),
        eChangedEventObjectType, eChangedEventOptionType);
    return bResult;
}

// Linux XP2 RVA 0x285b3a0
bool BuildQueue::OnNewFrontProject() {
    bool bResult = false;
    const auto* pFront = Front();
    const auto eProject = pFront->GetProjectType();
    const auto eDirective = pFront->eDirective;
    const auto* pProjectInfo = Definitions::GetProjectDefinitions().At(uint(eProject));
    if (pProjectInfo) {
        bResult = true;
        if (!CanAdvance(eProject, false, nullptr, true)) {
            JustPopFront();
            bResult = false;
        } else {
            auto& kPlayer = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner());
            auto& kPlayerResources = kPlayer.EditResources();
            for (const auto* pResourceCostInfo : Definitions::GetProject_ResourceCostDefinitions()) {
                if (!pResourceCostInfo || !pResourceCostInfo->GetProjectReference() ||
                    !pResourceCostInfo->GetResourceReference()) continue;
                if (uint(eProject) != pResourceCostInfo->GetProjectReference()->GetCollectionIndex()) continue;

                const auto eResource = ResourceTypes(pResourceCostInfo->GetResourceReference()->GetCollectionIndex());
                const int iStartProductionCost = pResourceCostInfo->GetStartProductionCost();
                const int iRequiredResourceAmount = Rules::Economic::Get().AdjustForGameSpeed(iStartProductionCost);
                if (kPlayerResources.GetResourceAmount(eResource,
                        ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) >= iRequiredResourceAmount) {
                    kPlayerResources.ChangeReservedResourceAmount(eResource, iRequiredResourceAmount);
                } else {
                    JustPopFront();
                    bResult = false;
                }
            }

            if (bResult && pProjectInfo->GetVisualBuildingReference()) {
                bResult = PreCreateBuilding(*pProjectInfo->GetVisualBuildingReference(), pFront->GetLocation());
            }
        }
    }

    Reporting::Event::Send(0x2842ce14, GetCity().GetComponentID(),
        int(eDirective), int(eProject), -1);
    return bResult;
}

// Linux XP2 RVA 0x284dc50
void BuildQueue::OnRemoveFrontEntry() {
    const auto* node = GetQueue().Front();
    if (!node || m_bRequiresFrontCheck) return;
    if (UnitTypes::NO_UNIT != node->eUnitType) {
        if (HasProductionProgress(node->eUnitType)) return;
    } else if (node->eBuildingType != BuildingTypes::NO_BUILDING) {
        if (HasProductionProgress(node->eBuildingType)) return;
    } else if (node->eProjectType == ProjectTypes::NO_PROJECT || HasProductionProgress(node->eProjectType)) return;
    RemoveReservedResources(GetQueue().Front());
}

// Linux XP2 RVA 0x2852980
bool BuildQueue::PreCreateBuilding(const GameCore::Definition::Building & kBuildingDefinition,
    const GameCore::PlotCoord & kLocation) {
    const auto eBuilding = BuildingTypes(kBuildingDefinition.GetCollectionIndex());
    if (kBuildingDefinition.IsRequiresPlacement()) {
        auto* pkMap = Context::Globals::EditMap();
        const Map::Plot::Instance* pkWonderPlot = nullptr;
        if (kLocation.IsValid()) {
            pkWonderPlot = pkMap->GetPlot(kLocation);
        } else {
            pkWonderPlot = Rules::Cities::Get().GetBestWonderLocation(m_pCity.get(), eBuilding);
        }
        if (!pkWonderPlot) return false;

        if (!HasProductionProgress(eBuilding) && GetConstructionPlot(eBuilding) == -1) {
            auto& kTerrainBuilder = pkMap->GetTerrainBuilder();
            auto& kBuilder = pkMap->GetImprovementBuilder();
            auto& kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
            const bool canAutomaticallyRemoveFeature =
                kTerrainBuilder.CanCityRemoveFeature(pkWonderPlot, GetCity(), false);
            const bool canAutomaticallyHarvestResource =
                Map::Resource::Manager::CanCityAutoHarvestResource(pkWonderPlot, GetCity(), false);
            const bool modifiedValidFeature = GetValidFeatureForWonder(pkWonderPlot->GetFeatureType());
            const bool canHaveWonder = kBuilder.CanHaveWonder(pkWonderPlot, eBuilding, kPlayer.GetID(),
                false, canAutomaticallyRemoveFeature, canAutomaticallyHarvestResource, false,
                modifiedValidFeature, &GetCity());
            const bool canHaveWonderWithoutRemovingFeature = kBuilder.CanHaveWonder(pkWonderPlot,
                eBuilding, kPlayer.GetID(), false, false, canAutomaticallyHarvestResource, false,
                modifiedValidFeature, &GetCity());
            const bool canHaveWonderWithoutHarvestingResource = kBuilder.CanHaveWonder(pkWonderPlot,
                eBuilding, kPlayer.GetID(), false, canAutomaticallyRemoveFeature, false, false,
                modifiedValidFeature, &GetCity());

            Rules::Cities::Get().OnPreCreateWonder(eBuilding, pkWonderPlot, EditCity());
            if (!kBuilder.SetWonderType(const_cast<Map::Plot::Instance*>(pkWonderPlot), eBuilding,
                    GetCity().GetOwner())) {
                return false;
            }

            SetConstructionPlot(eBuilding, pkWonderPlot->GetIndex());
            Reporting::Event::Send(0x7c83dae, pkWonderPlot->GetLocation(),
                int(eBuilding), 0);

            if (!Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) {
                const auto eVisibilityState =
                    Context::Globals::GetLocalPlayerVisibility().GetRevealedState(pkWonderPlot->GetLocation());
                if (eVisibilityState != RevealedState::NOT_REVEALED) {
                    Reporting::Event::Send(Reporting::Event::Type(0x37a1bee, uint(eBuilding)),
                        pkWonderPlot->GetLocation(), int(eVisibilityState));
                }
            }

            if (canHaveWonder && !canHaveWonderWithoutRemovingFeature) {
                FeatureTypes eFeatureRemoved = pkWonderPlot->GetFeatureType();
                (void)eFeatureRemoved;
                Reporting::Event::Send(0x878cd252, pkWonderPlot->GetLocation(), 0);
                auto& kBuilder = Context::Globals::EditMap()->GetTerrainBuilder();
                kBuilder.SetFeatureType(Context::Globals::EditMap()->EditPlot(pkWonderPlot->GetLocation()), FeatureTypes(-1), DirectionTypes(-1));
            }

            if (canHaveWonder && !canHaveWonderWithoutHarvestingResource) {
                ResourceTypes eResourceHarvested = pkWonderPlot->GetResourceType();
                (void)eResourceHarvested;
                auto& kBuilder = Context::Globals::EditMap()->GetResourceBuilder();
                kBuilder.SetResourceType(Context::Globals::EditMap()->EditPlot(pkWonderPlot->GetLocation()), ResourceTypes(-1), 0);

                const auto eImprovement = pkWonderPlot->GetImprovementType();
                if (ImprovementTypes(-1) != eImprovement) {
                    auto& kBuilder = Context::Globals::EditMap()->GetImprovementBuilder();
                    if (!kBuilder.CanHaveImprovement(pkWonderPlot, eImprovement,
                            GetCity().GetOwner(), false)) {
                        kBuilder.SetImprovementType(Context::Globals::EditMap()->EditPlot(pkWonderPlot->GetLocation()), ImprovementTypes(-1), PlayerTypes(-1),
                            DirectionTypes(-1), false);
                    }
                }
            }

            Context::Globals::GetGame()->GetSignals().OnWonderStarted.Dispatch(m_pCity.edit(), eBuilding);
        }
        m_pCity->EditCitizens().ReallocateCitizens();
        return true;
    }

    const auto* pBuildingInfo = Definitions::GetBuildingDefinitions().At(uint(eBuilding));
    const auto* prereqDistrict = pBuildingInfo->GetPrereqDistrictReference();
    const auto* pkMap = Context::Globals::GetMap();
    int iPlotIndex;
    if (prereqDistrict) {
        const auto eDistrict = DistrictTypes(prereqDistrict->GetCollectionIndex());
        const auto& cityDistricts = GetCity().GetDistricts();
        if (!cityDistricts.HasPrereqDistrict(eDistrict)) return false;
        if (kLocation.IsValid()) {
            if (!cityDistricts.HasPrereqDistrictAt(eDistrict, kLocation)) return false;
            iPlotIndex = pkMap->GetPlotIndex(kLocation);
        } else {
            iPlotIndex = cityDistricts.GetPrereqDistrictPlotID(eDistrict);
        }
    } else {
        iPlotIndex = GetCity().GetPlot()->GetIndex();
    }
    if (iPlotIndex >= 0) {
        const GameCore::PlotCoord plotXY = pkMap->GetPlotXY(iPlotIndex);
        BuildingTypes eExclusiveBuildingToRemove = BuildingTypes(-1);
        const auto& kMutuallyExclusiveBuildings = pBuildingInfo->GetMutuallyExclusiveBuildingReference();
        for (const auto* const & sharedIt : kMutuallyExclusiveBuildings) {
            if (!sharedIt) continue;
            const auto* pBuildingToCheck = sharedIt->GetMutuallyExclusiveBuildingReference();
            const auto eExclusiveBuilding = BuildingTypes(pBuildingToCheck->GetCollectionIndex());
            if (GetConstructionPlot(eExclusiveBuilding) == iPlotIndex) {
                eExclusiveBuildingToRemove = eExclusiveBuilding;
                break;
            }
        }

        if (pBuildingInfo->IsEnabledByReligion()) {
            const auto& kBuildingDefinitions = Definitions::GetBuildingDefinitions();
            for (const auto* pBuildingToCheck : kBuildingDefinitions) {
                if (!pBuildingToCheck || !pBuildingToCheck->IsEnabledByReligion()) continue;
                const auto eExclusiveBuilding = BuildingTypes(pBuildingToCheck->GetCollectionIndex());
                if (eExclusiveBuilding == eBuilding) continue;
                if (GetConstructionPlot(eExclusiveBuilding) == iPlotIndex) {
                    eExclusiveBuildingToRemove = eExclusiveBuilding;
                    break;
                }
            }
        }

        if (eExclusiveBuildingToRemove != BuildingTypes(-1)) {
            JustRemoveBuilding(eExclusiveBuildingToRemove);
            SetConstructionPlot(eBuilding, iPlotIndex);
            Rules::Cities::Get().OnConstructionChanged(eBuilding, plotXY, m_pCity.edit(), 0, true);
            Reporting::Event::Send(0x7c83dae, plotXY, int(eBuilding), 0);
        } else if (GetConstructionPlot(eBuilding) == -1) {
            const bool bBuildingAlreadyExists = GetCity().GetBuildings().HasBuilding(eBuilding);
            SetConstructionPlot(eBuilding, iPlotIndex);
            Rules::Cities::Get().OnConstructionChanged(eBuilding, plotXY, m_pCity.edit(), 0,
                !bBuildingAlreadyExists);
            if (bBuildingAlreadyExists) {
                Reporting::Event::Send(Reporting::Event::Type(0xe66012a7, 0xccb6d5be),
                    GetCity().GetComponentID(), plotXY, int(eBuilding), 0);
            } else {
                Reporting::Event::Send(0x7c83dae, plotXY, int(eBuilding), 0);
            }
        }

        if (!Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) {
            const auto eVisibilityState =
                Context::Globals::GetLocalPlayerVisibility().GetRevealedState(plotXY);
            if (eVisibilityState != RevealedState::NOT_REVEALED) {
                Reporting::Event::Send(Reporting::Event::Type(0x37a1bee, uint(eBuilding)),
                    plotXY, int(eVisibilityState));
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2859570
bool BuildQueue::PostCreateBuilding(const GameCore::Definition::Building & kBuildingDefinition,
    const GameCore::PlotCoord & kInputLocation) {
    const auto eBuilding = BuildingTypes(kBuildingDefinition.GetCollectionIndex());
    auto* pkMap = Context::Globals::EditMap();
    GameCore::PlotCoord kLocation(kInputLocation);
    auto& kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());

    if (!kLocation.IsValid()) {
        const int iBuildingPlotIndex = GetConstructionPlot(eBuilding);
        if (iBuildingPlotIndex >= 0) kLocation = pkMap->GetPlotXY(iBuildingPlotIndex);
    }
    if (!kLocation.IsValid()) return false;

    if (kBuildingDefinition.IsIsWonder()) {
        const int iFreeTiles = Context::Globals::GetParameters()->WONDER_FREE_TILES_UPON_COMPLETION();
        EditCity().EditCulture().AcquirePlots(iFreeTiles, false);
        const auto& kYieldTypes = Definitions::GetYieldDefinitions();
        for (const auto* const& pYieldDef : kYieldTypes) {
            const auto eYield = YieldTypes(pYieldDef->GetCollectionIndex());
            if (EditCity().GetYieldPerWonderComplete(eYield) > 0) {
                const FixedPoint xCost(Rules::Economic::Get().AdjustForGameSpeed(kBuildingDefinition.GetCost()));
                const FixedPoint xGrantAmount = xCost.ScaleByPercentage(
                    FixedPoint(EditCity().GetYieldPerWonderComplete(eYield)), nullptr);
                kPlayer.GrantYield(eYield, xGrantAmount);
            }
        }
    } else {
        const auto& kYieldTypes = Definitions::GetYieldDefinitions();
        for (const auto* const& pYieldDef : kYieldTypes) {
            const auto eYield = YieldTypes(pYieldDef->GetCollectionIndex());
            if (EditCity().GetYieldPerBuildingComplete(eYield) > 0) {
                const FixedPoint xCost(Rules::Economic::Get().AdjustForGameSpeed(kBuildingDefinition.GetCost()));
                const FixedPoint xGrantAmount = xCost.ScaleByPercentage(
                    FixedPoint(EditCity().GetYieldPerBuildingComplete(eYield)), nullptr);
                kPlayer.GrantYield(eYield, xGrantAmount);
            }
        }
    }

    bool bDistrictCanAttack = false;
    const bool bBuildingAddsAttacks = kBuildingDefinition.GetOuterDefenseStrength() > 0;
    District::Instance* pkBuildingDistrict = CManager::EditDistrictAt(kLocation);
    if (pkBuildingDistrict && bBuildingAddsAttacks)
        bDistrictCanAttack = pkBuildingDistrict->CanAttack();

    EditCity().EditBuildings().SetBuildingLocation(eBuilding, kLocation);
    EditCity().EditBuildings().SetEraCreatedToGameEra(eBuilding);
    SetConstructionPlot(eBuilding, -1);
    Rules::Cities::Get().OnConstructionComplete(eBuilding, kLocation, m_pCity.edit(), false);

    Reporting::Event::Send(Reporting::Event::Type(0xe66012a7, 0xccb6d5be),
        GetCity().GetComponentID(), kLocation, int(eBuilding), 100);
    Rules::Appeal::Get().Update(kLocation);

    if (pkBuildingDistrict && bBuildingAddsAttacks && !bDistrictCanAttack && pkBuildingDistrict->CanAttack())
        pkBuildingDistrict->GetCombat().Restore();

    const bool bVisibilityUpdatesDisabled =
        Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled();
    if (!bVisibilityUpdatesDisabled) {
        const auto eVisState = Context::Globals::GetLocalPlayerVisibility().GetRevealedState(kLocation);
        if (eVisState != RevealedState::NOT_REVEALED) {
            Reporting::Event::Send(Reporting::Event::Type(0x037a1bee, uint(eBuilding)),
                kLocation, int(eVisState));
        }
    }

    Reporting::Event::Send(0x3182bc8e,
        GetCity().GetComponentID(), 1, int(eBuilding));
    Context::Globals::GetGame()->GetSignals().OnBuildingConstructed.Dispatch(
        m_pCity.edit(), eBuilding, GetCity().GetBuildings().GetBuildingLocation(eBuilding), true);
    kPlayer.GetSignals().OnBuildingCreatedInCity.Dispatch(eBuilding, GetCity().GetID());
    Rules::Cities::Get().OnPostConstructionComplete(eBuilding, kLocation, m_pCity.edit(), false);
    return true;
}

// Linux XP2 RVA 0x2859e60
bool BuildQueue::PostCreateProject(const GameCore::Definition::Project & kProjectDefinition, bool) {
    ProjectTypes eProject = ProjectTypes(kProjectDefinition.GetCollectionIndex());
    auto& kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
    kPlayer.EditStats().ProjectAdvanced(eProject);

    uint uiCostGroup = Rules::Economic::Shared::Instance::GetProjectCostGroup(eProject);
    if (uiCostGroup) {
        int iCurProp = static_cast<int>(kPlayer.GetDynamicProperties().GetVariant(uiCostGroup));
        kPlayer.EditDynamicProperties().SetVariant(uiCostGroup, iCurProp + 1);
    }

    BuildingTypes eVisualBuilding = BuildingTypes::NO_BUILDING;
    if (kProjectDefinition.GetVisualBuildingReference()) {
        const GameCore::Definition::BuildingReference pVisualBuildingInfo =
            kProjectDefinition.GetVisualBuildingReference();
        eVisualBuilding = BuildingTypes(pVisualBuildingInfo->GetCollectionIndex());
        int iConstructionPlotIndex = GetConstructionPlot(eVisualBuilding);
        if (iConstructionPlotIndex != -1) {
            PostCreateBuilding(*pVisualBuildingInfo,
                Map::GetInstance().GetPlotXY(GetConstructionPlot(eVisualBuilding)));
        }
    }

    for (auto* const pProjectBuildingCostInfo : Definitions::GetProject_BuildingCostDefinitions()) {
        if (kProjectDefinition.GetProjectTypeHash() != pProjectBuildingCostInfo->GetProjectTypeHash()) continue;
        if (!pProjectBuildingCostInfo->GetConsumedBuildingReference()) continue;
        BuildingTypes eConsumeBuilding = BuildingTypes(
            pProjectBuildingCostInfo->GetConsumedBuildingReference()->GetCollectionIndex());
        if (eConsumeBuilding == BuildingTypes::NO_BUILDING) continue;
        if (GetCity().GetBuildings().HasBuilding(eConsumeBuilding))
            EditCity().EditBuildings().RemoveBuilding(eConsumeBuilding);
    }

    const auto* const pProjectXP2Info =
        Definitions::GetProject_XP2Definitions().Find(kProjectDefinition.GetProjectTypeHash());
    if (pProjectXP2Info) {
        if (pProjectXP2Info->GetCreateBuildingReference()) {
            BuildingTypes eCreateBuilding = BuildingTypes(
                pProjectXP2Info->GetCreateBuildingReference()->GetCollectionIndex());
            const GameCore::PlotCoord kBuildingPlot;
            CreateBuilding(eCreateBuilding, kBuildingPlot, 100, true, false);
        }
    }

    kPlayer.GetSignals().OnProjectAdvancedInCity.Dispatch(eProject, GetCity().GetID());
    Context::Globals::GetGame()->GetSignals().OnProjectAdvancedInCity.Dispatch(m_pCity.edit(), eProject);
    Reporting::Event::Send(0x3182bc8e, GetCity().GetComponentID(),
        int(OrderTypes::ORDER_ADVANCE), int(eProject), int(eVisualBuilding));

    if (eVisualBuilding != BuildingTypes::NO_BUILDING)
        EditCity().EditBuildings().RemoveBuilding(eVisualBuilding);
    return true;
}

// Linux XP2 RVA 0x285c160
void BuildQueue::SetModifierValidFeatureDistricts(GameCore::DistrictTypes eNewDistrict, GameCore::FeatureTypes eNewFeature) {
    const FeatureOverride override{eNewDistrict, eNewFeature};
    m_aFeatureOverrides.push_back(override);
}

// Linux XP2 RVA 0x285c180
GameCore::City::FeatureOverrideList BuildQueue::GetModifierValidFeatureDistricts() const {
    return m_aFeatureOverrides;
}

// Linux XP2 RVA 0x2857780
bool BuildQueue::GetValidFeatureForDistrict(GameCore::DistrictTypes eValidDistrict, GameCore::FeatureTypes eValidFeature) const {
    const int size = static_cast<int>(m_aFeatureOverrides.size());
    for (int i = 0; i < size; ++i) {
        const auto row = m_aFeatureOverrides.at(i);
        if (row.eDistrict == eValidDistrict && row.eFeature == eValidFeature) return true;
    }
    return false;
}

// Linux XP2 RVA 0x285c1a0
void BuildQueue::RemoveModifierValidFeatureDistricts(GameCore::DistrictTypes eNewDistrict, GameCore::FeatureTypes eNewFeature) {
    for (auto it = m_aFeatureOverrides.begin(); it != m_aFeatureOverrides.end();) {
        if (it->eDistrict == eNewDistrict && it->eFeature == eNewFeature) it = m_aFeatureOverrides.erase(it);
        else ++it;
    }
}

// Linux XP2 RVA 0x2857130
bool BuildQueue::GetValidFeatureForWonder(GameCore::FeatureTypes eFeature) const {
    const uint index = static_cast<uint>(eFeature);
    if (index < m_abFeaturesValidWonders.size()) return m_abFeaturesValidWonders[index];
    return false;
}

// Linux XP2 RVA 0x285bea0
bool BuildQueue::CreateBuilding(GameCore::BuildingTypes eBuildingType,
    const GameCore::PlotCoord & kLocation, int iProgressPercentage,
    bool bAllowUniqueOverride, bool bRefundExistingProduction) {
    auto& kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
    if (bAllowUniqueOverride)
        eBuildingType = kPlayer.GetCities().GetBuildBuilding(eBuildingType);

    bool bResult = false;
    FixedPoint iProgressRefund(0);
    bool bQueueChanged = false;
    const auto* pBuildingInfo = Definitions::GetBuildingDefinitions().At(uint(eBuildingType));
    if (pBuildingInfo) {
        if (iProgressPercentage >= 100 && IsBuildingQueued(eBuildingType)) {
            if (bRefundExistingProduction)
                iProgressRefund = m_axBuildingProgress[int(eBuildingType)];
            bQueueChanged = JustRemoveBuilding(eBuildingType);
        }

        if (PreCreateBuilding(*pBuildingInfo, kLocation)) {
            if (iProgressPercentage >= 100) {
                if (bRefundExistingProduction) m_xProductionOverflow += iProgressRefund;
                if (PostCreateBuilding(*pBuildingInfo, kLocation)) {
                    const auto eCurrentProductionBuilding = GetCurrentProductionBuilding();
                    bResult = true;
                    if (eCurrentProductionBuilding != BuildingTypes(-1)) {
                        Requirements::Results kResults;
                        if (!CanConstruct(eCurrentProductionBuilding, kResults,
                            false, false, false, false, false)) {
                            PopFront();
                            bQueueChanged = true;
                        }
                    }
                }
            } else {
                int iProgress = 0;
                const int iProgressRequired = GetBuildingProductionCost(
                    eBuildingType, FeatureTypes(-1), ResourceTypes(-1));
                if (iProgressPercentage > 0) {
                    iProgress = iProgressRequired * iProgressPercentage / 100;
                } else {
                    iProgressPercentage = 0;
                }
                m_axBuildingProgress[int(eBuildingType)] = FixedPoint(iProgress);

                const int iBuildingPlotIndex = m_aiConstructionPlot[int(eBuildingType)];
                if (iBuildingPlotIndex >= 0) {
                    const auto kBuildingLocation = Context::Globals::GetMap()->GetPlotXY(iBuildingPlotIndex);
                    Rules::Cities::Get().OnConstructionChanged(eBuildingType, kBuildingLocation,
                        m_pCity.edit(), iProgressPercentage, false);
                    Reporting::Event::Send(Reporting::Event::Type(0xe66012a7, 0xccb6d5be),
                        GetCity().GetComponentID(), kBuildingLocation, int(eBuildingType), iProgressPercentage);
                }
            }
        }
    }
    if (bQueueChanged) CheckActiveProduction();

    return bResult;
}

// Linux XP2 RVA 0x285c210
bool BuildQueue::IsBuildingQueued(GameCore::BuildingTypes eBuilding) const {
    for (auto it = Begin(); it != End(); ++it)
        if (it->GetOrderType() == OrderTypes::ORDER_CONSTRUCT && it->GetBuildingType() == eBuilding) return true;
    return false;
}

// Linux XP2 RVA 0x285bbe0
bool BuildQueue::JustRemoveBuilding(GameCore::BuildingTypes eBuilding) {
    bool removed = false;

    if (HasBeenPlaced(eBuilding)) {
        const int plotIndex = m_aiConstructionPlot[int(eBuilding)];
        auto* plot = Context::Globals::EditMap()->EditPlotUnchecked(plotIndex);
        const auto location = plot->GetLocation();
        Rules::Cities::Get().OnBuildingRemoved(eBuilding, location, &EditCity(), false);
        if (!Context::Globals::IsShuttingDown())
            Reporting::Event::Send(0xe074eef4, location, int(eBuilding));
        if (City::CManager::GetAttributes(plot).GetWonderType() == eBuilding) {
            Context::Globals::EditMap()->GetImprovementBuilder().SetWonderType(
                plot, BuildingTypes::NO_BUILDING, GetCity().GetOwner());
        }
    }

    SetConstructionPlot(eBuilding, -1);
    int index = 0;
    for (auto node = Begin(); node != End();) {
        if (node->GetOrderType() == OrderTypes::ORDER_CONSTRUCT && node->GetBuildingType() == eBuilding) {
            removed = true;
            if (index == 0) JustPopFront();
            else RemoveAt(index);

            if (!GetCity().IsDelayedDeath()) {
                Reporting::Event::Send(0x2842ce14, GetCity().GetComponentID(), 1, -1);
                if (GetQueue().GetSize() == 0) {
                    Reporting::Event::Send(0x92492f56, GetCity().GetComponentID(),
                        0x6f471c0c);
                } else {
                    Reporting::Event::Send(0x92492f56, GetCity().GetComponentID(),
                        0x2b00ae42, index);
                }
            }
            node = Begin();
            index = 0;
        } else {
            ++index;
            ++node;
        }
    }

    if (uint(eBuilding) < m_axBuildingProgress.size()) m_axBuildingProgress[int(eBuilding)] = 0;
    CheckProduction();
    return removed;
}

// Linux XP2 RVA 0x285c270
bool BuildQueue::RemoveBuilding(GameCore::BuildingTypes eBuilding) {
    const bool removed = JustRemoveBuilding(eBuilding);
    if (removed) DoNewFrontCheck();
    return removed;
}

// Linux XP2 RVA 0x285c2a0
bool BuildQueue::JustRemoveProject(GameCore::ProjectTypes eProject) {
    bool removed = false;
    int index = 0;
    for (auto node = Begin(); node != End();) {
        if (node->GetOrderType() == OrderTypes::ORDER_ADVANCE && node->GetProjectType() == eProject) {
            removed = true;
            if (index == 0) JustPopFront();
            else RemoveAt(index);

            if (!GetCity().IsDelayedDeath()) {
                Reporting::Event::Send(0x2842ce14, GetCity().GetComponentID(), 3, -1);
                if (GetQueue().GetSize() == 0) {
                    Reporting::Event::Send(0x92492f56, GetCity().GetComponentID(),
                        0x6f471c0c);
                } else {
                    Reporting::Event::Send(0x92492f56, GetCity().GetComponentID(),
                        0x2b00ae42, index);
                }
            }
            node = Begin();
            index = 0;
        } else {
            ++index;
            ++node;
        }
    }

    if (uint(eProject) < m_axProjectProgress.size()) m_axProjectProgress[int(eProject)] = 0;
    CheckProduction();
    return removed;
}

// Linux XP2 RVA 0x285c460
bool BuildQueue::RemoveProject(GameCore::ProjectTypes eProject) {
    const bool removed = JustRemoveProject(eProject);
    if (removed) DoNewFrontCheck();
    return removed;
}

// Linux XP2 RVA 0x285c490
void BuildQueue::RemoveDistrictDependentBuildings(GameCore::DistrictTypes eDistrict) {
    const auto& definitions = Definitions::GetBuildingDefinitions();
    for (const auto& entry : definitions) {
        const auto type = BuildingTypes(entry->GetCollectionIndex());
        const auto* required = entry->GetPrereqDistrictReference();
        if (required && required->GetCollectionIndex() == uint(eDistrict))
            JustRemoveBuilding(type);
    }
}

// Linux XP2 RVA 0x285c510
void BuildQueue::RemoveDistrictBuildings(const GameCore::District::Instance * pkDistrict) {
    if (!pkDistrict) return;
    const int plot = Map::GetInstance().GetPlotIndex(pkDistrict->GetLocation());
    if (plot < 0) return;
    for (const auto* def : Definitions::GetBuildingDefinitions()) {
        const auto type = BuildingTypes(def->GetCollectionIndex());
        if (GetConstructionPlot(type) == plot) JustRemoveBuilding(type);
    }
}

// Linux XP2 RVA 0x284d820
void BuildQueue::RemoveAllIncompleteBuildings() {
    for (const auto* building : Definitions::GetBuildingDefinitions())
        JustRemoveBuilding(BuildingTypes(building->GetCollectionIndex()));
}

// Linux XP2 RVA 0x285b640
bool BuildQueue::PreCreateDistrict(const GameCore::Definition::District & kDistrictDefinition,
    const GameCore::PlotCoord & kLocation) {
    auto* pkMap = Context::Globals::EditMap();
    auto* pkDistrictPlot = pkMap->EditPlot(kLocation);
    auto& kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());

    const DistrictTypes eNewDistrict = static_cast<DistrictTypes>(kDistrictDefinition.GetCollectionIndex());
    const DistrictTypes eOldDistrict = CManager::EditAttributes(pkDistrictPlot).GetDistrictType();

    if (pkDistrictPlot != nullptr) {
        auto& kImprovementBuilder = pkMap->GetImprovementBuilder();
        auto& kTerrainBuilder = pkMap->GetTerrainBuilder();

        SetZoningPlot(eNewDistrict, pkDistrictPlot->GetIndex());

        bool canAutomaticallyRemoveFeature = kTerrainBuilder.CanCityRemoveFeature(pkDistrictPlot, GetCity(), false);
        bool canAutomaticallyHarvestResource = Map::Resource::Manager::CanCityAutoHarvestResource(pkDistrictPlot, GetCity(), false);
        bool modifiedValidFeature = GetValidFeatureForDistrict(eNewDistrict, pkDistrictPlot->GetFeatureType());
        bool canHaveDistrict = kImprovementBuilder.CanHaveDistrict(pkDistrictPlot, eNewDistrict, kPlayer.GetID(), false, canAutomaticallyRemoveFeature, canAutomaticallyHarvestResource, modifiedValidFeature, &GetCity());
        bool canHaveDistrictWithoutRemovingFeature = kImprovementBuilder.CanHaveDistrict(pkDistrictPlot, eNewDistrict, kPlayer.GetID(), false, false, canAutomaticallyHarvestResource, modifiedValidFeature, &GetCity());
        bool canHaveDistrictWithoutHarvestingResource = kImprovementBuilder.CanHaveDistrict(pkDistrictPlot, eNewDistrict, kPlayer.GetID(), false, canAutomaticallyRemoveFeature, false, modifiedValidFeature, &GetCity());

        if (kImprovementBuilder.SetDistrictType(pkDistrictPlot, eNewDistrict, GetCity().GetOwner())) {
            auto* pkDistrict = CManager::EditDistrictAt(pkDistrictPlot->GetLocation());
            if (pkDistrict) {
                FeatureTypes eFeatureRemoved = FeatureTypes(-1);
                ResourceTypes eResourceHarvested = ResourceTypes(-1);

                if (!kDistrictDefinition.IsInternalOnly()) {
                    if (canHaveDistrict && !canHaveDistrictWithoutRemovingFeature) {
                        eFeatureRemoved = pkDistrictPlot->GetFeatureType();

                        Reporting::Event::Send(0x878cd252, pkDistrictPlot->GetLocation(), 0);

                        auto& kBuilder = Context::Globals::EditMap()->GetTerrainBuilder();
                        kBuilder.SetFeatureType(Context::Globals::EditMap()->EditPlot(pkDistrictPlot->GetLocation()), FeatureTypes(-1), DirectionTypes(-1));
                    }
                    if (canHaveDistrict && !canHaveDistrictWithoutHarvestingResource) {
                        eResourceHarvested = pkDistrictPlot->GetResourceType();

                        auto& kBuilder = Context::Globals::EditMap()->GetResourceBuilder();
                        kBuilder.SetResourceType(Context::Globals::EditMap()->EditPlot(pkDistrictPlot->GetLocation()), ResourceTypes(-1), 0);

                        const ImprovementTypes eImprovement = pkDistrictPlot->GetImprovementType();
                        if (eImprovement != ImprovementTypes(-1)) {
                            auto& kBuilder = Context::Globals::EditMap()->GetImprovementBuilder();
                            if (!kBuilder.CanHaveImprovement(pkDistrictPlot, eImprovement, GetCity().GetOwner(), false)) {
                                kBuilder.SetImprovementType(Context::Globals::EditMap()->EditPlot(pkDistrictPlot->GetLocation()), ImprovementTypes(-1), PlayerTypes(-1), DirectionTypes(-1), false);
                            }
                        }
                    }
                }

                int iCost = GetDistrictProductionCost(eNewDistrict, eFeatureRemoved, eResourceHarvested);
                pkDistrict->SetCost(iCost);
                kPlayer.EditDistricts().RecomputeCost(eNewDistrict);
                kPlayer.GetSignals().OnStartDistrictConstruction.Dispatch(eNewDistrict);

                if (eOldDistrict != eNewDistrict) {
                    City::Placement::Set(pkDistrict, pkDistrict->GetLocation());
                } else {
                    int iPercentComplete = pkDistrict->IsComplete() ? 100 : pkDistrict->GetCity()->GetBuildQueue().GetPercentComplete(eNewDistrict);
                    Reporting::Event::Send(0x6d7163b0, pkDistrict->GetComponentID(), pkDistrict->GetLocation(), iPercentComplete, 0);

                    if (!Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) {
                        RevealedState eVisState = Context::Globals::GetLocalPlayerVisibility().GetRevealedState(pkDistrict->GetLocation());
                        if (eVisState != RevealedState::NOT_REVEALED) {
                            Reporting::Event::Send(0x28d6ebbe, pkDistrict->GetComponentID(), static_cast<int>(eVisState));
                        }
                    }
                }

                m_pCity->EditCitizens().ReallocateCitizens();
                return true;
            }
        }

        SetZoningPlot(eNewDistrict, -1);
    }

    return false;
}

// Linux XP2 RVA 0x2859b00
bool BuildQueue::PostCreateDistrict(const GameCore::Definition::District & kDistrictDefinition,
    const GameCore::PlotCoord & kLocation, bool bIsProduction) {
    Player::Instance& kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
    Map::Instance* pkMap = Context::Globals::EditMap();
    const auto eDistrict = DistrictTypes(kDistrictDefinition.GetCollectionIndex());
    auto* pkDistrictPlot = pkMap->EditPlot(kLocation);
    auto& kBuilder = pkMap->GetImprovementBuilder();
    if (pkDistrictPlot == nullptr) {
        return false;
    }

    if (kBuilder.SetDistrictType(pkDistrictPlot, eDistrict, GetCity().GetOwner())) {
        auto* pkDistrict = CManager::EditDistrictAt(pkDistrictPlot->GetLocation());
        if (pkDistrict) {
            City::Manager::SetComplete(pkDistrict, true, true);
            RemoveDistrictProgress(pkDistrict);

            const auto& districtsXP2 = Definitions::GetDistrict_XP2Definitions();
            const auto* pkXP2DistrictInfo = districtsXP2.Find(kDistrictDefinition.GetDistrictTypeHash());
            if (pkXP2DistrictInfo && pkXP2DistrictInfo->IsCanal() && pkDistrictPlot->HasCityAttributes()) {
                pkDistrictPlot->EditCityAttributes().SetDomainValid(DomainMask::DOMAIN_MASK_SEA, true);
                Rules::Cities::Get().MarkAdjacentCitiesNavigable(pkDistrictPlot);
            }

            bool bOwnedTiles;
            if (kPlayer.GetCulture().IsCultureBombTrigger(eDistrict, &bOwnedTiles)) {
                Rules::Economic::Get().DoCultureBombAt(kLocation, bOwnedTiles);
            }

            if (kPlayer.GetMoveCapitalDistict() == eDistrict) {
                City::Manager::MoveCapital(kPlayer.GetID(), &EditCity());
            }

            Reporting::Event::Send(Reporting::Event::Type(0x6d7163b0, 0xccb6d5be),
                pkDistrict->GetComponentID(), pkDistrict->GetLocation(), int(eDistrict), 100);
            Rules::Appeal::Get().Update(pkDistrict->GetLocation());
            if (bIsProduction) {
                Reporting::Event::Send(0x3182bc8e, GetCity().GetComponentID(),
                    2, int(kDistrictDefinition.GetCollectionIndex()));
            }
            kPlayer.EditDistricts().RecomputeCost(eDistrict);

            GameCore::RevealedState eVisState = Context::Globals::GetLocalPlayerVisibility().GetRevealedState(
                pkDistrictPlot->GetLocation());
            const Configuration::Game::Instance* const pconfig = Context::Globals::GetConfiguration();
            Player::Initializer::StartingBuildings(*pconfig, kPlayer, pkDistrictPlot->GetLocation(), m_pCity.edit(), eDistrict);
            if (!Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled() &&
                eVisState != RevealedState::NOT_REVEALED) {
                Reporting::Event::Send(0x28d6ebbe, pkDistrict->GetComponentID(), int(eVisState));
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x285c730
bool BuildQueue::PreCreateCanalConnection(const GameCore::Definition::District & districtDefinition,
    const GameCore::PlotCoord & kLocation, const GameCore::PlotCoord & kCanalLocation) {
    auto* map = GameCore::Context::Globals::EditMap();
    auto* pkPlot = map->EditPlot(kLocation);
    auto* pkCanalPlot = map->EditPlot(kCanalLocation);
    if (GameCore::Rules::Cities::Get().CanHaveCanal(pkPlot, pkCanalPlot, true) &&
        GameCore::Map::Resource::Manager::CanCityAutoHarvestResource(pkPlot, GetCity(), false)) {
        auto* resourceMap = GameCore::Context::Globals::EditMap();
        auto& resourceBuilder = resourceMap->GetResourceBuilder();
        auto* plot = GameCore::Context::Globals::EditMap()->EditPlot(kLocation);
        resourceBuilder.SetResourceType(plot,
            GameCore::ResourceTypes::NO_RESOURCE, 0);
    }
    return PreCreateDistrict(districtDefinition, kLocation);
}

// Linux XP2 RVA 0x285c800
bool BuildQueue::CreateDistrict(GameCore::DistrictTypes eDistrictType,
    const GameCore::PlotCoord & kLocation, int iProgressPercentage) {
    const auto eDistrictIndex = Types::GetIndex(eDistrictType);
    const auto* pDistrictInfo = Definitions::GetDistrictDefinitions().At(uint(eDistrictIndex));
    if (pDistrictInfo && PreCreateDistrict(*pDistrictInfo, kLocation)) {
        if (iProgressPercentage >= 100) {
            if (PostCreateDistrict(*pDistrictInfo, kLocation, false)) {
                m_axDistrictProgress[int(eDistrictIndex)] = 0;
                const auto eCurrentProductionDistrict = GetCurrentProductionDistrict();
                if (eCurrentProductionDistrict != DistrictTypes(-1)) {
                    Requirements::Results kResults;
                    if (!CanZone(eCurrentProductionDistrict, kLocation, kResults, false, false, false)) {
                        PopFront();
                        CheckProduction();
                        Reporting::Event::Send(0x2842ce14,
                            GetCity().GetComponentID(), 2, -1);
                    }
                }
                return true;
            }
        } else {
            const auto* pkDistrict = GetCity().GetDistricts().GetDistrict(eDistrictIndex, false);
            if (pkDistrict) {
                int iProgress = 0;
                const int iProgressRequired = GetDistrictProductionCost(
                    eDistrictIndex, FeatureTypes(-1), ResourceTypes(-1));
                if (iProgressPercentage > 0) {
                    iProgress = iProgressRequired * 100 / iProgressPercentage;
                } else {
                    iProgressPercentage = 0;
                }
                m_axDistrictProgress[int(eDistrictIndex)] = FixedPoint(iProgress);
                Reporting::Event::Send(Reporting::Event::Type(0x6d7163b0, 0xccb6d5be),
                    pkDistrict->GetComponentID(), kLocation, int(eDistrictIndex), iProgressPercentage);
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x285c5b0
void BuildQueue::RemoveDistrictProgress(GameCore::District::Instance * pkDistrict) {
    if (pkDistrict) {
        const auto districtType = pkDistrict->GetType();
        if (pkDistrict->GetPlot()) {
            if (m_aiZoningPlot[int(districtType)] == pkDistrict->GetPlot()->GetIndex()) {
                const auto eDistrict = pkDistrict->GetType();
                if (pkDistrict->GetPlot()) {
                    if (pkDistrict->GetPlot()->GetIndex() == GetZoningPlot(eDistrict)) {
                        // Linux XP2 RVA 0x285e930
                        auto kMatchNextPillaged = [eDistrict, pkDistrict](
                            const GameCore::District::Instance * pkCandidate) {
                            if (pkCandidate == pkDistrict) return false;
                            if (pkCandidate->GetType() != eDistrict) return false;
                            return pkCandidate->IsPillaged();
                        };
                        auto* pkNextDistrict = EditCity().EditDistricts().EditNext(kMatchNextPillaged, 0);
                        if (pkNextDistrict) {
                            const int percent = 100 - Context::Globals::GetParameters()
                                ->PILLAGE_BUILDING_REPAIR_PERCENT();
                            SetDistrictPercentComplete(eDistrict, percent);
                            SetZoningPlot(eDistrict, pkNextDistrict->GetPlot()->GetIndex());
                        } else {
                            m_axDistrictProgress[int(districtType)] = 0;
                            m_aiZoningPlot[int(districtType)] = -1;
                        }
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x285ca20
bool BuildQueue::JustRemoveDistrict(GameCore::DistrictTypes eDistrict) {
    bool removed = false;

    const auto districtIndex = GameCore::Types::GetIndex(eDistrict);
    if (districtIndex != GameCore::DistrictTypes(-1)) {
        auto* district = EditCity().EditDistricts().EditDistrict(districtIndex);
        if (district && !district->IsComplete()) {
            RemoveDistrictProgress(district);
            EditCity().EditDistricts().Destroy(district);
        }

        int index = 0;
        for (auto node = Begin(); node != End();) {
            if (node->GetOrderType() == OrderTypes::ORDER_ZONE && node->GetDistrictType() == districtIndex) {
                removed = true;
                if (index == 0) JustPopFront();
                else RemoveAt(index);

                if (!GetCity().IsDelayedDeath()) {
                    Reporting::Event::Send(0x2842ce14, GetCity().GetComponentID(), 2, -1);
                    if (GetQueue().GetSize() == 0) {
                        Reporting::Event::Send(0x92492f56, GetCity().GetComponentID(),
                            0x6f471c0c);
                    } else {
                        Reporting::Event::Send(0x92492f56, GetCity().GetComponentID(),
                            0x2b00ae42, index);
                    }
                }
                node = Begin();
                index = 0;
            } else {
                ++index;
                ++node;
            }
        }

        CheckProduction();
    }
    return removed;
}

// Linux XP2 RVA 0x285cc30
bool BuildQueue::RemoveDistrict(GameCore::DistrictTypes eDistrict) {
    const bool removed = JustRemoveDistrict(eDistrict);
    if (removed) DoNewFrontCheck();
    return removed;
}

// Linux XP2 RVA 0x285ccc0
void BuildQueue::OnDistrictRemoved(GameCore::District::Instance * pkDistrict) {
    if (pkDistrict) {
        if (pkDistrict->IsComplete()) {
            RemoveDistrictBuildings(pkDistrict);
            RemoveDistrictDependentBuildings(pkDistrict->GetType());
            RemoveDistrictProgress(pkDistrict);
        } else {
            RemoveDistrict(pkDistrict);
        }
    }
}

// Linux XP2 RVA 0x285cd30
GameCore::DistrictTypes BuildQueue::GetRequiredDistrict(GameCore::BuildingTypes eBuildingType) {
    const auto* def = Definitions::GetBuildingDefinitions().At(uint(eBuildingType));
    const auto* district = def ? def->GetPrereqDistrictReference() : nullptr;
    return district ? DistrictTypes(district->GetCollectionIndex()) : DistrictTypes::NO_DISTRICT;
}

// Linux XP2 RVA 0x285cd70
int BuildQueue::OnDistrictPillagedStateChanged(GameCore::District::Instance * pkDistrict) {
    if (pkDistrict) {
        const auto districtType = pkDistrict->GetType();
        if (pkDistrict->IsPillaged()) {
            const int percent = 100 - Context::Globals::GetParameters()->PILLAGE_BUILDING_REPAIR_PERCENT();
            if (GetZoningPlot(districtType) == -1) {
                SetDistrictPercentComplete(districtType, percent);
                SetZoningPlot(districtType, pkDistrict->GetPlot()->GetIndex());
            }
            return percent;
        }
        RemoveDistrictProgress(pkDistrict);
        return 100;
    }
    return 0;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x285ce10
void GameCore::City::BuildQueue::RestoreVisualState() {}

// Linux XP2 RVA 0x285ce20
void GameCore::City::BuildQueue::RestoreVisibility() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x285ce30
AutoVariableString BuildQueue::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eYield=%i, m_xRiverDistrictProductionMultiplier=%i, m_xRiverWonderProductionMultiplier=%i, m_xProductionOverflow=%i",
        m_eYield, m_xRiverDistrictProductionMultiplier.AsInt(),
        m_xRiverWonderProductionMultiplier.AsInt(), m_xProductionOverflow.AsInt());
    text += ", m_axBuildingProductionModifier=";
    text << m_xBuildingProductionModifier.AsInt();
    text += ", m_xBuildingNonWonderProductionModifier=";
    text << m_xBuildingNonWonderProductionModifier.AsInt();
    text += ", m_xCityUnitProductionMultiplier=";
    text << m_xCityUnitProductionModifier.AsInt();
    text += ", m_xDistrictProductionModifier=";
    text << m_xDistrictProductionModifier.AsInt();
    text += ", m_xAdjacentCityRiverBuildingProductionMultiplier=";
    text << m_xAdjacentCityRiverBuildingProductionMultiplier.AsInt();
    text += ", m_xAdjacentCityRiverDistrictProductionMultiplier=";
    text << m_xAdjacentCityRiverDistrictProductionMultiplier.AsInt();
    text += ", m_xCorpsArmyDiscount";
    text << m_axCorpsArmyDiscount;
    text += ", m_bIgnoreStrategicResourceRequirements";
    text << m_bIgnoreStrategicResourceRequirements;
    text += ", m_xStrategicResourceRequirementModifier";
    text << m_xStrategicResourceRequirementModifier.AsInt();
    text += ", m_xWonderProductionMultiplier=";
    text << m_xWonderProductionMultiplier;
    text += ", m_axBuildingProgress=";
    text << m_axBuildingProgress;
    text += ", m_aiConstructionPlot=";
    text << m_aiConstructionPlot;
    text += ", m_axUnitProgress=";
    text << m_axUnitProgress;
    text += ", m_axDistrictProgress=";
    text << m_axDistrictProgress;
    text += ", m_axProjectProgress=";
    text << m_axProjectProgress;
    text += ", m_aiZoningPlot=";
    text << m_aiZoningPlot;
    text += ", m_axBuildingProductionMultiplier=";
    text << m_axBuildingProductionMultiplier;
    text += ", m_axUnitProductionMultiplier=";
    text << m_axUnitProductionMultiplier;
    text += ", m_axDistrictProductionMultiplier=";
    text << m_axDistrictProductionMultiplier;
    text += ", m_axProjectProductionMultiplier=";
    text << m_axProjectProductionMultiplier;
    text += ", m_aiExtraUnitCopy=";
    text << m_aiExtraUnitCopy;
    text += ", m_axDistrictAdjacentNaturalWonderProductionModifier=";
    text << m_axDistrictAdjacentNaturalWonderProductionModifier;
    text += ", m_axWonderAdjacentNaturalWonderProductionModifier=";
    text << m_axWonderAdjacentNaturalWonderProductionModifier;
    text += ", m_abFeaturesValidWonders=";
    text << m_abFeaturesValidWonders;
    text += ", m_aFeatureOverrides=";
    text << m_aFeatureOverrides;
    text += ", m_uiPreviousProductionTypeHash";
    text << m_uiPreviousProductionTypeHash;
    text += ", BuildQueueOperations=";
    text += BuildQueueType::toString();
    return text;
}

// Linux XP2 RVA 0x285d290
uint BuildQueue::GetConstructionLocationListSize() const {
    return m_aiConstructionPlot.size();
}

// Linux XP2 RVA 0x285d2a0
uint BuildQueue::GetConstructionLocationList(short * pkBuffer, uint uiBufferSize) const {
    if (pkBuffer) {
        const uint count = uiBufferSize < m_aiConstructionPlot.size() ? uiBufferSize : m_aiConstructionPlot.size();
        if (count) std::memcpy(pkBuffer, m_aiConstructionPlot.data(), count * sizeof(short));
        return count;
    }
    return m_aiConstructionPlot.size();
}

// Linux XP2 RVA 0x285d300
uint BuildQueue::GetUnitListSize() const {
    return m_axUnitProgress.size();
}

// Linux XP2 RVA 0x285d310
void BuildQueue::GetUnitsProgress(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    for (uint i = 0; i < uiBufferSize && i < m_axUnitProgress.size(); ++i)
        *pkBuffer++ = GetProgress(UnitTypes(i));
}

// Linux XP2 RVA 0x285d370
void BuildQueue::GetUnitsCost(int * pkBuffer, uint uiBufferSize) const {
    if (pkBuffer) {
        for (uint i = 0; i < uiBufferSize && i < m_axUnitProgress.size(); ++i)
            *pkBuffer++ = GetUnitProductionCost(UnitTypes(i), MilitaryFormationTypes::STANDARD_MILITARY_FORMATION);
    }
}

// Linux XP2 RVA 0x285d3d0
void BuildQueue::GetUnitsCorpsCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    for (uint i = 0; i < uiBufferSize && i < m_axUnitProgress.size(); ++i)
        *pkBuffer++ = GetUnitCorpsProductionCost(UnitTypes(i));
}

// Linux XP2 RVA 0x285d430
void BuildQueue::GetUnitsArmyCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    for (uint i = 0; i < uiBufferSize && i < m_axUnitProgress.size(); ++i)
        *pkBuffer++ = GetUnitArmyProductionCost(UnitTypes(i));
}

// Linux XP2 RVA 0x285d490
void BuildQueue::GetUnitsResourceCost(int * pkBuffer, uint uiBufferSize) const {
    if (pkBuffer) {
        const auto & kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
        const auto & kPlayerUnits = kPlayer.GetUnits();
        (void)kPlayerUnits;
        for (uint i = 0; i < uiBufferSize && i < m_axUnitProgress.size(); ++i) {
            *pkBuffer = GetUnitResourceCost(UnitTypes(i), MilitaryFormationTypes::STANDARD_MILITARY_FORMATION);
            ++pkBuffer;
        }
    }
}

// Linux XP2 RVA 0x285d510
void BuildQueue::GetUnitsCorpsResourceCost(int * pkBuffer, uint uiBufferSize) const {
    if (pkBuffer) {
        const auto & kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
        const auto & kPlayerUnits = kPlayer.GetUnits();
        (void)kPlayerUnits;
        for (uint i = 0; i < uiBufferSize && i < m_axUnitProgress.size(); ++i) {
            *pkBuffer = GetUnitResourceCost(UnitTypes(i), MilitaryFormationTypes::CORPS_MILITARY_FORMATION);
            ++pkBuffer;
        }
    }
}

// Linux XP2 RVA 0x285d5a0
void BuildQueue::GetUnitsArmyResourceCost(int * pkBuffer, uint uiBufferSize) const {
    if (pkBuffer) {
        const auto & kPlayer = Context::Globals::GetPlayer(GetCity().GetOwner());
        const auto & kPlayerUnits = kPlayer.GetUnits();
        (void)kPlayerUnits;
        for (uint i = 0; i < uiBufferSize && i < m_axUnitProgress.size(); ++i) {
            *pkBuffer = GetUnitResourceCost(UnitTypes(i), MilitaryFormationTypes::ARMY_MILITARY_FORMATION);
            ++pkBuffer;
        }
    }
}

// Linux XP2 RVA 0x285d630
uint BuildQueue::GetBuildingListSize() const {
    return m_axBuildingProgress.size();
}

// Linux XP2 RVA 0x285d640
void BuildQueue::GetBuildingsProgress(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    for (uint i = 0; i < uiBufferSize && i < m_axBuildingProgress.size(); ++i)
        *pkBuffer++ = GetProgress(BuildingTypes(i));
}

// Linux XP2 RVA 0x285d6a0
void BuildQueue::GetBuildingsCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    for (uint i = 0; i < uiBufferSize && i < m_axBuildingProgress.size(); ++i)
        *pkBuffer++ = GetBuildingProductionCost(BuildingTypes(i), FeatureTypes(-1), ResourceTypes(-1));
}

// Linux XP2 RVA 0x285d700
uint BuildQueue::GetDistrictListSize() const {
    return m_axDistrictProgress.size();
}

// Linux XP2 RVA 0x285d710
void BuildQueue::GetDistrictsProgress(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    for (uint i = 0; i < uiBufferSize && i < m_axDistrictProgress.size(); ++i)
        *pkBuffer++ = GetProgress(DistrictTypes(i));
}

// Linux XP2 RVA 0x285d770
void BuildQueue::GetDistrictsCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    for (uint i = 0; i < uiBufferSize && i < m_axDistrictProgress.size(); ++i)
        *pkBuffer++ = GetDistrictProductionCost(DistrictTypes(i), FeatureTypes(-1), ResourceTypes(-1));
}

// Linux XP2 RVA 0x285d7d0
uint BuildQueue::GetProjectListSize() const {
    return m_axProjectProgress.size();
}

// Linux XP2 RVA 0x285d7e0
void BuildQueue::GetProjectsProgress(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    for (uint i = 0; i < uiBufferSize && i < m_axProjectProgress.size(); ++i)
        *pkBuffer++ = GetProgress(ProjectTypes(i));
}

// Linux XP2 RVA 0x285d840
void BuildQueue::GetProjectsCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    for (uint i = 0; i < uiBufferSize && i < m_axProjectProgress.size(); ++i)
        *pkBuffer++ = GetProjectProductionCost(ProjectTypes(i));
}

// Linux XP2 RVA 0x285d8a0
bool BuildQueue::CanProduce(GameCore::HashID eProductionHash, bool bIsExclusionTest,
    const GameCore::PlotCoord & kLocation, GameCore::City::Operations::ResultsType * pkResults) const {
    if (GetCity().IsDelayedDeath()) return false;

    GameCore::City::Operations::Request request;
    {
        const auto& definitions = Definitions::GetBuildingDefinitions();
        const auto* pDefinition = definitions.Find(eProductionHash);
        if (pDefinition) {
            GameCore::City::Operations::Build::MakeRequest(
                BuildingTypes(pDefinition->GetCollectionIndex()), kLocation, &request);
            return GameCore::City::Operations::Manager::Edit().CanStart(
                m_pCity.get(), request, bIsExclusionTest, pkResults);
        }
    }
    {
        const auto& definitions = Definitions::GetUnitDefinitions();
        const auto* pDefinition = definitions.Find(eProductionHash);
        if (pDefinition) {
            GameCore::City::Operations::Build::MakeRequest(
                UnitTypes(pDefinition->GetCollectionIndex()), &request);
            return GameCore::City::Operations::Manager::Edit().CanStart(
                m_pCity.get(), request, bIsExclusionTest, pkResults);
        }
    }
    {
        const auto& definitions = Definitions::GetDistrictDefinitions();
        const auto* pDefinition = definitions.Find(eProductionHash);
        if (pDefinition) {
            GameCore::City::Operations::Build::MakeRequest(
                DistrictTypes(pDefinition->GetCollectionIndex()), kLocation, &request);
            return GameCore::City::Operations::Manager::Edit().CanStart(
                m_pCity.get(), request, bIsExclusionTest, pkResults);
        }
    }
    {
        const auto& definitions = Definitions::GetProjectDefinitions();
        const auto* pDefinition = definitions.Find(eProductionHash);
        if (pDefinition) {
            GameCore::City::Operations::Build::MakeRequest(
                ProjectTypes(pDefinition->GetCollectionIndex()), &request);
            return GameCore::City::Operations::Manager::Edit().CanStart(
                m_pCity.get(), request, bIsExclusionTest, pkResults);
        }
    }
    return false;
}

// Linux XP2 RVA 0x285dae0
bool BuildQueue::CanProduce(const GameCore::City::Operations::Request & kRequest,
    bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const {
    if (GetCity().IsDelayedDeath()) return false;

    const auto* const pkRequestParameters = GameCore::City::Operations::Build::GetParameters(kRequest);
    if (kRequest.eDirective == uint(OrderTypes::ORDER_CONSTRUCT)) {
        const auto* pDefinition = Definitions::GetBuildingDefinitions().Find(uint(pkRequestParameters->GetBuildingType()));
        if (pDefinition)
            return GameCore::City::Operations::Manager::Edit().CanStart(
                m_pCity.get(), kRequest, bIsExclusionTest, pkResults);
    } else if (kRequest.eDirective == uint(OrderTypes::ORDER_TRAIN)) {
        const auto* pDefinition = Definitions::GetUnitDefinitions().Find(uint(pkRequestParameters->GetUnitType()));
        if (pDefinition)
            return GameCore::City::Operations::Manager::Edit().CanStart(
                m_pCity.get(), kRequest, bIsExclusionTest, pkResults);
    } else if (kRequest.eDirective == uint(OrderTypes::ORDER_ZONE)) {
        const auto* pDefinition = Definitions::GetDistrictDefinitions().Find(uint(pkRequestParameters->GetDistrictType()));
        if (pDefinition)
            return GameCore::City::Operations::Manager::Edit().CanStart(
                m_pCity.get(), kRequest, bIsExclusionTest, pkResults);
    } else if (kRequest.eDirective == uint(OrderTypes::ORDER_ADVANCE)) {
        const auto* pDefinition = Definitions::GetProjectDefinitions().Find(uint(pkRequestParameters->GetProjectType()));
        if (pDefinition)
            return GameCore::City::Operations::Manager::Edit().CanStart(
                m_pCity.get(), kRequest, bIsExclusionTest, pkResults);
    }
    return false;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x285dc00
int GameCore::City::BuildQueue::GetTurnsLeft(GameCore::HashID eProductionHash, uint eTypeModifier) const {
    {
        auto&& v_ = Definitions::GetBuildingDefinitions();
        const auto* def = v_.Find(eProductionHash);
        if (def)
            return GetTurnsLeft(BuildingTypes(def->GetCollectionIndex()), FixedPoint(0), FeatureTypes(-1), ResourceTypes(-1));
    }
    {
        auto&& v_ = Definitions::GetUnitDefinitions();
        const auto* def = v_.Find(eProductionHash);
        if (def)
            return GetTurnsLeft(UnitTypes(def->GetCollectionIndex()), MilitaryFormationTypes(eTypeModifier), FixedPoint(0));
    }
    {
        auto&& v_ = Definitions::GetDistrictDefinitions();
        const auto* def = v_.Find(eProductionHash);
        if (def)
            return GetTurnsLeft(DistrictTypes(def->GetCollectionIndex()), FeatureTypes(-1), ResourceTypes(-1), FixedPoint(0), nullptr);
    }
    {
        auto&& v_ = Definitions::GetProjectDefinitions();
        const auto* def = v_.Find(eProductionHash);
        if (def)
            return GetTurnsLeft(ProjectTypes(def->GetCollectionIndex()), FixedPoint(0));
    }
    return -1;
}

namespace GameCore::City {

// Linux XP2 RVA 0x285dd60
bool BuildQueue::HasProductionProgress(GameCore::HashID eProductionHash) const {
    const auto& buildings = Definitions::GetBuildingDefinitions();
    if (const auto* def = buildings.Find(eProductionHash))
        return HasProductionProgress(BuildingTypes(def->GetCollectionIndex()));
    const auto& units = Definitions::GetUnitDefinitions();
    if (const auto* def = units.Find(eProductionHash))
        return HasProductionProgress(UnitTypes(def->GetCollectionIndex()));
    const auto& districts = Definitions::GetDistrictDefinitions();
    if (const auto* def = districts.Find(eProductionHash))
        return HasProductionProgress(DistrictTypes(def->GetCollectionIndex()));
    const auto& projects = Definitions::GetProjectDefinitions();
    if (const auto* def = projects.Find(eProductionHash))
        return HasProductionProgress(ProjectTypes(def->GetCollectionIndex()));
    return false;
}

// Linux XP2 RVA 0x285de50
bool BuildQueue::ProductionHashToOrderType(GameCore::HashID eProductionHash, GameCore::OrderTypes * peOrderType, int * piProductionTypeIndex) {
    const auto& buildings = Definitions::GetBuildingDefinitions();
    if (const auto* def = buildings.Find(eProductionHash)) {
        if (peOrderType) *peOrderType = OrderTypes::ORDER_CONSTRUCT;
        if (piProductionTypeIndex) *piProductionTypeIndex = def->GetCollectionIndex();
        return true;
    }
    const auto& units = Definitions::GetUnitDefinitions();
    if (const auto* def = units.Find(eProductionHash)) {
        if (peOrderType) *peOrderType = OrderTypes::ORDER_TRAIN;
        if (piProductionTypeIndex) *piProductionTypeIndex = def->GetCollectionIndex();
        return true;
    }
    const auto& districts = Definitions::GetDistrictDefinitions();
    if (const auto* def = districts.Find(eProductionHash)) {
        if (peOrderType) *peOrderType = OrderTypes::ORDER_ZONE;
        if (piProductionTypeIndex) *piProductionTypeIndex = def->GetCollectionIndex();
        return true;
    }
    const auto& projects = Definitions::GetProjectDefinitions();
    if (const auto* def = projects.Find(eProductionHash)) {
        if (peOrderType) *peOrderType = OrderTypes::ORDER_ADVANCE;
        if (piProductionTypeIndex) *piProductionTypeIndex = def->GetCollectionIndex();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x285df80
bool BuildQueue::HasBeenPlaced(GameCore::HashID eProductionHash) const {
    const auto& kBuildings = Definitions::GetBuildingDefinitions();
    if (const auto* def = kBuildings.Find(eProductionHash)) {
        return HasBeenPlaced(BuildingTypes(def->GetCollectionIndex()));
    } else {
        const auto& kDistricts = Definitions::GetDistrictDefinitions();
        if (const auto* def = kDistricts.Find(eProductionHash))
            return HasBeenPlaced(DistrictTypes(def->GetCollectionIndex()));
    }
    return false;
}

// Linux XP2 RVA 0x285b610
int BuildQueue::GetConstructionPlot(GameCore::DistrictTypes eDistrict) const {
    const auto index = GameCore::Types::GetIndex(eDistrict);
    if (index != DistrictTypes::NO_DISTRICT) return GetZoningPlot(index);
    return -1;
}

// Linux XP2 RVA 0x285e000
int BuildQueue::GetConstructionPlot(GameCore::HashID eProductionHash) const {
    if (eProductionHash.IsIndex()) return GetConstructionPlot(BuildingTypes(eProductionHash.ID));
    const auto& buildings = Definitions::GetBuildingDefinitions();
    if (const auto* def = buildings.Find(eProductionHash))
        return GetConstructionPlot(BuildingTypes(def->GetCollectionIndex()));
    const auto& districts = Definitions::GetDistrictDefinitions();
    if (const auto* def = districts.Find(eProductionHash))
        return GetZoningPlot(DistrictTypes(def->GetCollectionIndex()));
    return -1;
}

// Linux XP2 RVA 0x285e0a0
void BuildQueue::GetConstructionsAtLocation(int iPlotIndex, GameCore::City::BuildingTypeArray & kConstructions) const {
    int index = 0;
    for (auto plot : m_aiConstructionPlot) {
        if (plot == iPlotIndex) kConstructions.push_back(BuildingTypes(index));
        ++index;
    }
}

// Linux XP2 RVA 0x285e120
GameCore::DistrictTypes BuildQueue::GetDistrictZonedAtLocation(int iPlotIndex) const {
    for (const auto* def : Definitions::GetDistrictDefinitions())
        if (GetZoningPlot(DistrictTypes(def->GetCollectionIndex())) == iPlotIndex)
            return DistrictTypes(def->GetCollectionIndex());
    return DistrictTypes::NO_DISTRICT;
}

// Linux XP2 RVA 0x284c5d0
bool BuildQueue::Write(::Serialization::OStream & saveTo,
                       const GameCore::City::BuildQueueNode & kNode) const {
    saveTo << CurrentVersion;

    saveTo << static_cast<Operations::Types::TypeHash>(0x2c0f4a46u);
    ::Serialization::operator<<(saveTo, kNode.eDirective);
    saveTo << kNode.iFlags;

    if (kNode.eDirective == GameCore::OrderTypes::ORDER_CONSTRUCT) {
        ::Serialization::operator<<(saveTo, kNode.GetBuildingType());
    } else if (kNode.eDirective == GameCore::OrderTypes::ORDER_TRAIN) {
        ::Serialization::operator<<(saveTo, kNode.GetUnitType());
        ::Serialization::operator<<(saveTo, kNode.GetMilitaryFormationType());
    } else if (kNode.eDirective == GameCore::OrderTypes::ORDER_ZONE) {
        ::Serialization::operator<<(saveTo, kNode.GetDistrictType());
    } else if (kNode.eDirective == GameCore::OrderTypes::ORDER_ADVANCE) {
        ::Serialization::operator<<(saveTo, kNode.GetProjectType());
    }

    saveTo << kNode.uiModifiers;
    ::Serialization::operator<<(saveTo, kNode.kLocation);
    return true;
}

// Linux XP2 RVA 0x284d070
bool BuildQueue::Read(::Serialization::IStream & loadFrom,
                      GameCore::City::BuildQueueNode & kNode) {
    int version;
    uint typeHash;
    loadFrom >> version;
    loadFrom >> typeHash;
    ::Serialization::operator>>(loadFrom, kNode.eDirective);
    loadFrom >> kNode.iFlags;
    if (kNode.eDirective == GameCore::OrderTypes::ORDER_CONSTRUCT) {
        GameCore::BuildingTypes building;
        ::Serialization::operator>>(loadFrom, building);
        kNode.SetBuildingType(building);
    } else if (kNode.eDirective == GameCore::OrderTypes::ORDER_TRAIN) {
        GameCore::UnitTypes unit;
        ::Serialization::operator>>(loadFrom, unit);
        kNode.SetUnitType(unit);
        if (version >= 2) {
            GameCore::MilitaryFormationTypes formation;
            ::Serialization::operator>>(loadFrom, formation);
            kNode.SetMilitaryFormationType(formation);
        }
    } else if (kNode.eDirective == GameCore::OrderTypes::ORDER_ZONE) {
        GameCore::DistrictTypes district;
        ::Serialization::operator>>(loadFrom, district);
        kNode.SetDistrictType(district);
    } else if (kNode.eDirective == GameCore::OrderTypes::ORDER_ADVANCE) {
        GameCore::ProjectTypes project;
        ::Serialization::operator>>(loadFrom, project);
        kNode.SetProjectType(project);
    }
    loadFrom >> kNode.uiModifiers;
    ::Serialization::operator>>(loadFrom, kNode.kLocation);
    return true;
}

// Linux XP2 RVA 0x284dff0
GameCore::City::ProductionKind BuildQueue::GetCurrentProductionKind() const {
    ProductionKind eProductionType = static_cast<ProductionKind>(-1);
    if (GetCurrentProductionBuilding() != BuildingTypes::NO_BUILDING) eProductionType = ProductionKind::BUILDING;
    else if (GetCurrentProductionUnit() != UnitTypes::NO_UNIT) eProductionType = ProductionKind::UNIT;
    else if (GetCurrentProductionDistrict() != DistrictTypes::NO_DISTRICT) eProductionType = ProductionKind::DISTRICT;
    return eProductionType;
}

// Linux XP2 RVA 0x285e1b0
void BuildQueue::DoTurnActivate() {
    m_xProductionOverflow += m_xProductionSalvage;
    m_xProductionSalvage = 0;
    DoBuilds();
}

} // namespace GameCore::City

// Linux XP2 RVA 0x285e1f0
void GameCore::City::BuildQueue::DoTurnDeactivate() {}

// Linux XP2 RVA 0x285e200
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::FeatureOverride & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x285e250
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::BuildQueue & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::City {

GameCore::FixedPoint BuildQueue::GetProductionYield(GameCore::City::ProductionKind eProductionKind) const {
    return GetCity().GetYield(m_eYield, eProductionKind);
}

bool BuildQueue::Add(const GameCore::City::Operations::Request & kRequest) {
    return Add(kRequest, kRequest.eInsertMode, kRequest.iQueueDestinationLocation,
               kRequest.iQueueSourceLocation);
}

void BuildQueue::RemoveDistrict(GameCore::District::Instance * pkDistrict) {
    if (!pkDistrict || pkDistrict->IsComplete()) return;
    const auto type = pkDistrict->GetType();
    RemoveDistrictProgress(pkDistrict);
    EditCity().EditDistricts().Destroy(pkDistrict);
    JustRemoveDistrict(type);
}

} // namespace GameCore::City
