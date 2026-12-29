#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/GetYieldDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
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
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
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
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore { extern YieldTypes YIELD_FOOD; }

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2719b00
void Growth::Fill(const GameCore::City::Growth * pkCityGrowth,
                  GameCore::Cache::City::Growth::Values & kValues) {
    kValues.m_kVariants.m_iTurnsUntilGrowth = pkCityGrowth->GetTurnsUntilGrowth();
    kValues.m_kVariants.m_iTurnsUntilStarvation = pkCityGrowth->GetTurnsUntilStarvation();
    kValues.m_kVariants.m_xFoodSurplus = pkCityGrowth->GetFoodSurplus();
    kValues.m_kVariants.m_xHousingGrowthModifier = pkCityGrowth->GetHousingGrowthModifier();
    kValues.m_kVariants.m_xHappinessGrowthModifier = pkCityGrowth->GetHappinessGrowthModifier();
    kValues.m_kVariants.m_xOtherGrowthModifier = pkCityGrowth->GetOtherGrowthModifier();
    kValues.m_kVariants.m_xOccupationGrowthModifier = pkCityGrowth->GetOccupationGrowthModifier();
    kValues.m_kVariants.m_xLoyaltyGrowthModifier = pkCityGrowth->GetLoyaltyGrowthModifier();
    kValues.m_kVariants.m_xOverallGrowthModifier = pkCityGrowth->GetOverallGrowthModifier();
    kValues.m_kVariants.m_iHousing = pkCityGrowth->GetHousing();
    kValues.m_kVariants.m_iHousingFromWater = pkCityGrowth->GetHousingFromWater();
    kValues.m_kVariants.m_iHousingFromBuildings = pkCityGrowth->GetHousingFromBuildings();
    kValues.m_kVariants.m_iHousingFromImprovements = pkCityGrowth->GetHousingFromImprovements();
    kValues.m_kVariants.m_iHousingFromDistricts = pkCityGrowth->GetHousingFromDistricts();
    kValues.m_kVariants.m_iHousingFromCivics = pkCityGrowth->GetHousingFromCivics();
    kValues.m_kVariants.m_iHousingFromGreatPeople = pkCityGrowth->GetHousingFromGreatPeople();
    kValues.m_kVariants.m_iHousingFromStartingEra = pkCityGrowth->GetHousingFromStartingEra();
    kValues.m_kVariants.m_iHousingFromGreatWorks = pkCityGrowth->GetHousingFromGreatWorks();
    kValues.m_kVariants.m_iAmenitiesNeeded =
        GameCore::Rules::Economic::Get().GetAmenitiesNeeded(pkCityGrowth->GetCity().GetPopulation());
    kValues.m_kVariants.m_iAmenities = pkCityGrowth->GetAmenities();
    kValues.m_kVariants.m_iAmenitiesFromLuxuries = pkCityGrowth->GetAmenitiesFromLuxuries();
    kValues.m_kVariants.m_iAmenitiesFromEntertainment =
        pkCityGrowth->GetAmenitiesFromEntertainment() + pkCityGrowth->GetAmenitiesFromEntertainmentModified();
    kValues.m_kVariants.m_iAmenitiesFromCivics = pkCityGrowth->GetAmenitiesFromCivics();
    kValues.m_kVariants.m_iAmenitiesFromGreatPeople = pkCityGrowth->GetAmenitiesFromGreatPeople();
    kValues.m_kVariants.m_iAmenitiesFromCityStates = pkCityGrowth->GetAmenitiesFromCityStates();
    kValues.m_kVariants.m_iAmenitiesFromReligion = pkCityGrowth->GetAmenitiesFromReligion();
    kValues.m_kVariants.m_iAmenitiesFromStartingEra = pkCityGrowth->GetAmenitiesFromStartingEra();
    kValues.m_kVariants.m_iAmenitiesFromImprovements = pkCityGrowth->GetAmenitiesFromImprovements();
    kValues.m_kVariants.m_iAmenitiesFromNationalParks = pkCityGrowth->GetAmenitiesFromNationalParks();
    kValues.m_kVariants.m_iAmenitiesLostFromWarWeariness = pkCityGrowth->GetAmenitiesLostFromWarWeariness();
    kValues.m_kVariants.m_iAmenitiesLostFromBankruptcy =
        GameCore::Context::Globals::GetPlayer(pkCityGrowth->GetCity().GetOwner())
            .GetTreasury().GetBankruptcyAmenities();
    kValues.m_kVariants.m_iAmenitiesFromGovernors = pkCityGrowth->GetAmenitiesFromGovernors();
    kValues.m_kVariants.m_iAmenitiesFromDistricts = pkCityGrowth->GetAmenitiesFromDistricts();
    kValues.m_kVariants.m_iAmenitiesFromNaturalWonders = pkCityGrowth->GetAmenitiesFromNaturalWonders();
    kValues.m_kVariants.m_iAmenitiesFromTraits = pkCityGrowth->GetAmenitiesFromTraits();
    kValues.m_kVariants.m_eHappiness = pkCityGrowth->GetHappiness();

    const auto & kYields = GameCore::Definitions::GetYieldDefinitions();
    auto kYield = kYields.begin();
    const auto kYieldEnd = kYields.end();
    for (; kYield != kYieldEnd; ++kYield) {
        const auto iYield = (*kYield)->GetCollectionIndex();
        if (iYield != UINT32_MAX && iYield != static_cast<uint32_t>(GameCore::YIELD_FOOD)) {
            kValues.m_kVariants.m_xHappinessNonFoodYieldModifier =
                GameCore::Rules::Economic::Get().GetHappinessNonFoodYieldModifier(
                    pkCityGrowth->GetCity(), pkCityGrowth->GetHappiness(),
                    static_cast<GameCore::YieldTypes>(iYield));
        }
    }

    kValues.m_kVariants.m_xFood = pkCityGrowth->GetFood();
    kValues.m_kVariants.m_iGrowthThreshold =
        GameCore::Rules::Economic::Get().GetGrowthThreshold(pkCityGrowth->GetCity().GetPopulation());
}

// Linux XP2 RVA 0x2719ae0
Growth::Growth(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2719ed0
void Growth::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kGrowth.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kGrowth.m_kValues;
}

// Linux XP2 RVA 0x2719ef0
GameCore::Cache::City::Instance * Growth::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x271a000
int Growth::GetHousing() const {
    return m_kValues.m_kVariants.m_iHousing;
}

// Linux XP2 RVA 0x271a010
int Growth::GetHousingFromWater() const {
    return m_kValues.m_kVariants.m_iHousingFromWater;
}

// Linux XP2 RVA 0x271a020
int Growth::GetHousingFromBuildings() const {
    return m_kValues.m_kVariants.m_iHousingFromBuildings;
}

// Linux XP2 RVA 0x271a030
int Growth::GetHousingFromImprovements() const {
    return m_kValues.m_kVariants.m_iHousingFromImprovements;
}

// Linux XP2 RVA 0x271a040
int Growth::GetHousingFromDistricts() const {
    return m_kValues.m_kVariants.m_iHousingFromDistricts;
}

// Linux XP2 RVA 0x271a050
int Growth::GetHousingFromCivics() const {
    return m_kValues.m_kVariants.m_iHousingFromCivics;
}

// Linux XP2 RVA 0x271a060
int Growth::GetHousingFromGreatPeople() const {
    return m_kValues.m_kVariants.m_iHousingFromGreatPeople;
}

// Linux XP2 RVA 0x271a070
int Growth::GetHousingFromStartingEra() const {
    return m_kValues.m_kVariants.m_iHousingFromStartingEra;
}

// Linux XP2 RVA 0x271a090
int Growth::GetAmenitiesNeeded() const {
    return m_kValues.m_kVariants.m_iAmenitiesNeeded;
}

// Linux XP2 RVA 0x271a0a0
int Growth::GetAmenities() const {
    return m_kValues.m_kVariants.m_iAmenities;
}

// Linux XP2 RVA 0x271a0b0
int Growth::GetAmenitiesFromLuxuries() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromLuxuries;
}

// Linux XP2 RVA 0x271a0c0
int Growth::GetAmenitiesFromEntertainment() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromEntertainment;
}

// Linux XP2 RVA 0x271a0d0
int Growth::GetAmenitiesFromCivics() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromCivics;
}

// Linux XP2 RVA 0x271a110
int Growth::GetAmenitiesFromNationalParks() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromNationalParks;
}

// Linux XP2 RVA 0x271a120
int Growth::GetAmenitiesFromStartingEra() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromStartingEra;
}

// Linux XP2 RVA 0x271a130
int Growth::GetAmenitiesFromImprovements() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromImprovements;
}

// Linux XP2 RVA 0x271a140
int Growth::GetAmenitiesLostFromWarWeariness() const {
    return m_kValues.m_kVariants.m_iAmenitiesLostFromWarWeariness;
}

// Linux XP2 RVA 0x271a150
int Growth::GetAmenitiesLostFromBankruptcy() const {
    return m_kValues.m_kVariants.m_iAmenitiesLostFromBankruptcy;
}

// Linux XP2 RVA 0x271a160
int Growth::GetAmenitiesFromGovernors() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromGovernors;
}

// Linux XP2 RVA 0x271a170
int Growth::GetAmenitiesFromDistricts() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromDistricts;
}

// Linux XP2 RVA 0x271a180
int Growth::GetAmenitiesFromNaturalWonders() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromNaturalWonders;
}

// Linux XP2 RVA 0x271a190
int Growth::GetAmenitiesFromTraits() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromTraits;
}

// Linux XP2 RVA 0x271a1a0
GameCore::HappinessTypes Growth::GetHappiness() const {
    return m_kValues.m_kVariants.m_eHappiness;
}

// Linux XP2 RVA 0x271a1f0
int Growth::GetGrowthThreshold() const {
    return m_kValues.m_kVariants.m_iGrowthThreshold;
}

// Linux XP2 RVA 0x2719af0
void Growth::Initialize(const GameCore::City::Growth * pkCityGrowth, bool bInitailizeChildObjects) {
    Fill(pkCityGrowth, m_kValues);
}

// Linux XP2 RVA 0x2719e70
void Growth::Update(const GameCore::City::Growth * pkCityGrowth, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkCityGrowth, m_kValues);
    Fill(pkCityGrowth, m_kValues);
}

// Linux XP2 RVA 0x2719f20
GameCore::FixedPoint Growth::GetFoodSurplus() const {
    return m_kValues.m_kVariants.m_xFoodSurplus;
}

// Linux XP2 RVA 0x2719f40
GameCore::FixedPoint Growth::GetHousingGrowthModifier() const {
    return m_kValues.m_kVariants.m_xHousingGrowthModifier;
}

// Linux XP2 RVA 0x2719f60
GameCore::FixedPoint Growth::GetHappinessGrowthModifier() const {
    return m_kValues.m_kVariants.m_xHappinessGrowthModifier;
}

// Linux XP2 RVA 0x2719f80
GameCore::FixedPoint Growth::GetOtherGrowthModifier() const {
    return m_kValues.m_kVariants.m_xOtherGrowthModifier;
}

// Linux XP2 RVA 0x2719fa0
GameCore::FixedPoint Growth::GetOccupationGrowthModifier() const {
    return m_kValues.m_kVariants.m_xOccupationGrowthModifier;
}

// Linux XP2 RVA 0x2719fc0
GameCore::FixedPoint Growth::GetLoyaltyGrowthModifier() const {
    return m_kValues.m_kVariants.m_xLoyaltyGrowthModifier;
}

// Linux XP2 RVA 0x2719fe0
GameCore::FixedPoint Growth::GetOverallGrowthModifier() const {
    return m_kValues.m_kVariants.m_xOverallGrowthModifier;
}

// Linux XP2 RVA 0x271a1b0
GameCore::FixedPoint Growth::GetHappinessNonFoodYieldModifier() const {
    return m_kValues.m_kVariants.m_xHappinessNonFoodYieldModifier;
}

// Linux XP2 RVA 0x271a1d0
GameCore::FixedPoint Growth::GetFood() const {
    return m_kValues.m_kVariants.m_xFood;
}

int Growth::GetAmenitiesFromCityStates() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromCityStates;
}

int Growth::GetAmenitiesFromGreatPeople() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromGreatPeople;
}

int Growth::GetAmenitiesFromReligion() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromReligion;
}

// Linux XP2 RVA 0x2719ea0
void Growth::Check(const GameCore::City::Growth * pkCityGrowth, const GameCore::Cache::City::Growth::Values & kValues) {
    Values scratch;
    Fill(pkCityGrowth, scratch);
}

} // namespace GameCore::Cache::City
