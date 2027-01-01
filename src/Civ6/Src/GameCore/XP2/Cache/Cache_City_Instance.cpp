#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Advisor.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_City_Reflection.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue_EventStream.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"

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

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Gold.h"

namespace GameCore {

 extern int NUM_YIELD_TYPES;

} // namespace GameCore

#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.h"

using CacheCity = GameCore::Cache::City::Instance;

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271a440
Instance::Instance()
    : m_kBuildings(this), m_kBuildQueue(this), m_kCitizens(this), m_kDistricts(this),
      m_kGrowth(this), m_kCulture(this), m_kGold(this), m_kReligion(this), m_kTrade(this),
      m_kCulturalIdentity(this), m_kPower(this), m_kCityAi(this) {}

// Linux XP2 RVA 0x271a5f0
void Instance::Initialize(const GameCore::City::Instance* pkCity, bool bInitializeChildObjects) {
    Fill(pkCity, m_kValues);
    if (!bInitializeChildObjects) return;
    m_kBuildings.Initialize(&pkCity->GetBuildings(), true);
    m_kCitizens.Initialize(&pkCity->GetCitizens(), true);
    m_kDistricts.Initialize(&pkCity->GetDistricts(), true);
    m_kGrowth.Initialize(&pkCity->GetGrowth(), true);
    m_kCulture.Initialize(&pkCity->GetCulture(), true);
    m_kGold.Initialize(&pkCity->GetGold(), true);
    m_kBuildQueue.Initialize(&pkCity->GetBuildQueue(), true);
    m_kReligion.Initialize(&pkCity->GetReligion(), true);
    m_kTrade.Initialize(&pkCity->GetTrade(), true);
    m_kCulturalIdentity.Initialize(&pkCity->GetCulturalIdentity(), true);
    m_kPower.Initialize(&pkCity->GetPower(), true);
    if (pkCity->HasCityBuildAI()) m_kCityAi.Initialize(&pkCity->GetCityBuildAI(), true);
    m_kProperties.Copy(pkCity->GetDynamicProperties(), nullptr, false);
}

// Linux XP2 RVA 0x271a830
void Instance::Update(const GameCore::City::Instance* pkCity, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkCity, m_kValues);
    Fill(pkCity, m_kValues);
    if (!bUpdateChildObjects) return;
    m_kBuildings.Update(&pkCity->GetBuildings(), bSyncCheck, false);
    m_kCitizens.Update(&pkCity->GetCitizens(), bUpdateChildObjects, bSyncCheck);
    m_kDistricts.Update(&pkCity->GetDistricts(), bSyncCheck, false);
    m_kGrowth.Update(&pkCity->GetGrowth(), bSyncCheck, false);
    m_kCulture.Update(&pkCity->GetCulture(), bSyncCheck, false);
    m_kGold.Update(&pkCity->GetGold(), bSyncCheck, false);
    m_kBuildQueue.Update(&pkCity->GetBuildQueue(), bSyncCheck, false);
    m_kReligion.Update(&pkCity->GetReligion(), bSyncCheck, false);
    m_kTrade.Update(&pkCity->GetTrade(), bSyncCheck, false);
    m_kCulturalIdentity.Update(&pkCity->GetCulturalIdentity(), bSyncCheck, false);
    m_kPower.Update(&pkCity->GetPower(), bSyncCheck, false);
    if (pkCity->HasCityBuildAI()) m_kCityAi.Update(&pkCity->GetCityBuildAI(), bSyncCheck);
    m_kProperties.Copy(pkCity->GetDynamicProperties(), nullptr, false);
}

// Linux XP2 RVA 0x271aa80
void Instance::Update(const GameCore::Cache::City::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kValues = kEventData.m_kCommon.m_kValues;
    m_kCulture.Update(kEventData);
    m_kDistricts.Update(kEventData);
    m_kGrowth.Update(kEventData);
    m_kGold.Update(kEventData);
    m_kReligion.Update(kEventData);
    m_kTrade.Update(kEventData);
    m_kCulturalIdentity.Update(kEventData);
    m_kPower.Update(kEventData);
    m_kCityAi.Update(kEventData, true);
    m_kProperties.Copy(kEventData.m_kProperties, nullptr, false);
}

// Linux XP2 RVA 0x271ab50
void Instance::Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kBuildings.Update(kEventData, true);
}

// Linux XP2 RVA 0x271ab70
void Instance::Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kBuildQueue.Update(kEventData, true);
}

// Linux XP2 RVA 0x271ab90
void Instance::Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kCitizens.Update(kEventData, true);
}

// Linux XP2 RVA 0x271aa30
void Instance::Check(const GameCore::City::Instance * pkCity, const GameCore::Cache::City::Instance::Values & kValues) {
    Values scratch;
    Fill(pkCity, scratch);
}

// Linux XP2 RVA 0x271a7c0
void Instance::Fill(const GameCore::City::Instance * pkCity, GameCore::Cache::City::Instance::Values & kValues) {
    Fill(pkCity, &kValues.m_kConstants);
    Fill(pkCity, &kValues.m_kVariants, ::GameCore::Cache::FullCopy);
    pkCity->GetCityYields(kValues.m_axCityYields);
    pkCity->GetCityBuildingYields(kValues.m_aCityBuildingYields);
    pkCity->GetCityBuildingPotentialYields(kValues.m_aCityBuildingPotentialYieldsWithCityPower, true);
    pkCity->GetCityBuildingPotentialYields(kValues.m_aCityBuildingPotentialYieldsWithoutCityPower, false);
}

// Linux XP2 RVA 0x271abb0
void Instance::Fill(const GameCore::City::Instance * pkCity, GameCore::City::Reflection::Constants1 * pkData) {
    pkData->m_id = pkCity->m_id.get();
    pkData->m_kLocation = pkCity->m_kLocation.get();
    pkData->m_eOriginalOwner = pkCity->m_eOriginalOwner.get();
    pkData->m_bOriginalCapital = pkCity->m_bOriginalCapital.get();
}

// Linux XP2 RVA 0x271abe0
void Instance::Fill(const GameCore::City::Instance * pkCity, GameCore::City::Reflection::Variants1 * pkData, bool) {
    pkData->m_iPopulation = pkCity->m_iPopulation.get();
    pkData->m_eOwner = pkCity->m_eOwner.get();
    pkData->m_eOwnerBeforeOccupation = pkCity->m_eOwnerBeforeOccupation.get();
    pkData->m_szName = pkCity->m_szName.get();
    pkData->m_bCapital = pkCity->m_bCapital.get();
    pkData->m_bDelayedDeath = pkCity->m_bDelayedDeath.get();
    pkData->m_bTransferring = pkCity->m_bTransferring.get();
    pkData->m_bOccupied = pkCity->IsOccupied(false);
}

// Linux XP2 RVA 0x271ac50
uint Instance::GetDistrictID() const {
    if (const auto* district = Manager::GetDistrictAt(GetLocation())) return district->GetID();
    return static_cast<uint>(-1);
}

// Linux XP2 RVA 0x271ac90
GameCore::FixedPoint Instance::GetYield(uint uiYieldType) const {
    if (const GameCore::Definition::Yield * pkYield = GameCore::Definitions::GetYieldDefinitions().Find(uiYieldType)) {
        const uint uiIndex = pkYield->GetCollectionIndex();
        if (uiIndex < m_kValues.m_axCityYields.size()) return m_kValues.m_axCityYields[uiIndex].Value();
    }
    return 0;
}

// Linux XP2 RVA 0x271ad10
GameCore::FixedPoint Instance::GetBuildingYield(uint uiBuildingType, uint uiYieldType) const {
    if (const GameCore::Definition::Yield * pkYield = GameCore::Definitions::GetYieldDefinitions().Find(uiYieldType)) {
        const int iIndex = pkYield->GetCollectionIndex();
        if (iIndex < GameCore::NUM_YIELD_TYPES) {
                        const auto* yields = GetBuildingYields(uiBuildingType);
            return yields ? yields->m_axYields[iIndex] : GameCore::FixedPoint(0);
        }
    }
    return 0;
}

// Linux XP2 RVA 0x271adf0
GameCore::FixedPoint Instance::GetBuildingPotentialYield(uint uiBuildingType, uint uiYieldType, bool bWithCityPower) const {
    if (const GameCore::Definition::Yield * pkYield = GameCore::Definitions::GetYieldDefinitions().Find(uiYieldType)) {
        const int iIndex = pkYield->GetCollectionIndex();
        if (iIndex < GameCore::NUM_YIELD_TYPES) {
                        const auto* yields = GetBuildingPotentialYields(uiBuildingType, bWithCityPower);
            return yields ? yields->m_axYields[iIndex] : GameCore::FixedPoint(0);
        }
    }
    return 0;
}

} // namespace GameCore::Cache::City

#ifdef _MSC_VER

namespace GameCore::Cache::City {

std::string Instance::GetLoyaltyAdvice() const {
    auto* city = GameCore::City::CManager::GetCity(GetComponentID());
    if (city)
        return GameCore::City::Advisor::GetLoyaltyAdvice(city);
    return "";
}

std::string Instance::GetPowerAdvice() const {
    auto* city = GameCore::City::CManager::GetCity(GetComponentID());
    if (city)
        return GameCore::City::Advisor::GetPowerAdvice(city);
    return "";
}

} // namespace GameCore::Cache::City
#endif

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271ad90
const GameCore::City::Instance::BuildingYields * Instance::GetBuildingYields(uint uiBuildingType) const {
    if (const GameCore::Definition::Building * pkBuilding = GameCore::Definitions::GetBuildingDefinitions().Find(uiBuildingType)) {
        const auto eBuilding = static_cast<GameCore::BuildingTypes>(pkBuilding->GetCollectionIndex());
        for (const auto& yields : m_kValues.m_aCityBuildingYields) {
            if (yields.m_eBuildingType == eBuilding) return &yields;
            if (yields.m_eBuildingType > eBuilding) return nullptr;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x271ae80
const GameCore::City::Instance::BuildingYields * Instance::GetBuildingPotentialYields(uint uiBuildingType, bool bWithCityPower) const {
    if (const GameCore::Definition::Building * pkBuilding = GameCore::Definitions::GetBuildingDefinitions().Find(uiBuildingType)) {
        const uint uiIndex = pkBuilding->GetCollectionIndex();
        if (bWithCityPower) {
            if (uiIndex < m_kValues.m_aCityBuildingPotentialYieldsWithCityPower.size())
                return &m_kValues.m_aCityBuildingPotentialYieldsWithCityPower[uiIndex];
        } else {
            if (uiIndex < m_kValues.m_aCityBuildingPotentialYieldsWithoutCityPower.size())
                return &m_kValues.m_aCityBuildingPotentialYieldsWithoutCityPower[uiIndex];
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x271af20
std::string Instance::GetYieldToolTip(uint uiYieldType) const {
    if (const GameCore::Definition::Yield * pkYield = GameCore::Definitions::GetYieldDefinitions().Find(uiYieldType)) {
        const uint uiIndex = pkYield->GetCollectionIndex();
        if (uiIndex < m_kValues.m_axCityYields.size()) return m_kValues.m_axCityYields[uiIndex].GenerateToolTip();
    }
    return std::string();
}

// Linux XP2 RVA 0x271afa0
std::string Instance::GetAmenityAdvice() const {
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(GetComponentID())) return GameCore::City::Advisor::GetAmenityAdvice(pkCity);
    return "";
}

// Linux XP2 RVA 0x271b010
std::string Instance::GetHousingAdvice() const {
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(GetComponentID())) return GameCore::City::Advisor::GetHousingAdvice(pkCity);
    return "";
}

// Linux XP2 RVA 0x271b160
bool Instance::CanRaze() const {
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::EditCity(GetComponentID()))
        return GameCore::Rules::Players::Get().CanRaze(pkCity, GameCore::PlayerTypes::NO_PLAYER);
    return true;
}

// Linux XP2 RVA 0x271b1b0
GameCore::CityTransferTypes Instance::GetLastTransferType() const {
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(GetComponentID())) return pkCity->GetLastTransferType();
    return GameCore::CityTransferTypes::BY_COMBAT;
}

// Linux XP2 RVA 0x271b1f0
GameCore::PlayerTypes Instance::GetJustConqueredFrom() const {
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(GetComponentID())) return pkCity->GetJustConqueredFrom();
    return GameCore::PlayerTypes::NO_PLAYER;
}

} // namespace GameCore::Cache::City

template uint ReflectedIDContainer<CacheCity, 8, 16>::Size() const;

template const CacheCity* ReflectedIDContainer<CacheCity, 8, 16>::BeginIndex(int*) const;

template const CacheCity* ReflectedIDContainer<CacheCity, 8, 16>::NextIndex(int*) const;
