#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Advisor.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_City_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "au/GameCore/Cache/City/Instance.cpp.h"

namespace GameCore { extern int NUM_YIELD_TYPES; }

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271a7c0
void Instance::Fill(const GameCore::City::Instance * pkCity, GameCore::Cache::City::Instance::Values & kValues) {
    Fill(pkCity, &kValues.m_kConstants);
    Fill(pkCity, &kValues.m_kVariants, C6_CACHE_FULL);
    pkCity->GetCityYields(kValues.m_axCityYields);
    pkCity->GetCityBuildingYields(kValues.m_aCityBuildingYields);
    pkCity->GetCityBuildingPotentialYields(kValues.m_aCityBuildingPotentialYieldsWithCityPower, true);
    pkCity->GetCityBuildingPotentialYields(kValues.m_aCityBuildingPotentialYieldsWithoutCityPower, false);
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

// Linux XP2 RVA 0x271aa30
void Instance::Check(const GameCore::City::Instance * pkCity, const GameCore::Cache::City::Instance::Values & kValues) {
    Values scratch;
    Fill(pkCity, scratch);
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271a440
Instance::Instance()
    : m_kBuildings(this), m_kBuildQueue(this), m_kCitizens(this), m_kDistricts(this),
      m_kGrowth(this), m_kCulture(this), m_kGold(this), m_kReligion(this), m_kTrade(this),
      m_kCulturalIdentity(this), m_kPower(this), m_kCityAi(this) {}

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

// Linux XP2 RVA 0x271abb0
void Instance::Fill(const GameCore::City::Instance * pkCity, GameCore::City::Reflection::Constants1 * pkData) {
    pkData->m_id = pkCity->m_id.get();
    pkData->m_kLocation = pkCity->m_kLocation.get();
    pkData->m_eOriginalOwner = pkCity->m_eOriginalOwner.get();
    pkData->m_bOriginalCapital = pkCity->m_bOriginalCapital.get();
}

// Linux XP2 RVA 0x271ac90
GameCore::FixedPoint Instance::GetYield(uint uiYieldType) const {
    if (const GameCore::Definition::Yield * pkYield = GameCore::Definitions::GetYieldDefinitions().Find(uiYieldType)) {
        const uint uiIndex = pkYield->GetCollectionIndex();
        if (uiIndex < m_kValues.m_axCityYields.size()) return m_kValues.m_axCityYields[uiIndex].Value();
    }
    return 0;
}

// Linux XP2 RVA 0x271ac50
uint Instance::GetDistrictID() const {
    if (const auto* district = Manager::GetDistrictAt(GetLocation())) return district->GetID();
    return static_cast<uint>(-1);
}

// Linux XP2 RVA 0x271ad10
GameCore::FixedPoint Instance::GetBuildingYield(uint uiBuildingType, uint uiYieldType) const {
    if (const GameCore::Definition::Yield * pkYield = GameCore::Definitions::GetYieldDefinitions().Find(uiYieldType)) {
        const int iIndex = pkYield->GetCollectionIndex();
        if (iIndex < GameCore::NUM_YIELD_TYPES) {
            if (const auto* yields = GetBuildingYields(uiBuildingType)) return yields->m_axYields[iIndex];
        }
    }
    return 0;
}

// Linux XP2 RVA 0x271adf0
GameCore::FixedPoint Instance::GetBuildingPotentialYield(uint uiBuildingType, uint uiYieldType, bool bWithCityPower) const {
    if (const GameCore::Definition::Yield * pkYield = GameCore::Definitions::GetYieldDefinitions().Find(uiYieldType)) {
        const int iIndex = pkYield->GetCollectionIndex();
        if (iIndex < GameCore::NUM_YIELD_TYPES) {
            if (const auto* yields = GetBuildingPotentialYields(uiBuildingType, bWithCityPower)) return yields->m_axYields[iIndex];
        }
    }
    return 0;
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

namespace GameCore::Cache::City {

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

} // namespace GameCore::Cache::City

#ifdef _MSC_VER

namespace GameCore::Cache::City {

std::string Instance::GetLoyaltyAdvice() const {
    auto* city = GameCore::City::CManager::GetCity(GetComponentID());
    return city ? GameCore::City::Advisor::GetLoyaltyAdvice(city) : "";
}

std::string Instance::GetPowerAdvice() const {
    auto* city = GameCore::City::CManager::GetCity(GetComponentID());
    return city ? GameCore::City::Advisor::GetPowerAdvice(city) : "";
}

} // namespace GameCore::Cache::City
#endif
