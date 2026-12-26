#include "GameCore/Cache/City/Manager.hpp"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/City/Advisor.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/BuildingCollection.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "FixedPointT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/City/Reflection/Constants1.hpp"
#include "GameCore/IndexList.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/CityBuildQueue/EventStream/Entry.hpp"
#include "GameCore/Cache/CityBuildings/EventStream/Entry.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Entry.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameAttribute.hpp"

namespace GameCore { extern int NUM_YIELD_TYPES; }

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x270bb30
GameCore::Player::CityID Instance::GetComponentID() const {
    return {m_kValues.m_kVariants.m_eOwner, m_kValues.m_kConstants.m_id};
}

// Linux XP2 RVA 0x270e560
GameCore::PlayerTypes Instance::GetOwner() const {
    return m_kValues.m_kVariants.m_eOwner;
}

// Linux XP2 RVA 0x27265b0
GameCore::Cache::City::Districts & Instance::EditDistricts() {
    return m_kDistricts;
}

// Linux XP2 RVA 0x27526f0
const GameCore::Cache::City::Buildings & Instance::GetBuildings() const {
    return m_kBuildings;
}

// Linux XP2 RVA 0x2772170
GameCore::Cache::City::Buildings & Instance::EditBuildings() {
    return m_kBuildings;
}

// Linux XP2 RVA 0x27723f0
GameCore::Cache::City::BuildQueue & Instance::EditBuildQueue() {
    return m_kBuildQueue;
}

// Linux XP2 RVA 0x2772670
GameCore::Cache::City::Citizens & Instance::EditCitizens() {
    return m_kCitizens;
}

// Linux XP2 RVA 0x2772b60
GameCore::Cache::City::Gold & Instance::EditGold() {
    return m_kGold;
}

// Linux XP2 RVA 0x2772de0
GameCore::Cache::City::Growth & Instance::EditGrowth() {
    return m_kGrowth;
}

// Linux XP2 RVA 0x2773060
GameCore::Cache::City::Culture & Instance::EditCulture() {
    return m_kCulture;
}

// Linux XP2 RVA 0x27732e0
GameCore::Cache::City::Religion & Instance::EditReligion() {
    return m_kReligion;
}

// Linux XP2 RVA 0x2773560
GameCore::Cache::City::Trade & Instance::EditTrade() {
    return m_kTrade;
}

// Linux XP2 RVA 0x27737e0
GameCore::Cache::AI::CityBuild & Instance::EditCityAi() {
    return m_kCityAi;
}

// Linux XP2 RVA 0x2773800
const ::Data::TypedVariantMap & Instance::GetProperties() const {
    return m_kProperties;
}

// Linux XP2 RVA 0x2773a30
uint Instance::GetID() const {
    return m_kValues.m_kConstants.m_id;
}

// Linux XP2 RVA 0x2773aa0
GameCore::PlayerTypes Instance::GetOriginalOwner() const {
    return m_kValues.m_kConstants.m_eOriginalOwner;
}

// Linux XP2 RVA 0x2773ab0
GameCore::PlayerTypes Instance::GetOwnerBeforeOccupation() const {
    return m_kValues.m_kVariants.m_eOwnerBeforeOccupation;
}

// Linux XP2 RVA 0x2773ac0
int Instance::GetPopulation() const {
    return m_kValues.m_kVariants.m_iPopulation;
}

// Linux XP2 RVA 0x2773b20
bool Instance::IsCapital() const {
    return m_kValues.m_kVariants.m_bCapital;
}

// Linux XP2 RVA 0x2773b30
bool Instance::IsOriginalCapital() const {
    return m_kValues.m_kConstants.m_bOriginalCapital;
}

// Linux XP2 RVA 0x2773b40
bool Instance::IsOccupied() const {
    return m_kValues.m_kVariants.m_bOccupied;
}

// Linux XP2 RVA 0x277ebd0
const GameCore::Cache::City::Districts & Instance::GetDistricts() const {
    return m_kDistricts;
}

// Linux XP2 RVA 0x280ddc0
GameCore::Cache::City::CulturalIdentity & Instance::EditCulturalIdentity() {
    return m_kCulturalIdentity;
}

// Linux XP2 RVA 0x280fac0
GameCore::Cache::City::Power & Instance::EditPower() {
    return m_kPower;
}

// Linux XP2 RVA 0x28178a0
const GameCore::Cache::City::BuildQueue & Instance::GetBuildQueue() const {
    return m_kBuildQueue;
}

// Linux XP2 RVA 0x2c7a4f0
const GameCore::Cache::City::Citizens & Instance::GetCitizens() const {
    return m_kCitizens;
}

// Linux XP2 RVA 0x2c7a500
const GameCore::Cache::City::Growth & Instance::GetGrowth() const {
    return m_kGrowth;
}

// Linux XP2 RVA 0x2c7a510
const GameCore::Cache::City::Culture & Instance::GetCulture() const {
    return m_kCulture;
}

// Linux XP2 RVA 0x2c7a520
const GameCore::Cache::City::Gold & Instance::GetGold() const {
    return m_kGold;
}

// Linux XP2 RVA 0x2c7a530
const GameCore::Cache::City::Religion & Instance::GetReligion() const {
    return m_kReligion;
}

// Linux XP2 RVA 0x2c7a540
const GameCore::Cache::City::Power & Instance::GetPower() {
    return m_kPower;
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x27739c0
int Instance::GetX() const {
    return m_kValues.m_kConstants.m_kLocation.x;
}

// Linux XP2 RVA 0x27739d0
int Instance::GetY() const {
    return m_kValues.m_kConstants.m_kLocation.y;
}

// Linux XP2 RVA 0x271b340
GameCore::PlotCoord Instance::GetLocation() const {
    return m_kValues.m_kConstants.m_kLocation;
}

// Linux XP2 RVA 0x27737f0
char * Instance::GetName() const {
    return const_cast<char*>(m_kValues.m_kVariants.m_szName.c_str());
}

// Linux XP2 RVA 0x271a7c0
void Instance::Fill(const GameCore::City::Instance * pkCity, GameCore::Cache::City::Instance::Values & kValues) {
    Fill(pkCity, &kValues.m_kConstants);
    Fill(pkCity, &kValues.m_kVariants, false);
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
