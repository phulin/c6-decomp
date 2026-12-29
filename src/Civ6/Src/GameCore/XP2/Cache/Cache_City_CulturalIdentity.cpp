#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EraParameters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CityIdentityPressure.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x27121d0
void CulturalIdentity::Fill(const GameCore::City::CulturalIdentity * pkCulturalIdentity,
    GameCore::Cache::City::CulturalIdentity::Values & kValues) {
    kValues.m_xLoyalty = pkCulturalIdentity->GetLoyalty();
    kValues.m_xMaxLoyalty = GameCore::Context::Globals::GetParameters()->LOYALTY_MAXIMUM();
    kValues.m_xLoyaltyPerTurn = pkCulturalIdentity->IsAlwaysFullyLoyal()
        ? GameCore::FixedPoint(0) : pkCulturalIdentity->CalculateLoyaltyPerTurn();

    kValues.m_aPlayerIdentitiesPresent.clear();
    const auto & identities = pkCulturalIdentity->m_aIdentitiesPresent.get();
    for (auto identity = identities.begin(); identity != identities.end(); ++identity) {
        GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence presence;
        presence.ePlayer = identity->ePlayer;
        presence.xIdentityTotal = identity->xIdentityTotal;
        presence.xIdentityPerTurn = pkCulturalIdentity->CalculateIdentityPerTurn(identity->ePlayer);
        kValues.m_aPlayerIdentitiesPresent.push_back(presence);
    }

    kValues.m_aCityIdentityPressures.clear();
    eastl::vector<GameCore::City::CityIdentityPressure, eastl::allocator> cityPressures;
    kValues.m_xLoyaltyPerTurnFromIdentityPressureRatio =
        GameCore::City::CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio(
            pkCulturalIdentity->GetCity().GetOwner(), pkCulturalIdentity->GetCity().GetLocation(),
            pkCulturalIdentity->GetCity().GetLiberator(), &cityPressures, false, false);
    for (const auto & pressure : cityPressures) {
        GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure value;
        value.kCityID = pressure.kCityID;
        value.xIdentityPressureTotal = pressure.GetIdentityPressureTotal();
        value.xIdentityPressureFromOwnership = pressure.xIdentityPressureFromOwnership;
        value.xIdentityPressureFromPopulation = pressure.xIdentityPressureFromPopulation;
        value.xIdentityPressureFromAges = pressure.xIdentityPressureFromAges;
        value.xIdentityPressureFromModifiers = pressure.xIdentityPressureFromModifiers;
        kValues.m_aCityIdentityPressures.push_back(value);
    }

    kValues.m_aGovernorIdentityPressures.clear();
    eastl::vector<GameCore::City::GovernorIdentityPressure, eastl::allocator> governorPressures;
    GameCore::City::CulturalIdentity::GetIdentityPerTurnFromNearbyGovernors(
        pkCulturalIdentity->GetCity().GetOwner(), pkCulturalIdentity->GetCity().GetLocation(),
        GameCore::PlayerTypes(-1), pkCulturalIdentity->GetCity().GetLiberator(), &governorPressures);
    for (const auto & pressure : governorPressures) {
        GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure value;
        value.kCityID = pressure.kCityID;
        value.eGovernorOwner = pressure.eGovernorOwner;
        value.xIdentityPressureFromGovernor = pressure.xIdentityPressureFromGovernor;
        kValues.m_aGovernorIdentityPressures.push_back(value);
    }

    kValues.m_aGreatWorkIdentityPressures.clear();
    eastl::vector<GameCore::City::GreatWorkIdentityPressure, eastl::allocator> greatWorkPressures;
    GameCore::City::CulturalIdentity::GetIdentityPerTurnFromNearbyGreatWorks(
        pkCulturalIdentity->GetCity().GetOwner(), pkCulturalIdentity->GetCity().GetLocation(),
        GameCore::PlayerTypes(-1), pkCulturalIdentity->GetCity().GetLiberator(), &greatWorkPressures);
    for (const auto & pressure : greatWorkPressures) {
        GameCore::CityCulturalIdentity::Reflection::GreatWorkIdentityPressure value;
        value.kCityID = pressure.kCityID;
        value.eGreatWorkOwner = pressure.eGreatWorkOwner;
        value.xIdentityPressureFromGreatWork = pressure.xIdentityPressureFromGreatWork;
        kValues.m_aGreatWorkIdentityPressures.push_back(value);
    }

    kValues.m_xIdentityPerTurnFromOwnership =
        GameCore::City::CulturalIdentity::GetIdentityPerTurnFromOwnership(
            pkCulturalIdentity->GetCity().GetOwner(), pkCulturalIdentity->GetCity().GetLocation());
    kValues.m_xIdentityPerTurnFromMartialLaw = pkCulturalIdentity->GetIdentityPerTurnFromMartialLaw();
    kValues.m_xIdentityPerTurnFromOccupation = pkCulturalIdentity->GetIdentityPerTurnFromOccupation();
    kValues.m_xIdentityPerTurnFromStarvation = pkCulturalIdentity->GetIdentityPerTurnFromStarvation();
    kValues.m_xIdentityPerTurnFromTradeRoutes = pkCulturalIdentity->GetIdentityPerTurnFromTradeRoutes();
    kValues.m_xIdentityPerTurnFromGovernor = pkCulturalIdentity->GetIdentityPerTurnFromGovernor();
    kValues.m_xIdentityPerTurnFromHappiness = pkCulturalIdentity->GetIdentityPerTurnFromHappiness();
    kValues.m_xIdentityPerTurnFromReligion = pkCulturalIdentity->GetIdentityPerTurnFromReligion();
    kValues.m_xIdentityPerTurnFromInfluenceTokens = pkCulturalIdentity->GetIdentityPerTurnFromInfluenceTokens();
    kValues.m_xIdentityPerTurnFromModifiers = pkCulturalIdentity->GetIdentityPerTurnFromModifiers();
    kValues.m_xIdentityPerTurnFromOriginalOwnership = pkCulturalIdentity->GetIdentityPerTurnFromOriginalOwnership();
    kValues.m_xIdentityPerTurnFromOwnershipBeforeOccupation =
        pkCulturalIdentity->GetIdentityPerTurnFromOwnershipBeforeOccupation();
    kValues.m_xIdentityPerTurnFromFreeCities =
        GameCore::City::CulturalIdentity::GetIdentityPerTurnFromFreeCities(
            pkCulturalIdentity->GetCity().GetOwner(), pkCulturalIdentity->GetCity().GetLocation());
    kValues.m_xIdentityPerTurnFromCityStates =
        GameCore::City::CulturalIdentity::GetIdentityPerTurnFromCityStates(
            pkCulturalIdentity->GetCity().GetOwner(), pkCulturalIdentity->GetCity().GetLocation());
    kValues.m_ePotentialTransferPlayer = pkCulturalIdentity->GetPotentialTransferPlayer();
    kValues.m_eMartialLawTargetPlayer = pkCulturalIdentity->GetMartialLawTarget();
    kValues.m_eConversionOutcome = pkCulturalIdentity->GetConversionOutcome();
    kValues.m_iTurnsToConversion = pkCulturalIdentity->GetTurnsToConversion();
    kValues.m_bAlwaysFullyLoyal = pkCulturalIdentity->IsAlwaysFullyLoyal();
    kValues.m_eLoyaltyLevel = pkCulturalIdentity->GetLoyaltyLevel();
}

// Linux XP2 RVA 0x27121b0
CulturalIdentity::CulturalIdentity(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27129c0
void CulturalIdentity::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kCulturalIdentity.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kCulturalIdentity.m_kValues;
}

// Linux XP2 RVA 0x27129e0
GameCore::Cache::City::Instance * CulturalIdentity::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x27121c0
void CulturalIdentity::Initialize(const GameCore::City::CulturalIdentity * pkCulturalIdentity, bool bInitailizeChildObjects) {
    Fill(pkCulturalIdentity, m_kValues);
}

// Linux XP2 RVA 0x2712940
void CulturalIdentity::Update(const GameCore::City::CulturalIdentity * pkCulturalIdentity, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkCulturalIdentity, m_kValues);
    Fill(pkCulturalIdentity, m_kValues);
}

// Linux XP2 RVA 0x27129f0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedCities() const {
    return GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x2712a00
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromNearbyForeignCities() const {
    return GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x2712a10
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedGovernors() const {
    GameCore::FixedPoint total(0);
    for (const auto& row : m_kValues.m_aGovernorIdentityPressures)
        if (row.eGovernorOwner == GetCity()->GetOwner()) total += row.xIdentityPressureFromGovernor;
    return total;
}

// Linux XP2 RVA 0x2712b90
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedGreatWorks() const {
    GameCore::FixedPoint total(0);
    for (const auto& row : m_kValues.m_aGreatWorkIdentityPressures)
        if (row.eGreatWorkOwner == GetCity()->GetOwner()) total += row.xIdentityPressureFromGreatWork;
    return total;
}

// Linux XP2 RVA 0x2712a90
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromNearbyForeignGovernors() const {
    GameCore::FixedPoint total(0);
    for (const auto& row : m_kValues.m_aGovernorIdentityPressures)
        if (row.eGovernorOwner != GetCity()->GetOwner()) total += row.xIdentityPressureFromGovernor;
    return total;
}

// Linux XP2 RVA 0x2712b10
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromNearbyForeignGreatWorks() const {
    GameCore::FixedPoint total(0);
    for (const auto& row : m_kValues.m_aGreatWorkIdentityPressures)
        if (row.eGreatWorkOwner != GetCity()->GetOwner()) total += row.xIdentityPressureFromGreatWork;
    return total;
}

// Linux XP2 RVA 0x2712c10
const GameCore::Cache::City::CulturalIdentity::CityIdentityPressureList & CulturalIdentity::GetCityIdentityPressures() const {
    return m_kValues.m_aCityIdentityPressures;
}

// Linux XP2 RVA 0x2712c20
const GameCore::Cache::City::CulturalIdentity::GovernorIdentityPressureList & CulturalIdentity::GetGovernorIdentityPressures() const {
    return m_kValues.m_aGovernorIdentityPressures;
}

// Linux XP2 RVA 0x2712c40
const GameCore::Cache::City::CulturalIdentity::PlayerIdentityPresenceList & CulturalIdentity::GetPlayerIdentitiesInCity() const {
    return m_kValues.m_aPlayerIdentitiesPresent;
}

// Linux XP2 RVA 0x2712970
void CulturalIdentity::Check(const GameCore::City::CulturalIdentity * pkCulturalIdentity, const GameCore::Cache::City::CulturalIdentity::Values & kValues) {
    Values scratch;
    Fill(pkCulturalIdentity, scratch);
}

// Linux XP2 RVA 0x2712c30
const GameCore::Cache::City::CulturalIdentity::GreatWorkIdentityPressureList & CulturalIdentity::GetGreatWorkIdentityPressures() const {
    return m_kValues.m_aGreatWorkIdentityPressures;
}

} // namespace GameCore::Cache::City
