#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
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
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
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
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

// The legacy pillage migration uses the shared boolean vector subscript.
extern template bool& Types::Vector<bool, Types::LinearAlloc::Default<1, 0>>::operator[](size_t);

namespace Serialization {

static const int CurrentVersion = 4;

// Linux XP2 RVA 0x2884a40
OStream& operator<<(OStream& stream, const GameCore::City::Districts& value) {
    GameCore::Definitions::GetDistrictDefinitions();
    stream << CurrentVersion;
    stream << value.m_kDistricts;
    stream << value.m_iExtraDistricts;
    return stream;
}

// Linux XP2 RVA 0x2884a90
IStream& operator>>(IStream& stream, GameCore::City::Districts& value) {
    const auto& definitions = GameCore::Definitions::GetDistrictDefinitions();
    value.InitializeLists();

    int version;
    stream >> version;
    stream >> value.m_kDistricts;
    ReadVersioned(stream, value.m_iExtraDistricts, version, 2, 0);

    if (version == 3) {
        Types::Vector<bool, Types::LinearAlloc::Default<1, 0>> pillaged;
        const int districtCount =
            GameCore::Definitions::GetDistrictDefinitions().GetCount();
        pillaged.clear();
        pillaged.resize(districtCount, false);
        ReadIndexHashArrayVersioned(stream, pillaged.begin(), definitions,
                                    version, 3, false);

        auto& districts = value.EditPlayer().EditDistricts();
        for (GameCore::City::Districts::DistrictIDList::const_iterator it = value.m_kDistricts.begin();
             it != value.m_kDistricts.end(); ++it) {
            auto* district = districts.Find(*it);
            if (district)
                district->SetPillaged(pillaged[static_cast<std::size_t>(district->GetType())]);
        }
    }
    return stream;
}

} // namespace Serialization

#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2Value.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/DistrictPopulationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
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
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Appeal/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Reconstruction/src/Localization/Functions.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x2884cb0
Districts::~Districts() { DestroyAll(); }

// Linux XP2 RVA 0x2884c70
Districts::Districts() : m_pCity(nullptr) {}

// Linux XP2 RVA 0x2884d90
void Districts::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
    m_iExtraDistricts = 0;
    InitializeLists();
}

// Linux XP2 RVA 0x28850e0
void Districts::RemoveDistrict(GameCore::DistrictTypes eDistrictType) {
    RemoveDistrict(EditDistrict(eDistrictType));
}

// Linux XP2 RVA 0x28852c0
GameCore::District::Instance * Districts::Find(GameCore::IDType id) const {
    return GetOwnerDistricts().Find(id);
}

// Linux XP2 RVA 0x2885930
bool Districts::IsComplete(const GameCore::District::Instance * pkDistrict) const {
    if (pkDistrict) return pkDistrict->IsComplete();
    return false;
}

// Linux XP2 RVA 0x2885980
bool Districts::IsPillaged(const GameCore::District::Instance * pkDistrict) const {
    if (pkDistrict) return pkDistrict->IsPillaged();
    return false;
}

// Linux XP2 RVA 0x2886100
bool Districts::HasPrereqDistrict(GameCore::DistrictTypes eDistrictType) const {
    return GetPrereqDistrictPlotID(eDistrictType) != -1;
}

// Linux XP2 RVA 0x28863c0
const GameCore::District::Instance * Districts::GetDistrictByID(GameCore::Player::ComponentID::IDType id) const {
    return GetOwnerDistricts().Find(id);
}

// Linux XP2 RVA 0x28863e0
GameCore::District::Instance * Districts::EditDistrictByID(GameCore::Player::ComponentID::IDType id) {
    return EditOwnerDistricts().Find(id);
}

// Linux XP2 RVA 0x2885620
int Districts::GetNumAllowedDistricts() const {
    const int required = Context::Globals::GetParameters()->DISTRICT_POPULATION_REQUIRED_PER();
    if (required < 1) return 1;
    return (required + GetCity().GetPopulation() - 1) / required + m_iExtraDistricts;
}

// Linux XP2 RVA 0x2885870
bool Districts::IsComplete(GameCore::DistrictTypes eDistrictType, GameCore::PlotCoord kLocation) const {
    if (GameCore::Types::GetIndex(eDistrictType) == DistrictTypes::NO_DISTRICT) return false;
    const auto* district = GetDistrictAt(kLocation);
    if (district) return district->IsComplete();
    return false;
}

// Linux XP2 RVA 0x2885940
bool Districts::IsPillaged(GameCore::DistrictTypes eDistrictType, GameCore::PlotCoord kLocation) const {
    if (GameCore::Types::GetIndex(eDistrictType) == DistrictTypes::NO_DISTRICT) return false;
    const auto* district = GetDistrictAt(kLocation);
    if (district) return IsPillaged(district);
    return false;
}

// Linux XP2 RVA 0x2886000
bool Districts::IsContaminated(const GameCore::District::Instance * pkDistrict) const {
    if (pkDistrict) {
        const int turnsRemaining = Game::Fallout::Manager::Get().GetFalloutTurnsRemaining(
            pkDistrict->GetPlot()->GetIndex());
        if (turnsRemaining > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x28861c0
bool Districts::HasPrereqDistrictAt(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation) const {
    return HasPrereqDistrictAt(eDistrictType, Context::Globals::GetMap()->GetPlotIndex(kLocation));
}

// Linux XP2 RVA 0x2884f30
void Districts::Destroy(GameCore::District::Instance * pkDistrict) {
    if (!pkDistrict) return;

    pkDistrict->MarkForDelete();
    Reporting::Event::Send(0xfdf12323u, pkDistrict->GetComponentID(),
        pkDistrict->GetLocation(), 0, 0);

    auto& player = EditPlayer();
    if (!Context::Globals::IsShuttingDown()) {
        player.GetSignals().OnDistrictDestroyed.Dispatch(pkDistrict);
        if (auto* game = Context::Globals::GetGame())
            game->GetSignals().OnDistrictDestroyed.Dispatch(pkDistrict);
    }

    CManager::EditAttributes(pkDistrict->GetLocation()).SetDistrict(0xffffffffu);

    const auto* districtXP2 = Definitions::GetDistrict_XP2Definitions().Find(pkDistrict->GetTypeHash());
    if (districtXP2 && districtXP2->IsCanal()) {
        auto* plot = Context::Globals::EditMap()->EditPlot(pkDistrict->GetLocation());
        if (plot->HasCityAttributes())
            plot->EditCityAttributes().SetDomainValid(GameCore::DomainMask::DOMAIN_MASK_SEA, false);
    }

    const auto id = pkDistrict->GetID();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        if (*it == id) {
            m_kDistricts.erase(it);
            break;
        }
    }

    pkDistrict->GetType();
    player.EditDistricts().Destroy(pkDistrict);
}

// Linux XP2 RVA 0x2885c00
void Districts::SetPillaged(GameCore::District::Instance * pkDistrict, bool bPillaged,
    GameCore::PlayerTypes ePillagingPlayerForNotification, GameCore::CityTransferTypes eByCityTransferType) {
    if (!pkDistrict) return;

    const auto districtType = pkDistrict->GetType();
    pkDistrict->SetPillaged(bPillaged);

    auto&& r_ = Definitions::GetDistrictDefinitions();
    const auto* district = r_.Find(static_cast<uint>(districtType));
    const auto* districtXP2 = district
        ? Definitions::GetDistrict_XP2Definitions().Find(district->GetDistrictTypeHash())
        : nullptr;
    const bool isCanal = districtXP2 && districtXP2->IsCanal();

    const int percent = EditCity().EditBuildQueue().OnDistrictPillagedStateChanged(pkDistrict);
    if (bPillaged) {
        if (isCanal) {
            Context::Globals::EditMap()->EditPlot(pkDistrict->GetLocation())
                ->EditCityAttributes().SetDomainValid(GameCore::DomainMask::DOMAIN_MASK_SEA, false);
        }

        if (Context::Globals::GetGame() && eByCityTransferType == GameCore::CityTransferTypes(-1))
            Context::Globals::GetGame()->GetSignals().OnDistrictPillaged.Dispatch(pkDistrict);

        if (ePillagingPlayerForNotification != GameCore::PlayerTypes::NO_PLAYER) {
            auto& player = Context::Globals::GetPlayer(ePillagingPlayerForNotification);
            const auto* notificationDistrict = r_.At(static_cast<uint>(districtType));
            if (notificationDistrict) {
                auto message = Localization::Lookup("LOC_NOTIFICATION_DISTRICT_PILLAGED_MESSAGE");
                auto summary = Localization::Lookup("LOC_NOTIFICATION_DISTRICT_PILLAGED_SUMMARY");
                summary << notificationDistrict->GetName();
                summary << GetCity().GetName();
                summary << player.GetCivilizationDescription();
                Reporting::Notification::Send(GetCity().GetOwner(),
                    0xcfc1e1c, pkDistrict->GetLocation(), message, summary);
            }
        }
    } else {
        if (isCanal) {
            Context::Globals::EditMap()->EditPlot(pkDistrict->GetLocation())
                ->EditCityAttributes().SetDomainValid(GameCore::DomainMask::DOMAIN_MASK_SEA, true);
        }

        Game::Fallout::Manager::GetInstance().RemoveFallout(pkDistrict->GetPlot()->GetIndex());

        if (Context::Globals::GetGame() && eByCityTransferType == GameCore::CityTransferTypes(-1))
            Context::Globals::GetGame()->GetSignals().OnDistrictRepaired.Dispatch(pkDistrict);
    }

    Reporting::Event::Send(Reporting::Event::Type(0x6d7163b0u, 0x51330671u), pkDistrict->GetComponentID(),
        pkDistrict->GetLocation(), static_cast<int>(districtType), percent);
    Rules::Appeal::Get().Update(pkDistrict->GetLocation());
}

// Linux XP2 RVA 0x2884cf0
void Districts::DestroyAll() {
    if (m_pCity != nullptr) {
        auto& owner = EditOwnerDistricts();
        while (m_kDistricts.size()) {
            if (auto* district = owner.Find(m_kDistricts.back())) Destroy(district);
            else m_kDistricts.pop_back();
        }
    }
}

// Linux XP2 RVA 0x2885b20
void Districts::SetPillaged(GameCore::DistrictTypes eDistrictType, GameCore::PlotCoord kLocation, bool bPillaged, GameCore::PlayerTypes ePillagingPlayerForNotification, GameCore::CityTransferTypes eByCityTransferType) {
    if (Types::GetIndex(eDistrictType) == DistrictTypes::NO_DISTRICT) return;
    if (auto* district = EditDistrictAt(kLocation))
        SetPillaged(district, bPillaged, ePillagingPlayerForNotification, eByCityTransferType);
}

// Linux XP2 RVA 0x28869c0
GameCore::City::Districts::MatchNextFunction Districts::GetMatchPillaged() const {
    return [this](const District::Instance* district) { return IsPillaged(district); };
}

// Linux XP2 RVA 0x28864a0
const GameCore::District::Instance * Districts::GetNext(GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex) const {
    const auto& owner = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts();
    const GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && kFunc(district)) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2886570
const GameCore::District::Instance * Districts::GetNext(GameCore::DistrictTypes eDistrictType, GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex) const {
    const auto& owner = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts();
    const GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetType() == eDistrictType && kFunc(district)) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2886660
const GameCore::District::Instance * Districts::GetNext(GameCore::DistrictTypes eDistrictType, uint uiWantIndex) const {
    const GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts().Find(*it);
        if (district && district->GetType() == eDistrictType) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2886730
GameCore::District::Instance * Districts::EditNext(GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex) {
    const auto& owner = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts();
    GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && kFunc(district)) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2886800
GameCore::District::Instance * Districts::EditNext(GameCore::DistrictTypes eDistrictType, GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex) {
    const auto& owner = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts();
    GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetType() == eDistrictType && kFunc(district)) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x28868f0
GameCore::District::Instance * Districts::EditNext(GameCore::DistrictTypes eDistrictType, uint uiWantIndex) {
    GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts().Find(*it);
        if (district && district->GetType() == eDistrictType) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2886400
const GameCore::District::Instance * Districts::GetDistrictByIndex(uint uiIndex) const {
    if (uiIndex < m_kDistricts.size()) return GetOwnerDistricts().Find(m_kDistricts.at(uiIndex));
    return nullptr;
}

// Linux XP2 RVA 0x2886450
GameCore::District::Instance * Districts::EditDistrictByIndex(uint uiIndex) {
    if (uiIndex < m_kDistricts.size()) return EditOwnerDistricts().Find(m_kDistricts.at(uiIndex));
    return nullptr;
}

// Linux XP2 RVA 0x28858b0
const GameCore::District::Instance * Districts::GetDistrictAt(const GameCore::PlotCoord & kLocation) const {
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && kLocation == district->GetLocation()) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2885b80
GameCore::District::Instance * Districts::EditDistrictAt(const GameCore::PlotCoord & kLocation) {
    auto& owner = EditOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && kLocation == district->GetLocation()) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28862a0
const GameCore::District::Instance * Districts::GetDistrictAt(int iPlotIndex) const {
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && Context::Globals::GetMap()->GetPlotIndex(district->GetLocation()) == iPlotIndex) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2886330
GameCore::District::Instance * Districts::EditDistrictAt(int iPlotIndex) {
    auto& owner = EditOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && Context::Globals::GetMap()->GetPlotIndex(district->GetLocation()) == iPlotIndex) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2885990
bool Districts::AreAllPillaged(GameCore::DistrictTypes eDistrictType) const {
    bool found = false;
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetCityID() == GetCity().GetID() && district->GetType() == eDistrictType) {
            found = true;
            if (!district->IsPillaged()) return false;
        }
    }
    return found;
}

// Linux XP2 RVA 0x2885230
GameCore::District::Instance * Districts::EditDistrict(GameCore::DistrictTypes eDistrictType) {
    const auto index = Types::GetIndex(eDistrictType);
    if (index != DistrictTypes::NO_DISTRICT) {
        auto& owner = EditOwnerDistricts();
        for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
            auto* district = owner.Find(*it);
            if (district && district->GetType() == index) return district;
        }
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28852f0
const GameCore::District::Instance * Districts::GetDistrict(GameCore::DistrictTypes eDistrictType, bool bAllowReplacements) const {
    const auto index = Types::GetIndex(eDistrictType);
    if (index != DistrictTypes::NO_DISTRICT) {
        auto& owner = GetOwnerDistricts();
        for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
            auto* district = owner.Find(*it);
            if (!district || district->GetType() == index ||
                (bAllowReplacements && Rules::Districts::Get().AreSameOrReplacement(district->GetType(), index))) return district;
        }
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2885790
bool Districts::HasDistrict(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const {
    eDistrictType = Types::GetIndex(eDistrictType);
    if (eDistrictType != DistrictTypes::NO_DISTRICT) {
        auto& owner = GetOwnerDistricts();
        for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
            auto* district = owner.Find(*it);
            if (!district) return false;
            if (district->GetType() == eDistrictType) {
                if (!bMustBeComplete || district->IsComplete()) return true;
            } else if (bAllowReplacements &&
                       Rules::Districts::Get().AreSameOrReplacement(district->GetType(), eDistrictType)) {
                if (!bMustBeComplete || district->IsComplete()) return true;
            }
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2885670
int Districts::GetNumDistrictsOfType(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const {
    int count = 0;
    const auto index = Types::GetIndex(eDistrictType);
    if (index != DistrictTypes::NO_DISTRICT) {
        auto& owner = GetOwnerDistricts();
        for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
            auto* district = owner.Find(*it);
            if (!district || (bMustBeComplete && !district->IsComplete())) continue;
            if (district->GetType() == index) {
                ++count;
            } else if (bAllowReplacements) {
                count += Rules::Districts::Get().AreSameOrReplacement(district->GetType(), index);
            }
        }
        return count;
    }
    return count;
}

// Linux XP2 RVA 0x28854e0
int Districts::GetNumDistricts(bool bIgnoreInternal, bool bMustBeComplete, bool bMustHavePopulationRequirement, bool bMustBeSpecialty, bool bNotPillaged) const {
    int count = 0;
    const auto& definitions = Definitions::GetDistrictDefinitions();
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (!district) continue;
        if (bIgnoreInternal && definitions.At(uint(district->GetType()))->IsInternalOnly()) continue;
        if (bMustBeComplete && !district->IsComplete()) continue;
        if (bMustHavePopulationRequirement && !definitions.At(uint(district->GetType()))->IsRequiresPopulation()) continue;
        if (bMustBeSpecialty && !district->IsSpecialty()) continue;
        if (bNotPillaged && district->IsPillaged()) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x28853c0
int Districts::GetPrereqDistrictPlotID(GameCore::DistrictTypes eDistrictType) const {
    const auto index = Types::GetIndex(eDistrictType);
    if (index != DistrictTypes::NO_DISTRICT) {
        auto& owner = GetOwnerDistricts();
        for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
            auto* district = owner.Find(*it);
            if (district && district->IsComplete() && Rules::Districts::Get().AreSameOrReplacement(district->GetType(), index))
                return district->GetPlot()->GetIndex();
        }
        return -1;
    }
    return -1;
}

// Linux XP2 RVA 0x2886110
bool Districts::HasPrereqDistrictAt(GameCore::DistrictTypes eDistrictType, int iPlotIndex) const {
    const auto index = Types::GetIndex(eDistrictType);
    if (index != DistrictTypes::NO_DISTRICT) {
        auto& owner = GetOwnerDistricts();
        for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
            auto* district = owner.Find(*it);
            if (district && Rules::Districts::Get().AreSameOrReplacement(district->GetType(), index) &&
                district->GetPlot()->GetIndex() == iPlotIndex) return true;
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2885f70
bool Districts::IsContaminated(GameCore::DistrictTypes eDistrictType) const {
    const auto index = Types::GetIndex(eDistrictType);
    if (index != DistrictTypes::NO_DISTRICT) {
        auto& owner = GetOwnerDistricts();
        for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
            auto* district = owner.Find(*it);
            if (district && district->GetType() == index && IsContaminated(district)) return true;
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2886040
bool Districts::IsOccupiedByEnemy(GameCore::DistrictTypes eDistrictType) const {
    const auto index = Types::GetIndex(eDistrictType);
    if (index == DistrictTypes::NO_DISTRICT) return false;
    const auto* pkDistrict = GetDistrict(index, false);
    if (!pkDistrict) return false;
    auto& movement = Rules::Movement::Get();
    return movement.IsOccupiedByEnemy(pkDistrict->GetOwner(), pkDistrict->GetPlot()->GetIndex(), true);
}

// Linux XP2 RVA 0x28860b0
bool Districts::IsOccupiedByEnemy(const GameCore::District::Instance * pkDistrict) const {
    return !pkDistrict ? false : Rules::Movement::Get().IsOccupiedByEnemy(pkDistrict->GetOwner(), pkDistrict->GetPlot()->GetIndex(), true);
}

// Linux XP2 RVA 0x2884e10
GameCore::District::Instance * Districts::Create(GameCore::PlotCoord kLocation, GameCore::DistrictTypes eDistrictType, bool bComplete, bool bOriginalCompletion) {
    auto* district = EditOwnerDistricts().Create(kLocation, eDistrictType, m_pCity.edit());
    if (district) {
        m_kDistricts.push_back(district->GetID());
        CManager::EditAttributes(kLocation).SetDistrict(district->GetID());
        district->SetComplete(bComplete, bOriginalCompletion);
    }
    return district;
}

// Linux XP2 RVA 0x2885100
void Districts::RemoveDistrict(GameCore::District::Instance * pkDistrict) {
    if (!pkDistrict) return;
    if (!pkDistrict->IsComplete()) {
        EditCity().EditBuildQueue().OnDistrictRemoved(pkDistrict);
        return;
    }
    BuildingTypeArray buildings;
    GetCity().GetBuildings().GetBuildingsAtLocation(pkDistrict->GetPlot()->GetIndex(), buildings);
    for (auto building : buildings) EditCity().EditBuildings().RemoveBuilding(building);
    EditCity().EditBuildQueue().OnDistrictRemoved(pkDistrict);
    Destroy(pkDistrict);
}

// Linux XP2 RVA 0x28861f0
bool Districts::HasDistrictOfMilitaryDomain(GameCore::DomainTypes eDomain) const {
    const auto& definitions = Definitions::GetDistrictDefinitions();
    const auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        const auto* district = owner.Find(*it);
        if (!district || !district->IsComplete()) continue;
        const auto hash = definitions.At(uint(district->GetType()))->GetMilitaryDomainHash();
        if (Definition::Utility::NameToDomainType(int(hash)) == eDomain) return true;
    }
    return false;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2886a50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Districts & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::City {

bool Districts::AreAnyPillaged(GameCore::DistrictTypes eDistrictType) const {
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetCityID() == GetCity().GetID() &&
            district->GetType() == eDistrictType && district->IsPillaged()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2884c20
void Districts::InitializeLists() {
    Definitions::GetDistrictDefinitions().GetCount();
}

// Linux XP2 RVA 0x2884c30
GameCore::Player::Instance & Districts::EditPlayer() {
    return Player::Manager::Edit().EditPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x2884dd0
const GameCore::Player::Instance & Districts::GetPlayer() const {
    return Player::Manager::Get().GetPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x2884ed0
GameCore::Player::Districts & Districts::EditOwnerDistricts() {
    return EditPlayer().EditDistricts();
}

// Linux XP2 RVA 0x28852e0
const GameCore::Player::Districts & Districts::GetOwnerDistricts() const {
    return GetPlayer().GetDistricts();
}

// Linux XP2 RVA 0x2885490
AutoVariableString Districts::toString() const {
    AutoVariableString text("m_kDistricts=");
    text << m_kDistricts;
    return text;
}

// Linux XP2 RVA 0x28869f0
GameCore::City::Districts::MatchNextFunction Districts::GetMatchContaminated() const {
    return [this](const District::Instance* district) { return IsContaminated(district); };
}

// Linux XP2 RVA 0x2886a20
GameCore::City::Districts::MatchNextFunction Districts::GetMatchOccupiedByEnemy() const {
    return [this](const District::Instance* district) { return IsOccupiedByEnemy(district); };
}

} // namespace GameCore::City
