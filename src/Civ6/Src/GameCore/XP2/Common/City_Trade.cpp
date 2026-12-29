#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 12;

// Linux XP2 RVA 0x28c71e0
OStream& operator<<(OStream& stream, const GameCore::City::Trade& value) {
    stream << CurrentVersion;
    stream << value.m_vbConstructedTradingPosts;
    stream << value.m_iNumForeignRoutesPassingThrough;
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusToOthersForDomestic.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusToOthers.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusFromOthers.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerLocalBonusResourceForDomestic.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerLocalBonusResourceForInternational.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerDestinationLuxuryResourceForInternational.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerDestinationStrategicResourceForDomestic.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerDestinationStrategicResourceForInternational.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusForDomestic.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusForInternational.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldFromForeignRoutesPassingThrough.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerLocalLuxuryResourceForInternational.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerLocalStrategicResourceForInternational.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerMajorTradePartner.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    return stream;
}

// Linux XP2 RVA 0x28c73f0
IStream& operator>>(IStream& stream, GameCore::City::Trade& value) {
    value.InitializeLists();

    int version;
    stream >> version;
    if (version >= 2) stream >> value.m_vbConstructedTradingPosts;
    ReadVersioned(stream, value.m_iNumForeignRoutesPassingThrough, version, 3, 0);

    ReadIndexHashArrayVersioned(stream, value.m_axFlatYieldBonusToOthersForDomestic.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 10, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axFlatYieldBonusToOthers.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 4, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axFlatYieldBonusFromOthers.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 4, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerLocalBonusResourceForDomestic.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 5, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerLocalBonusResourceForInternational.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 5, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerDestinationLuxuryResourceForInternational.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 6, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerDestinationStrategicResourceForDomestic.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 7, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerDestinationStrategicResourceForInternational.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 7, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axFlatYieldBonusForDomestic.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 8, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axFlatYieldBonusForInternational.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 8, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldFromForeignRoutesPassingThrough.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 9, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerLocalLuxuryResourceForInternational.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 11, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerLocalStrategicResourceForInternational.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 11, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerMajorTradePartner.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 12, 0);
    return stream;
}

} // namespace Serialization

#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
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
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.inl"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::City {

// Linux XP2 RVA 0x28c79d0
Trade::Trade() {
    m_iNumForeignRoutesPassingThrough = 0;
    m_vbConstructedTradingPosts.resize(64, false);
}

// Linux XP2 RVA 0x28c8830
void Trade::ChangeNumForeignRoutesPassingThrough(int delta) {
    m_iNumForeignRoutesPassingThrough = std::max(0, static_cast<int>(static_cast<unsigned>(m_iNumForeignRoutesPassingThrough) + delta));
}

// Linux XP2 RVA 0x28c77e0
void Trade::InitializeLists() {
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    m_axFlatYieldBonusToOthersForDomestic.resize(count, FixedPoint(0));
    m_axFlatYieldBonusToOthers.resize(count, FixedPoint(0));
    m_axFlatYieldBonusFromOthers.resize(count, FixedPoint(0));
    m_axFlatYieldBonusForDomestic.resize(count, FixedPoint(0));
    m_axFlatYieldBonusForInternational.resize(count, FixedPoint(0));
    m_axYieldPerLocalBonusResourceForDomestic.resize(count, FixedPoint(0));
    m_axYieldPerLocalBonusResourceForInternational.resize(count, FixedPoint(0));
    m_axYieldPerDestinationLuxuryResourceForInternational.resize(count, FixedPoint(0));
    m_axYieldPerDestinationStrategicResourceForDomestic.resize(count, FixedPoint(0));
    m_axYieldPerDestinationStrategicResourceForInternational.resize(count, FixedPoint(0));
    m_axYieldFromForeignRoutesPassingThrough.resize(count, FixedPoint(0));
    m_axYieldPerLocalLuxuryResourceForInternational.resize(count, FixedPoint(0));
    m_axYieldPerLocalStrategicResourceForInternational.resize(count, FixedPoint(0));
    m_axYieldPerMajorTradePartner.resize(count, FixedPoint(0));
}

// Linux XP2 RVA 0x28c7e80
GameCore::FixedPoint Trade::GetFlatYieldBonusToOthersForDomestic(GameCore::YieldTypes eYield) const {
    if (static_cast<uint>(eYield) < m_axFlatYieldBonusToOthersForDomestic.size())
        return m_axFlatYieldBonusToOthersForDomestic[int(eYield)];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x28c7ed0
void Trade::ChangeFlatYieldBonusToOthersForDomestic(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    if (static_cast<uint>(eYield) < m_axFlatYieldBonusToOthersForDomestic.size())
        m_axFlatYieldBonusToOthersForDomestic[int(eYield)] += xDelta;
}

// Linux XP2 RVA 0x28c7f10
GameCore::FixedPoint Trade::GetFlatYieldBonusToOthers(GameCore::YieldTypes eYield) const {
    if (static_cast<uint>(eYield) < m_axFlatYieldBonusToOthers.size())
        return m_axFlatYieldBonusToOthers[int(eYield)];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x28c7f60
void Trade::ChangeFlatYieldBonusToOthers(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    if (static_cast<uint>(eYield) < m_axFlatYieldBonusToOthers.size())
        m_axFlatYieldBonusToOthers[int(eYield)] += xDelta;
}

// Linux XP2 RVA 0x28c7fa0
GameCore::FixedPoint Trade::GetFlatYieldBonusFromOthers(GameCore::YieldTypes eYield) const {
    if (static_cast<uint>(eYield) < m_axFlatYieldBonusFromOthers.size())
        return m_axFlatYieldBonusFromOthers[int(eYield)];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x28c7ff0
void Trade::ChangeFlatYieldBonusFromOthers(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    if (static_cast<uint>(eYield) < m_axFlatYieldBonusFromOthers.size())
        m_axFlatYieldBonusFromOthers[int(eYield)] += xDelta;
}

// Linux XP2 RVA 0x28c8030
GameCore::FixedPoint Trade::GetFlatYieldBonusForDomestic(GameCore::YieldTypes eYield) const {
    if (static_cast<uint>(eYield) < m_axFlatYieldBonusForDomestic.size())
        return m_axFlatYieldBonusForDomestic[int(eYield)];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x28c8080
void Trade::ChangeFlatYieldBonusForDomestic(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    if (static_cast<uint>(eYield) < m_axFlatYieldBonusForDomestic.size())
        m_axFlatYieldBonusForDomestic[int(eYield)] += xDelta;
}

// Linux XP2 RVA 0x28c80c0
GameCore::FixedPoint Trade::GetFlatYieldBonusForInternational(GameCore::YieldTypes eYield) const {
    if (static_cast<uint>(eYield) < m_axFlatYieldBonusForInternational.size())
        return m_axFlatYieldBonusForInternational[int(eYield)];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x28c8110
void Trade::ChangeFlatYieldBonusForInternational(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    if (static_cast<uint>(eYield) < m_axFlatYieldBonusForInternational.size())
        m_axFlatYieldBonusForInternational[int(eYield)] += xDelta;
}

// Linux XP2 RVA 0x28c8150
GameCore::FixedPoint Trade::GetYieldPerLocalBonusResourceForDomestic(GameCore::YieldTypes eYield) const {
    if (static_cast<uint>(eYield) < m_axYieldPerLocalBonusResourceForDomestic.size())
        return m_axYieldPerLocalBonusResourceForDomestic[int(eYield)];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x28c81a0
void Trade::ChangeYieldPerLocalBonusResourceForDomestic(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    if (static_cast<uint>(eYield) < m_axYieldPerLocalBonusResourceForDomestic.size())
        m_axYieldPerLocalBonusResourceForDomestic[int(eYield)] += xDelta;
}

// Linux XP2 RVA 0x28c81e0
GameCore::FixedPoint Trade::GetYieldPerLocalBonusResourceForInternational(GameCore::YieldTypes eYield) const {
    if (static_cast<uint>(eYield) < m_axYieldPerLocalBonusResourceForInternational.size())
        return m_axYieldPerLocalBonusResourceForInternational[int(eYield)];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x28c8230
void Trade::ChangeYieldPerLocalBonusResourceForInternational(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    if (static_cast<uint>(eYield) < m_axYieldPerLocalBonusResourceForInternational.size())
        m_axYieldPerLocalBonusResourceForInternational[int(eYield)] += xDelta;
}

// Linux XP2 RVA 0x28c8270
GameCore::FixedPoint Trade::GetYieldPerDestinationLuxuryResourceForInternational(GameCore::YieldTypes eYield) const {
    if (static_cast<uint>(eYield) < m_axYieldPerDestinationLuxuryResourceForInternational.size())
        return m_axYieldPerDestinationLuxuryResourceForInternational[int(eYield)];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x28c82c0
void Trade::ChangeYieldPerDestinationLuxuryResourceForInternational(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    if (static_cast<uint>(eYield) < m_axYieldPerDestinationLuxuryResourceForInternational.size())
        m_axYieldPerDestinationLuxuryResourceForInternational[int(eYield)] += xDelta;
}

// Linux XP2 RVA 0x28c8300
GameCore::FixedPoint Trade::GetYieldPerLocalLuxuryResourceForInternational(GameCore::YieldTypes eYield) const {
    if (static_cast<uint>(eYield) < m_axYieldPerLocalLuxuryResourceForInternational.size())
        return m_axYieldPerLocalLuxuryResourceForInternational[int(eYield)];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x28c8350
void Trade::ChangeYieldPerLocalLuxuryResourceForInternational(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    if (static_cast<uint>(eYield) < m_axYieldPerLocalLuxuryResourceForInternational.size())
        m_axYieldPerLocalLuxuryResourceForInternational[int(eYield)] += xDelta;
}

// Linux XP2 RVA 0x28c8390
GameCore::FixedPoint Trade::GetYieldPerDestinationStrategicResourceForDomestic(GameCore::YieldTypes eYield) const {
    if (static_cast<uint>(eYield) < m_axYieldPerDestinationStrategicResourceForDomestic.size())
        return m_axYieldPerDestinationStrategicResourceForDomestic[int(eYield)];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x28c83e0
void Trade::ChangeYieldPerDestinationStrategicResourceForDomestic(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    if (static_cast<uint>(eYield) < m_axYieldPerDestinationStrategicResourceForDomestic.size())
        m_axYieldPerDestinationStrategicResourceForDomestic[int(eYield)] += xDelta;
}

// Linux XP2 RVA 0x28c8420
GameCore::FixedPoint Trade::GetYieldPerDestinationStrategicResourceForInternational(GameCore::YieldTypes eYield) const {
    if (static_cast<uint>(eYield) < m_axYieldPerDestinationStrategicResourceForInternational.size())
        return m_axYieldPerDestinationStrategicResourceForInternational[int(eYield)];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x28c8470
void Trade::ChangeYieldPerDestinationStrategicResourceForInternational(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    if (static_cast<uint>(eYield) < m_axYieldPerDestinationStrategicResourceForInternational.size())
        m_axYieldPerDestinationStrategicResourceForInternational[int(eYield)] += xDelta;
}

// Linux XP2 RVA 0x28c84b0
GameCore::FixedPoint Trade::GetYieldPerLocalStrategicResourceForInternational(GameCore::YieldTypes eYield) const {
    if (static_cast<uint>(eYield) < m_axYieldPerLocalStrategicResourceForInternational.size())
        return m_axYieldPerLocalStrategicResourceForInternational[int(eYield)];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x28c8500
void Trade::ChangeYieldPerLocalStrategicResourceForInternational(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    if (static_cast<uint>(eYield) < m_axYieldPerLocalStrategicResourceForInternational.size())
        m_axYieldPerLocalStrategicResourceForInternational[int(eYield)] += xDelta;
}

// Linux XP2 RVA 0x28c8540
GameCore::FixedPoint Trade::GetYieldPerMajorTradePartner(GameCore::YieldTypes eYield) const {
    if (static_cast<uint>(eYield) < m_axYieldPerMajorTradePartner.size())
        return m_axYieldPerMajorTradePartner[int(eYield)];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x28c8590
void Trade::ChangeYieldPerMajorTradePartner(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    if (static_cast<uint>(eYield) < m_axYieldPerMajorTradePartner.size())
        m_axYieldPerMajorTradePartner[int(eYield)] += xDelta;
}

// Linux XP2 RVA 0x28c85d0
bool Trade::HasActiveTradingPost(GameCore::PlayerTypes ePlayer) const {
    if (int(ePlayer) < 0 || int(ePlayer) >= int(m_vbConstructedTradingPosts.size())) return false;
    if (m_pCity != nullptr) {
        const auto& cityOwner = Context::Globals::GetPlayer(GetCity().GetOwner());
        if (!cityOwner.IsAtWarWith(ePlayer))
            return m_vbConstructedTradingPosts[int(ePlayer)];
    }
    return false;
}

// Linux XP2 RVA 0x28c8680
bool Trade::HasInactiveTradingPost(GameCore::PlayerTypes ePlayer) const {
    const auto playerIndex = static_cast<int>(ePlayer);
    if (playerIndex < 0 || playerIndex >= static_cast<int>(m_vbConstructedTradingPosts.size()))
        return false;
    return HasActiveTradingPost(ePlayer) ? false : m_vbConstructedTradingPosts[static_cast<std::uint64_t>(playerIndex)];
}

// Linux XP2 RVA 0x28c86d0
void Trade::SetHasConstructedTradingPost(GameCore::PlayerTypes ePlayer, bool bValue) {
    const auto playerIndex = static_cast<int>(ePlayer);
    if (playerIndex < 0 || playerIndex >= static_cast<int>(m_vbConstructedTradingPosts.size()))
        return;
    const auto index = static_cast<std::uint64_t>(playerIndex);
    if (m_vbConstructedTradingPosts[index] == bValue)
        return;
    m_vbConstructedTradingPosts[index] = bValue;
    if (auto * pGame = Context::Globals::GetGame())
        pGame->GetSignals().OnTradingPostChanged.Dispatch(GetCity(), ePlayer, bValue);
}

// Linux XP2 RVA 0x28c87f0
void Trade::ChangeYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    if (static_cast<uint>(eYield) < m_axYieldFromForeignRoutesPassingThrough.size())
        m_axYieldFromForeignRoutesPassingThrough[int(eYield)] += xDelta;
}

// Linux XP2 RVA 0x28c8770
GameCore::FixedPoint Trade::GetYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes eYield) const {
    if (static_cast<uint>(eYield) < m_axYieldFromForeignRoutesPassingThrough.size())
        return m_axYieldFromForeignRoutesPassingThrough[int(eYield)] * FixedPoint(GetNumForeignRoutesPassingThrough());
    return FixedPoint(0);
}

// Linux XP2 RVA 0x28c7ce0
void Trade::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
    InitializeLists();
}

// Linux XP2 RVA 0x28c7d20
void Trade::IterateOutgoingRoutes(const std::function<void (const GameCore::Trade::Route &)> & fnCallback) const {
    if (Context::Globals::GetGame())
        GameCore::Trade::Manager::Get().IterateOutgoingRoutes(GetCity().GetComponentID(), fnCallback);
}

// Linux XP2 RVA 0x28c7d80
void Trade::IterateIncomingRoutes(const std::function<void (const GameCore::Trade::Route &)> & fnCallback) const {
    if (Context::Globals::GetGame())
        GameCore::Trade::Manager::Get().IterateIncomingRoutes(GetCity().GetComponentID(), fnCallback);
}

// Linux XP2 RVA 0x28c7de0
int Trade::CountOutgoingRoutes() const {
    if (Context::Globals::GetGame()) return GameCore::Trade::Manager::Get().CountOutgoingRoutes(GetCity().GetComponentID());
    return 0;
}

// Linux XP2 RVA 0x28c7e30
int Trade::CountIncomingRoutes() const {
    if (Context::Globals::GetGame()) return GameCore::Trade::Manager::Get().CountIncomingRoutes(GetCity().GetComponentID());
    return 0;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28c88c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Trade & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::City {
Trade::~Trade() = default;
}

// Linux XP2 RVA 0x28c87e0
int GameCore::City::Trade::GetNumForeignRoutesPassingThrough() const {
    return m_iNumForeignRoutesPassingThrough;
}

namespace GameCore::City {

// Linux XP2 RVA 0x28c8850
AutoVariableString Trade::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_iNumForeignRoutesPassingThrough = %d, m_vbTradingPosts = ",
        m_iNumForeignRoutesPassingThrough);
    AutoVariable::toStringVec(text, m_vbConstructedTradingPosts);
    return text;
}

} // namespace GameCore::City
