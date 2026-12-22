#include "GameCore/Optional.inl"
#include "GameCore/InvalidID.hpp"
#include "GameCore/AI/CityManager.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "FixedPointT.inl"
#include "GameCore/CachedValue.inl"
#include "Types/Vector.inl"
#include "Types/StaticArray.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/ParentPtr.inl"
#include "String/BasicT.inl"
#include <algorithm>
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_YieldPerEra.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritory.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Economic/Shared/Instance.hpp"
#include "AutoVariableString.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/City/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/VariantMap.hpp"
#include "FAutoArchive.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/IInitializationParameters.hpp"
#include "GameCore/City/InitializationParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/Validation.hpp"
#include "TrackedValue.hpp"

namespace GameCore { extern int NUM_YIELD_TYPES; }
namespace GameCore { extern GameCore::YieldTypes YIELD_PRODUCTION; }
namespace GameCore { extern GameCore::YieldTypes YIELD_SCIENCE; }
namespace GameCore { extern GameCore::YieldTypes YIELD_CULTURE; }
namespace GameCore { extern GameCore::YieldTypes YIELD_GOLD; }
namespace GameCore { extern GameCore::YieldTypes YIELD_FOOD; }

namespace GameCore::City {

// Linux XP2 RVA 0x28969f0
GameCore::FixedPoint CalculateYieldFromBuildingType(
    const GameCore::Definition::BuildingReference& pkBuildingType,
    GameCore::YieldTypes eYield, bool bCityIsPowered, int iModifiedPowerYield) {
    FixedPoint xYield(0);
    if (!pkBuildingType) return xYield;

    for (const auto* pkYieldChange : pkBuildingType->GetYieldChanges()) {
        if (pkYieldChange && pkYieldChange->GetYieldReference() &&
            pkYieldChange->GetYieldReference()->GetCollectionIndex() == int(eYield)) {
            xYield += FixedPoint(pkYieldChange->GetYieldChange());
        }
    }
    if (bCityIsPowered) {
        for (const auto* pkYieldChange : Definitions::GetBuilding_YieldChangeBonusWithPowerDefinitions()) {
            if (pkYieldChange->GetBuildingTypeHash() == pkBuildingType->GetBuildingTypeHash() &&
                pkYieldChange->GetYieldReference() &&
                pkYieldChange->GetYieldReference()->GetCollectionIndex() != -1 &&
                pkYieldChange->GetYieldReference()->GetCollectionIndex() == int(eYield)) {
                xYield += FixedPoint(pkYieldChange->GetYieldChange());
                xYield += FixedPoint(iModifiedPowerYield);
            }
        }
    }
    return xYield;
}

// Linux XP2 RVA 0x2896bb0
GameCore::FixedPoint ApplyYieldModifiers(
    GameCore::FixedPoint xBuildingYield, GameCore::YieldTypes eYield,
    GameCore::BuildingTypes eBuildingType, const GameCore::City::Buildings& rCityBuildings) {
    xBuildingYield += FixedPoint(rCityBuildings.GetYieldChange(eBuildingType, eYield));
    const int iPlotIndex = rCityBuildings.GetBuildingLocation(eBuildingType);
    const auto* pPlot = Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (pPlot && pPlot->GetFeatureType() != GameCore::FeatureTypes(-1))
        xBuildingYield += FixedPoint(rCityBuildings.GetYieldChangeFromFeature(pPlot->GetFeatureType(), eYield));
    const int iModifier = rCityBuildings.GetYieldModifier(eBuildingType, eYield);
    if (iModifier != 0)
        xBuildingYield = xBuildingYield * FixedPoint(iModifier + 100) / FixedPoint(100);
    xBuildingYield += FixedPoint(rCityBuildings.GetYieldChangeCityStates(eBuildingType, eYield));
    return xBuildingYield;
}

// Linux XP2 RVA 0x2892010
Instance::Instance()
    : m_eOwnerBeforeOccupation(AutoVariableString("m_eOwnerBeforeOccupation"), m_syncArchive),
      m_eLiberator(AutoVariableString("m_eLiberator"), m_syncArchive),
      m_cityAiId(AutoVariableString("m_cityAiId"), m_syncArchive, GameCore::INVALID_ID, false),
      m_iPopulation(AutoVariableString("m_iPopulation"), m_syncArchive),
      m_bCapital(AutoVariableString("m_bCapital"), m_syncArchive, false, false),
      m_bOriginalCapital(AutoVariableString("m_bOriginalCapital"), m_syncArchive, false, false),
      m_bTransferring(AutoVariableString("m_bTransferring"), m_syncArchive, false, false),
      m_eLastTransferType(AutoVariableString("m_eLastTransferType"), m_syncArchive, GameCore::CityTransferTypes(0), false),
      m_eJustConqueredFrom(AutoVariableString("m_eJustConqueredFrom"), m_syncArchive, GameCore::PlayerTypes(-1), false),
      m_eJustRebelledFrom(AutoVariableString("m_eJustRebelledFrom"), m_syncArchive, GameCore::PlayerTypes(-1), false),
      m_iLastBarbarianInvasionTurn(AutoVariableString("m_iLastBarbarianInvasionTurn"), m_syncArchive, -1, false),
      m_bOccupied(AutoVariableString("m_bOccupied"), m_syncArchive, false, false),
      m_iLastWarmongerPenalty(AutoVariableString("m_iLastWarmongerPenalty"), m_syncArchive),
      m_iProductionUnitChanges(AutoVariableString("m_iProductionUnitChanges"), m_syncArchive, 0, false),
      m_iProductionBuildingChanges(AutoVariableString("m_iProductionBuildingChanges"), m_syncArchive, 0, false),
      m_iProductionDistrictChanges(AutoVariableString("m_iProductionDistrictChanges"), m_syncArchive, 0, false),
      m_iWonderEnvoy(AutoVariableString("m_iWonderEnvoy"), m_syncArchive, 0, false),
      m_aYieldModifiers(AutoVariableString("m_aYieldModifiers"), m_syncArchive),
      m_aFollowerYieldModifiers(AutoVariableString("m_aFollowerYieldModifiers"), m_syncArchive),
      m_aYieldModifiersPerGovernorTitle(AutoVariableString("m_aYieldModifiersPerGovernorTitle"), m_syncArchive),
      m_aYieldChanges(AutoVariableString("m_aYieldChanges"), m_syncArchive),
      m_aYieldPerDistrict(AutoVariableString("m_aYieldPerDistrict"), m_syncArchive),
      m_aYieldPerUnitComplete(AutoVariableString("m_aYieldPerUnitComplete"), m_syncArchive),
      m_aYieldPerBuildingComplete(AutoVariableString("m_aYieldPerBuildingComplete"), m_syncArchive),
      m_aYieldPerWonderComplete(AutoVariableString("m_aYieldPerWonderComplete"), m_syncArchive),
      m_aYieldModifierFromFaithCity(AutoVariableString("m_aYieldModifierFromFaithCity"), m_syncArchive),
      m_aYieldPerTerrainClassCities(AutoVariableString("m_aYieldPerTerrainClassCities"), m_syncArchive),
      m_aExtraYieldPerPopulation(AutoVariableString("m_aExtraYieldPerPopulation"), m_syncArchive),
      m_aAllowIncomingRegionalStackingCounts(AutoVariableString("m_aAllowIncomingRegionalStackingCounts"), m_syncArchive),
      m_aProjectYield(AutoVariableString("m_aProjectYield"), m_syncArchive),
      m_aCityHappinessModifierList(AutoVariableString("m_aCityHappinessModifierList"), m_syncArchive),
      m_aCityTerrainModifierList(AutoVariableString("m_aCityTerrainModifierList"), m_syncArchive),
      m_aCityImprovementValidTerrainList(AutoVariableString("m_aCityImprovementValidTerrainList"), m_syncArchive),
      m_aCityYieldPerTerrainClassCitiesImprovementList(AutoVariableString("m_aCityYieldPerTerrainClassCitiesImprovementList"), m_syncArchive),
      m_uiProjectYieldProjectHash(AutoVariableString("m_uiProjectYieldProjectHash"), m_syncArchive),
      m_iHousingPerDistrict(AutoVariableString("m_iHousingPerDistrict"), m_syncArchive),
      m_aDynamicBonuses(AutoVariableString("m_aDynamicBonuses"), m_syncArchive),
      m_aYieldPerTerrainType(AutoVariableString("m_aYieldPerTerrainType"), m_syncArchive),
      m_iMaxUnitLevel(AutoVariableString("m_iMaxUnitLevel"), m_syncArchive),
      m_xUnitExperienceModifier(AutoVariableString("m_xUnitExperienceModifier"), m_syncArchive),
      m_szName(AutoVariableString("m_szName"), m_syncArchive),
      m_kGold(AutoVariableString("m_kGold"), m_syncArchive),
      m_kGrowth(AutoVariableString("m_kGrowth"), m_syncArchive),
      m_kCombat(AutoVariableString("m_kCombat"), m_syncArchive),
      m_kReligion(AutoVariableString("m_kReligion"), m_syncArchive),
      m_kDistricts(AutoVariableString("m_kDistricts"), m_syncArchive),
      m_kCulture(AutoVariableString("m_kCulture"), m_syncArchive),
      m_kCitizens(AutoVariableString("m_kCitizens"), m_syncArchive),
      m_kBuildings(AutoVariableString("m_kBuildings"), m_syncArchive),
      m_kResources(AutoVariableString("m_kResources"), m_syncArchive),
      m_kTrade(AutoVariableString("m_kTrade"), m_syncArchive),
      m_kBuildQueue(AutoVariableString("m_kBuildQueue"), m_syncArchive),
      m_aiController(AutoVariableString("m_aiController"), m_syncArchive, GameCore::IDType(-1), false),
      m_iTurnCityFounded(AutoVariableString("m_iTurnCityFounded"), m_syncArchive),
      m_iAttacksPerTurn(AutoVariableString("m_iAttacksPerTurn"), m_syncArchive),
      m_iGreatPersonPointBonusPercent(AutoVariableString("m_iGreatPersonPointBonusPercent"), m_syncArchive),
      m_bSettlerConsumePop(AutoVariableString("m_bSettlerConsumePop"), m_syncArchive),
      m_aYieldPerFlood(AutoVariableString("m_aYieldPerFlood"), m_syncArchive),
      m_aAllowedImprovements(AutoVariableString("m_aAllowedImprovements"), m_syncArchive),
      m_aPopulationChangeOnCreation(AutoVariableString("m_aPopulationChangeOnCreation"), m_syncArchive),
      m_aYieldChangeBonusWithPowerModifier(AutoVariableString("m_aYieldChangeBonusWithPowerModifier"), m_syncArchive),
      m_iEspionageDefenseBonus(AutoVariableString("m_iEspionageDefenseBonus"), m_syncArchive),
      m_bProjectProduction(AutoVariableString("m_bProjectProduction"), m_syncArchive),
      m_iPreventBypassOuterDefenses(AutoVariableString("m_iPreventBypassOuterDefenses"), m_syncArchive),
      m_iPreventMeleeAttackOuterDefenses(AutoVariableString("m_iPreventMeleeAttackOuterDefenses"), m_syncArchive),
      m_kPower(AutoVariableString("m_kPower"), m_syncArchive),
      m_pCityBuildAI(nullptr) {
    m_kDistricts.edit().Initialize(this);
    m_kGold.edit().Initialize(this);
    m_kGrowth.edit().Initialize(this);
    m_kTurnManager.Initialize(this);
    m_kEventManager.Initialize(this);
    m_kCombat.edit().Initialize(this);
    m_kTrade.edit().Initialize(this);
    m_kCitizens.edit().Initialize(this);
    m_kCulture.edit().Initialize(this);
    m_kResources.edit().Initialize(this);
    m_kBuildQueue.edit().Initialize(this, GameCore::YIELD_PRODUCTION);
    m_kBuildings.edit().Initialize(this);
    m_kReligion.edit().Initialize(this);
    m_kCulturalIdentity.Initialize(this);
    m_kPower.edit().Initialize(this);
    SubscribeToSignals();
    m_syncArchive.getHeader().SetPriority(2);
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x2893ac0
Instance::~Instance() {
    UnsubscribeFromSignals();
    m_kResources.edit().Uninitialize();
    m_kEventManager.Uninitialize();
    m_kReligion.edit().Uninitialize();
    SetModifierObject(GameEffects::ModifierObjectReference());
    GameCore::Game::Instance* pkGame = Context::Globals::GetGame();
    GameEffects::Instance* gameEffects = pkGame->GetGameEffects();
    if (gameEffects) {
        GameEffects::Validation validation(*gameEffects);
        validation.Check_NoCityReferences(this);
    }
    Context::Globals::GetPlayer(m_eOwner.get()).GetCityManager().Destroy(m_pCityBuildAI);
}

// Linux XP2 RVA 0x1fcd170
const GameCore::AI::CityBuild & Instance::GetCityBuildAI() const {
    return *m_pCityBuildAI;
}

// Linux XP2 RVA 0x21274c0
GameCore::AI::CityBuild & Instance::EditCityBuildAI() {
    return *m_pCityBuildAI;
}

// Linux XP2 RVA 0x2717930
bool Instance::HasCityBuildAI() const {
    return m_pCityBuildAI != nullptr;
}

// Linux XP2 RVA 0x2894370
bool Instance::IsKindOf(uint uiType) const {
    return uiType == 0;
}

// Linux XP2 RVA 0x2894380
bool Instance::IsFinalKindOf(uint uiType) const {
    return uiType == 0;
}

// Linux XP2 RVA 0x28939b0
void Instance::SubscribeToSignals() {
    GameCore::Game::Instance* pkGame = Context::Globals::GetGame();
    if (!pkGame) return;
    GameCore::Game::Signals& kSignals = pkGame->GetSignals();
    m_kOnPlayerGaveInfluenceTokenHandle = kSignals.OnPlayerGaveInfluenceToken.Subscribe(
        [this](GameCore::Player::Instance* pkFrom, GameCore::Player::Instance* pkTo, int iTokens,
               GameCore::PlayerTypes, bool) {
            if (!pkFrom || !pkTo || pkTo->GetID() != GetOwner()) return;
            EditCulture().OnPlayerGaveInfluenceToken(pkFrom->GetID(), iTokens);
            EditReligion().OnPlayerGaveInfluenceToken(pkFrom->GetID(), iTokens);
        });
    m_kOnGreatPersonActivatedHandle = kSignals.OnGreatPersonActivated.Subscribe(
        [this](GameCore::Unit::Instance* pkUnit, GameCore::GreatPersonIndividualTypes eGreatPerson) {
            if (!pkUnit || pkUnit->GetOwner() != GetOwner()) return;
            EditCulture().OnGreatPersonExpended(pkUnit, eGreatPerson);
        });
}

// Linux XP2 RVA 0x2894b30
const char * Instance::GetName() const {
    return m_szName.get().c_str();
}

// Linux XP2 RVA 0x2894b50
void Instance::SetName(const char* pszName) {
    const bool bNameChanged = m_szName.get().GetLength() != 0 && m_szName.get() != pszName;
    {
        String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> kName(pszName);
        m_szName = std::move(kName);
    }
    if (bNameChanged) Context::Globals::GetGame()->GetSignals().OnCityRenamed.Dispatch(*this);
    if (GetLocation().IsValid())
        Reporting::Event::Send(Reporting::Event::Type(0xd4820ab3), GetComponentID());
}

// Linux XP2 RVA 0x2894940
bool Instance::IsStateLocked() const {
    return Game::GetInstance().IsGameStateLocked();
}

// Linux XP2 RVA 0x1fe56d0
bool Instance::IsCapital() const {
    return m_bCapital.get();
}

// Linux XP2 RVA 0x2bf0ec0
int Instance::GetLastBarbarianInvasionTurn() const {
    return m_iLastBarbarianInvasionTurn.get();
}

// Linux XP2 RVA 0x2bf0ed0
void Instance::SetLastBarbarianInvasionTurn(int iNewValue) {
    m_iLastBarbarianInvasionTurn = iNewValue;
}

// Linux XP2 RVA 0x21d5240
int Instance::GetYieldModifier(GameCore::YieldTypes eYield) const {
    return m_aYieldModifiers.get()[int(eYield)];
}

// Linux XP2 RVA 0x2420320
void Instance::ChangeUnitProductionBonus(int iValue) {
    m_iProductionUnitChanges.edit() += iValue;
}

// Linux XP2 RVA 0x289c260
int Instance::GetUnitProductionBonus() const {
    return m_iProductionUnitChanges.get();
}

// Linux XP2 RVA 0x24202c0
void Instance::ChangeBuildingProductionBonus(int iValue) {
    m_iProductionBuildingChanges.edit() += iValue;
}

// Linux XP2 RVA 0x289c2c0
int Instance::GetBuildingProductionBonus() const {
    return m_iProductionBuildingChanges.get();
}

// Linux XP2 RVA 0x24202f0
void Instance::ChangeDistrictProductionBonus(int iValue) {
    m_iProductionDistrictChanges.edit() += iValue;
}

// Linux XP2 RVA 0x289c290
int Instance::GetDistrictProductionBonus() const {
    return m_iProductionDistrictChanges.get();
}

// Linux XP2 RVA 0x2428590
void Instance::ChangeHousingPerDistrict(int iDelta) {
    m_iHousingPerDistrict.edit() += iDelta;
}

// Linux XP2 RVA 0x288c6c0
int Instance::GetHousingPerDistrict() const {
    return m_iHousingPerDistrict.get();
}

// Linux XP2 RVA 0x2420810
void Instance::ChangeYieldPerDistrict(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerDistrict.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x2428740
void Instance::ChangeExtraYieldPerPopulation(GameCore::YieldTypes eYield, GameCore::FixedPoint iDelta) {
    m_aExtraYieldPerPopulation.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x289c490
GameCore::FixedPoint Instance::GetExtraYieldPerPopulation(GameCore::YieldTypes eYield) const {
    return m_aExtraYieldPerPopulation.get()[int(eYield)];
}

// Linux XP2 RVA 0x2422c30
void Instance::ChangeMaxUnitLevel(int iDelta) {
    m_iMaxUnitLevel = m_iMaxUnitLevel.get() + iDelta;
}

// Linux XP2 RVA 0x2423b00
void Instance::ChangeWonderGrantEnvoys(int iDelta) {
    m_iWonderEnvoy = m_iWonderEnvoy.get() + iDelta;
}

// Linux XP2 RVA 0x2bd7b60
int Instance::GetWonderGrantEnvoys() const {
    return m_iWonderEnvoy.get();
}

// Linux XP2 RVA 0x2423bc0
void Instance::ChangeYieldPerUnitComplete(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerUnitComplete.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x285fe40
int Instance::GetYieldPerUnitComplete(GameCore::YieldTypes eYield) {
    return m_aYieldPerUnitComplete.get()[int(eYield)];
}

// Linux XP2 RVA 0x2423b50
void Instance::ChangeYieldPerBuildingComplete(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerBuildingComplete.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x2860280
int Instance::GetYieldPerBuildingComplete(GameCore::YieldTypes eYield) {
    return m_aYieldPerBuildingComplete.get()[int(eYield)];
}

// Linux XP2 RVA 0x2423b80
void Instance::ChangeYieldPerWonderComplete(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerWonderComplete.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x2860260
int Instance::GetYieldPerWonderComplete(GameCore::YieldTypes eYield) {
    return m_aYieldPerWonderComplete.get()[int(eYield)];
}

// Linux XP2 RVA 0x24207d0
void Instance::ChangeYieldModifierFromFaithCity(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldModifierFromFaithCity.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x26adbc0
int Instance::GetYieldModifierFromFaithCity(GameCore::YieldTypes eYield) const {
    return m_aYieldModifierFromFaithCity.get()[int(eYield)];
}

// Linux XP2 RVA 0x24284d0
void Instance::ChangeAttacksPerTurn(int iDelta) {
    m_iAttacksPerTurn = m_iAttacksPerTurn.get() + iDelta;
}

// Linux XP2 RVA 0x291cc00
int Instance::GetAttacksPerTurn() const {
    return m_iAttacksPerTurn.get();
}

// Linux XP2 RVA 0x2428560
void Instance::ChangeGreatPersonPointBonusPercent(int iDelta) {
    m_iGreatPersonPointBonusPercent = m_iGreatPersonPointBonusPercent.get() + iDelta;
}

// Linux XP2 RVA 0x2b146b0
int Instance::GetGreatPersonPointBonusPercent() const {
    return m_iGreatPersonPointBonusPercent.get();
}

// Linux XP2 RVA 0x24286e0
void Instance::SetSettlerConsumePop(bool bConsume) {
    m_bSettlerConsumePop = bConsume;
}

// Linux XP2 RVA 0x28214a0
bool Instance::GetSettlerConsumePop() const {
    return m_bSettlerConsumePop.get();
}

// Linux XP2 RVA 0x242b550
void Instance::ChangeYieldPerFlood(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerFlood.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x2bf6b70
int Instance::GetYieldPerFlood(GameCore::YieldTypes eYield) const {
    return m_aYieldPerFlood.get()[int(eYield)];
}

// Linux XP2 RVA 0x2420490
void Instance::ChangeEspionageDefenseBonus(int iDelta) {
    m_iEspionageDefenseBonus = m_iEspionageDefenseBonus.get() + iDelta;
}

// Linux XP2 RVA 0x2bea3e0
int Instance::GetEspionageDefenseBonus() const {
    return m_iEspionageDefenseBonus.get();
}

// Linux XP2 RVA 0x242b3b0
void Instance::ChangePopulationUnitCreated(int iDelta, GameCore::UnitTypes eUnit) {
    m_aPopulationChangeOnCreation.edit()[int(eUnit)] += iDelta;
}

// Linux XP2 RVA 0x242b590
void Instance::ChangeYieldPerTerrainClassCities(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerTerrainClassCities.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x242b510
void Instance::ChangeYieldChangesBonusWithPowerModifier(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldChangeBonusWithPowerModifier.edit()[int(eYield)] += iDelta;
}

// Linux XP2 RVA 0x289c340
int Instance::GetYieldChangesBonusWithPowerModifier(GameCore::YieldTypes eYield) const {
    return m_aYieldChangeBonusWithPowerModifier.get()[int(eYield)];
}

// Linux XP2 RVA 0x242b3f0
void Instance::SetPreventBypassOuterDefenses() {
    ++m_iPreventBypassOuterDefenses.edit();
}

// Linux XP2 RVA 0x242b410
void Instance::RemovePreventBypassOuterDefenses() {
    --m_iPreventBypassOuterDefenses.edit();
}

// Linux XP2 RVA 0x242b440
void Instance::SetPreventMeleeAttackOuterDefenses() {
    ++m_iPreventMeleeAttackOuterDefenses.edit();
}

// Linux XP2 RVA 0x242b460
void Instance::RemovePreventMeleeAttackOuterDefenses() {
    --m_iPreventMeleeAttackOuterDefenses.edit();
}

// Linux XP2 RVA 0x1fe24a0
const GameCore::City::Districts & Instance::GetDistricts() const {
    return m_kDistricts.get();
}

// Linux XP2 RVA 0x1fe4bd0
const GameCore::City::Citizens & Instance::GetCitizens() const {
    return m_kCitizens.get();
}

// Linux XP2 RVA 0x20de150
const GameCore::City::Culture & Instance::GetCulture() const {
    return m_kCulture.get();
}

// Linux XP2 RVA 0x200de00
const GameCore::City::Gold & Instance::GetGold() const {
    return m_kGold.get();
}

// Linux XP2 RVA 0x1fe4ba0
const GameCore::City::Growth & Instance::GetGrowth() const {
    return m_kGrowth.get();
}

// Linux XP2 RVA 0x1fcd0d0
const GameCore::City::BuildQueue & Instance::GetBuildQueue() const {
    return m_kBuildQueue.get();
}

// Linux XP2 RVA 0x1fe26d0
const GameCore::City::Buildings & Instance::GetBuildings() const {
    return m_kBuildings.get();
}

// Linux XP2 RVA 0x21d52f0
const GameCore::City::Combat & Instance::GetCombat() const {
    return m_kCombat.get();
}

// Linux XP2 RVA 0x2002a70
const GameCore::City::Religion & Instance::GetReligion() const {
    return m_kReligion.get();
}

// Linux XP2 RVA 0x2002be0
const GameCore::City::Resources & Instance::GetResources() const {
    return m_kResources.get();
}

// Linux XP2 RVA 0x20e0360
const GameCore::City::Trade & Instance::GetTrade() const {
    return m_kTrade.get();
}

// Linux XP2 RVA 0x1fe5be0
const GameCore::City::CulturalIdentity & Instance::GetCulturalIdentity() const {
    return m_kCulturalIdentity;
}

// Linux XP2 RVA 0x2428490
GameCore::City::CulturalIdentity & Instance::EditCulturalIdentity() {
    return m_kCulturalIdentity;
}

// Linux XP2 RVA 0x1fe5080
const GameCore::City::Power & Instance::GetPower() const {
    return m_kPower.get();
}

// Linux XP2 RVA 0x28bdee0
GameCore::City::TurnManager & Instance::EditTurnManager() {
    return m_kTurnManager;
}

// Linux XP2 RVA 0x1fe4b70
void Instance::SetCityBuildAI(GameCore::AI::CityBuild * ai) {
    m_pCityBuildAI = ai;
}

// Linux XP2 RVA 0x20214b0
GameCore::IDType Instance::GetAiController() const {
    return m_aiController.get();
}

// Linux XP2 RVA 0x20216e0
void Instance::SetAiController(GameCore::IDType controller) {
    m_aiController = controller;
}

// Linux XP2 RVA 0x28bcfb0
FAutoArchive & Instance::GetAutoArchive() {
    return m_syncArchive;
}

// Linux XP2 RVA 0x2898eb0
void Instance::AddCityAllowedImprovement(GameCore::ImprovementTypes eImprovement) {
    m_aAllowedImprovements.edit().push_back(eImprovement);
}

// Linux XP2 RVA 0x2898710
const GameCore::District::Instance & Instance::GetDistrict() const {
    return *m_kDistricts.get().GetDistrictAt(m_kLocation.get());
}

// Linux XP2 RVA 0x2898730
GameCore::District::Instance & Instance::EditDistrict() {
    return *m_kDistricts.edit().EditDistrictAt(m_kLocation.get());
}

// Linux XP2 RVA 0x2898760
bool Instance::HasDistrict() const {
    return m_kDistricts.get().GetDistrictAt(m_kLocation.get()) != nullptr;
}

// Linux XP2 RVA 0x2899300
GameEffects::ModifierObjectReference Instance::GetModifierObject() const {
    return m_ModifierObject;
}

// Linux XP2 RVA 0x28942c0
void Instance::UnsubscribeFromSignals() {
    if (!Context::Globals::GetGame()) return;
    m_kOnPlayerGaveInfluenceTokenHandle.Unsubscribe();
    m_kOnGreatPersonActivatedHandle.Unsubscribe();
    m_kOnBuildingConstructedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x28992e0
bool Instance::IsCityState() const {
    return Context::Globals::GetPlayer(m_eOwner.get()).GetLevel() ==
           CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x206e2e0
GameCore::PlayerTypes GameCore::City::Instance::GetOwnerBeforeOccupation() const { return m_eOwnerBeforeOccupation.get(); }

// Linux XP2 RVA 0x2713030
GameCore::PlayerTypes GameCore::City::Instance::GetLiberator() const { return m_eLiberator.get(); }

// Linux XP2 RVA 0x1fe4bc0
int GameCore::City::Instance::GetPopulation() const { return m_iPopulation.get(); }

// Linux XP2 RVA 0x2002a40
bool GameCore::City::Instance::IsOriginalCapital() const { return m_bOriginalCapital.get(); }

// Linux XP2 RVA 0x2424f70
GameCore::CityTransferTypes GameCore::City::Instance::GetLastTransferType() const { return m_eLastTransferType.get(); }

// Linux XP2 RVA 0x206e2d0
GameCore::PlayerTypes GameCore::City::Instance::GetJustConqueredFrom() const { return m_eJustConqueredFrom.get(); }

// Linux XP2 RVA 0x206e2f0
GameCore::PlayerTypes GameCore::City::Instance::GetJustRebelledFrom() const { return m_eJustRebelledFrom.get(); }

// Linux XP2 RVA 0x242a030
bool GameCore::City::Instance::IsTransferring() const { return m_bTransferring.get(); }

// Linux XP2 RVA 0x2d8f8e0
bool GameCore::City::Instance::GetProjectProduction() { return m_bProjectProduction.get(); }

// Linux XP2 RVA 0x1fe5950
int GameCore::City::Instance::GetTurnCityFounded() const { return m_iTurnCityFounded.get(); }

namespace GameCore::City {

// Linux XP2 RVA 0x26f92d0
bool Instance::GetPreventBypassOuterDefenses() const {
    return m_iPreventBypassOuterDefenses.get() > 0;
}

// Linux XP2 RVA 0x26f92e0
bool Instance::GetPreventMeleeAttackOuterDefenses() const {
    return m_iPreventMeleeAttackOuterDefenses.get() > 0;
}

// Linux XP2 RVA 0x2705c90
int Instance::GetPopulationUnitCreated(GameCore::UnitTypes eUnit) const {
    return m_aPopulationChangeOnCreation.get()[int(eUnit)];
}

// Linux XP2 RVA 0x281a2b0
void Instance::SetJustConqueredFrom(GameCore::PlayerTypes eNewValue) {
    m_eJustConqueredFrom = eNewValue;
}

// Linux XP2 RVA 0x281a2d0
void Instance::SetOwnerBeforeOccupation(GameCore::PlayerTypes ePreviousOwner) {
    m_eOwnerBeforeOccupation = ePreviousOwner;
}

// Linux XP2 RVA 0x2820600
void Instance::SetJustRebelledFrom(GameCore::PlayerTypes eNewValue) {
    m_eJustRebelledFrom = eNewValue;
}

// Linux XP2 RVA 0x2820620
void Instance::SetLiberator(GameCore::PlayerTypes eLiberator) {
    m_eLiberator = eLiberator;
}

// Linux XP2 RVA 0x2891fc0
void Instance::ResetCache() {
    m_aCachedYields.assign(Definitions::GetYieldDefinitions().GetCount(), CachedValue<FixedPoint>());
}

// Linux XP2 RVA 0x2894950
void Instance::OnGameStateLocked(bool bState) {
    if (bState) for (auto& value : m_aCachedYields) value.Reset();
}

// Linux XP2 RVA 0x2894ea0
GameAttribute Instance::CalculateYield(GameCore::YieldTypes eYield, bool bIncludeSteps) const {
    return CalculateYield(eYield, m_kBuildQueue.get().GetCurrentProductionKind(), bIncludeSteps);
}

// Linux XP2 RVA 0x2894ee0
GameAttribute Instance::CalculateYield(GameCore::YieldTypes eYield,
    GameCore::City::ProductionKind eProductionKind, bool bIncludeSteps) const {
    GameAttribute attr(bIncludeSteps, FixedPoint(0), FixedPoint(0));
    attr.Modifier().SetMinValue(FixedPoint(-100));
    attr.Base().ReserveSteps(16);
    attr.Modifier().ReserveSteps(8);

    attr.Base().AddStep(GetYieldFromTiles(eYield), "LOC_CITY_YIELD_FROM_TILES_SUMMARY_TOOLTIP");
    attr.Base().AddStep(CalculateYieldFromBuildings(eYield, bIncludeSteps),
        "LOC_CITY_YIELD_FROM_BUILDINGS_SUMMARY_TOOLTIP");
    attr.Base().AddStep(GetYieldFromPopulation(eYield), "LOC_CITY_YIELD_FROM_POPULATION_TOOLTIP");
    attr.Base().AddStep(CalculateYieldFromDistricts(eYield, bIncludeSteps),
        "LOC_CITY_YIELD_FROM_DISTRICTS_SUMMARY_TOOLTIP");
    attr.Base().AddStep(GetYieldFromOutgoingTradeRoutes(eYield),
        "LOC_CITY_YIELD_FROM_OUTGOING_TRADE_ROUTES_TOOLTIP");
    attr.Base().AddStep(GetYieldFromIncomingTradeRoutes(eYield),
        "LOC_CITY_YIELD_FROM_INCOMING_TRADE_ROUTES_TOOLTIP");
    attr.Base().AddStep(GetYieldFromMajorTradePartners(eYield),
        "LOC_CITY_YIELD_FROM_MAJOR_TRADE_PARTNERS_TOOLTIP");
    attr.Base().AddStep(m_kTrade.get().GetYieldFromForeignRoutesPassingThrough(eYield),
        "LOC_CITY_YIELD_FROM_PASSING_TRADE_ROUTES_TOOLTIP");
    attr.Base().AddStep(FixedPoint(GetBuildings().GetYieldFromGreatWorks(eYield)),
        "LOC_CITY_YIELD_FROM_GREATWORKS_TOOLTIP");
    attr.Base().AddStep(FixedPoint(GetResources().GetCalculatedResourceYieldByCount(eYield)),
        "LOC_CITY_YIELD_FROM_RESOURCES_TOOLTIP");
    attr.Base().AddStep(FixedPoint(GetResources().GetCalculatedYieldByNumberOfResources(eYield)),
        "LOC_CITY_YIELD_FROM_RESOURCES_TOOLTIP");
    attr.Base().AddStep(FixedPoint(CalculateYieldPerTerrainType(eYield)),
        "LOC_CITY_YIELD_FROM_TERRAIN_TOOLTIP");
    attr.Base().AddStep(FixedPoint(m_aYieldChanges.get()[int(eYield)]),
        "LOC_CITY_YIELD_FROM_GAMEEFFECTS_TOOLTIP");

    const FixedPoint xProjectYield = m_aProjectYield.get()[int(eYield)];
    if (xProjectYield > FixedPoint(0)) {
        const auto* pkProjectInfo = Definitions::GetProjectDefinitions().Find(
            m_uiProjectYieldProjectHash.get());
        if (pkProjectInfo)
            attr.Base().AddStep(xProjectYield, "LOC_CITY_YIELD_FROM_PROJECT_TOOLTIP", pkProjectInfo->GetName());
        else
            attr.Base().AddStep(xProjectYield, "LOC_CITY_YIELD_FROM_PROJECT_TOOLTIP", "LOC_PROJECT_NAME");
    }

    FixedPoint xYieldOffsetFromFaith = Rules::Economic::Get().GetYieldOffsetFromFaith(eYield, *this);
    if (xYieldOffsetFromFaith > FixedPoint(0))
        attr.Base().AddStep(xYieldOffsetFromFaith, "LOC_CITY_YIELD_FROM_FAITH");

    AddProductionSpecificYield(attr, eYield, eProductionKind);
    if (eYield == YIELD_GOLD)
        attr.Base().AddStep(GetGold().GetGoldFromCitizens(), "LOC_CITY_GOLD_FROM_POPULATION");

    const GameCore::ReligionTypes eMajorityReligion = GetReligion().GetMajorityReligion();
    if (eMajorityReligion > GameCore::ReligionTypes(-1)) {
        const GameCore::Game::ReligionData* pkReligion = GameCore::Game::Religion::Get().GetReligion(eMajorityReligion);
        if (pkReligion) {
            const GameCore::PlayerTypes eOwner = GetOwner();
            const GameCore::PlayerTypes eFounder = pkReligion->m_eFounder;
            const GameCore::Player::Instance* pkFoundingPlayer =
                GameCore::Player::Manager::Get().GetValidPlayer(eFounder);
            if (pkFoundingPlayer) {
                const GameCore::Player::Religion& kFoundingPlayerReligion = pkFoundingPlayer->GetReligion();
                const GameCore::BuildingTypes eBuilding = kFoundingPlayerReligion.GetWorshipBuilding();
                const GameCore::City::Buildings& thisCityBuildings = GetBuildings();
                if (eBuilding != GameCore::BuildingTypes(-1) && thisCityBuildings.HasBuilding(eBuilding)) {
                    const FixedPoint fromReligiousBuildings(
                        kFoundingPlayerReligion.GetReligiousBuildingYieldMultiplier(eYield, eOwner == eFounder));
                    attr.Modifier().AddStep(fromReligiousBuildings,
                        "LOC_CITY_YIELD_FROM_RELIGIOUS_BUILDINGS_TOOLTIP");
                }
            }
        }
    }

    const int iFollowerModifier = m_aFollowerYieldModifiers.get()[int(eYield)];
    if (iFollowerModifier != 0) {
        const int iNumFollowers = GetReligion().GetNumFollowers(eMajorityReligion);
        FixedPoint value(iNumFollowers * iFollowerModifier);
        attr.Modifier().AddStep(value, "LOC_CITY_YIELD_FROM_RELIGIOUS_FOLLOWERS_TOOLTIP", iNumFollowers);
    }

    const FixedPoint xPerGovernorTitleModifier = GetYieldModifierPerGovernorTitle(eYield);
    if (xPerGovernorTitleModifier != FixedPoint(0)) {
        const GameCore::Player::Governors& kPlayerGovernors =
            GameCore::Player::Governors::Get(GetOwner());
        const GameCore::Governor::Instance* const pkGovernor =
            kPlayerGovernors.GetAssignedGovernor(GetComponentID());
        if (pkGovernor && pkGovernor->IsEstablished()) {
            const int iNumTitles = pkGovernor->GetNumTitles();
            FixedPoint value = xPerGovernorTitleModifier * FixedPoint(iNumTitles);
            attr.Modifier().AddStep(value,
                "LOC_CITY_YIELD_MODIFIER_PER_GOVERNOR_TITLE_TOOLTIP", iNumTitles);
        }
    }

    FixedPoint xGameEffectModifier(m_aYieldModifiers.get()[int(eYield)]);
    xGameEffectModifier += FixedPoint(Context::Globals::GetPlayer(GetOwner()).GetDiplomacy()
        .GetCurrentDiplomaticYieldModifier(eYield));
    attr.Modifier().AddStep(xGameEffectModifier, "LOC_CITY_YIELD_FROM_MODIFIER_GAMEEFFECTS_TOOLTIP");

    FixedPoint xPowerModifier = Rules::Economic::Get().GetPowerYieldModifier(eYield, *this);
    attr.Modifier().AddStep(xPowerModifier, "LOC_CITY_YIELD_FROM_POWER");
    if (eYield != YIELD_FOOD) {
        const GameCore::HappinessTypes eHappiness = GetGrowth().GetHappiness();
        const FixedPoint xHappinessModifier = Rules::Economic::Get().
            GetHappinessNonFoodYieldModifier(*this, eHappiness, eYield);
        attr.Modifier().AddStep(xHappinessModifier, "LOC_CITY_YIELD_FROM_HAPPINESS_TOOLTIP");
    }

    const GameCore::LoyaltyLevels eLoyaltyLevel = GetCulturalIdentity().GetLoyaltyLevel();
    if (eLoyaltyLevel != GameCore::LoyaltyLevels(-1)) {
        const auto& kLoyaltyLevels = Definitions::GetLoyaltyLevelDefinitions();
        FixedPoint xMod(kLoyaltyLevels.At(unsigned(eLoyaltyLevel))->GetYieldChange());
        if (xMod != FixedPoint(0)) {
            const FixedPoint xLoyaltyMod(int(xMod.AsFloat() * 100.0));
            attr.Modifier().AddStep(xLoyaltyMod, "LOC_CITY_YIELD_FROM_LOYALTY_TOOLTIP",
                kLoyaltyLevels.At(unsigned(eLoyaltyLevel))->GetName());
        }
    }

    attr.Base().ShrinkToFit();
    attr.Modifier().ShrinkToFit();
    return attr;
}

// Linux XP2 RVA 0x2896290
GameCore::FixedPoint Instance::GetYieldFromOutgoingTradeRoutes(GameCore::YieldTypes eYield) const {
    return GameCore::Trade::Manager::Get().CalculateYieldFromOutgoingRoutes(GetComponentID(), eYield);
}

// Linux XP2 RVA 0x28962e0
GameCore::FixedPoint Instance::GetYieldFromIncomingTradeRoutes(GameCore::YieldTypes eYield) const {
    return GameCore::Trade::Manager::Get().CalculateYieldFromIncomingRoutes(GetComponentID(), eYield);
}

// Linux XP2 RVA 0x2897370
GameCore::FixedPoint Instance::GetYield(GameCore::YieldTypes eYield, GameCore::City::ProductionKind eProductionType) const {
    return CalculateYield(eYield, eProductionType, false).Value();
}

// Linux XP2 RVA 0x28973c0
GameCore::FixedPoint Instance::GetYieldFromBuildings(GameCore::YieldTypes eYield) const {
    return CalculateYieldFromBuildings(eYield, false).Value();
}

// Linux XP2 RVA 0x2895b60
TrackedValue Instance::CalculateYieldFromBuildings(GameCore::YieldTypes eYield, bool bIncludeSteps) const {
    TrackedValue value(bIncludeSteps, FixedPoint(0));
    const auto& rBuildingTypes = Definitions::GetBuildingDefinitions();
    const uint uiNumBuildingTypes = rBuildingTypes.GetCount();
    for (uint uiBuildingType = 0; uiBuildingType < uiNumBuildingTypes; ++uiBuildingType) {
        const GameCore::Definition::Building* pkBuildingType = rBuildingTypes.At(uiBuildingType);
        if (!pkBuildingType) return TrackedValue(bIncludeSteps, FixedPoint(0));
        const GameCore::BuildingTypes eBuildingType = GameCore::BuildingTypes(uiBuildingType);
        FixedPoint xYield(0);
        const int iRange = pkBuildingType->GetRegionalRange();
        if (iRange <= 0) {
            xYield = CalculateYieldFromOwnedBuilding(eBuildingType, eYield);
        } else {
            FixedPoint xTotalYieldFromRegional(0);
            FixedPoint xBestYieldFromRegional(0);
            const auto findBestRegionalYield = [this, eYield, &xBestYieldFromRegional](
                const GameCore::BuildingTypes& eBuildingInCategory,
                FixedPoint& xTotalYieldFromRegional) {
                xTotalYieldFromRegional = FixedPoint(0);
                const auto& cities = Context::Globals::GetPlayer(GetOwner()).GetCities();
                for (auto it = cities.begin(); it != cities.end(); ++it) {
                    const GameCore::City::Instance& rCity = *it;
                    const GameCore::City::Buildings& rCityBuildings = rCity.GetBuildings();
                    if (!rCityBuildings.HasBuilding(eBuildingInCategory) ||
                        rCityBuildings.IsPillaged(eBuildingInCategory)) continue;
                    const int iPlotIndex = rCityBuildings.GetBuildingLocation(eBuildingInCategory);
                    const GameCore::Map::Plot::Instance* pkPlot =
                        Context::Globals::GetMap()->GetPlot(iPlotIndex);
                    if (!pkPlot) continue;
                    const GameCore::District::Instance* pkPlotDistrict =
                        GameCore::City::CManager::GetDistrict(pkPlot->GetCityAttributes().GetDistrict());
                    const auto* pkRegionalBuilding =
                        Definitions::GetBuildingDefinitions().Find(unsigned(eBuildingInCategory));
                    if (!pkRegionalBuilding) continue;
                    const int iBuildingInSameCategoryRange = pkRegionalBuilding->GetRegionalRange();
                    const int iExtraRegionalRange = pkPlotDistrict ? pkPlotDistrict->GetExtraRegionalRange() : 0;
                    if (Context::Globals::GetMap()->GetPlotDistance(GetLocation(), pkPlot->GetLocation()) >
                        iBuildingInSameCategoryRange + iExtraRegionalRange) continue;

                    const bool bPowered = rCity.GetPower().IsFullyPowered();
                    const FixedPoint xBaseYield = GameCore::City::CalculateYieldFromBuildingType(
                        pkRegionalBuilding, eYield, bPowered,
                        rCity.GetYieldChangesBonusWithPowerModifier(eYield));
                    FixedPoint xYieldFromRegional = xBaseYield;
                    if (&rCity == this) {
                        xYieldFromRegional = GameCore::City::ApplyYieldModifiers(xBaseYield,
                            eYield, eBuildingInCategory, rCityBuildings);
                    }
                    if (pkPlotDistrict)
                        xYieldFromRegional += FixedPoint(pkPlotDistrict->GetExtraRegionalYield(eYield));
                    xTotalYieldFromRegional += xYieldFromRegional;
                    if (xYieldFromRegional > xBestYieldFromRegional)
                        xBestYieldFromRegional = xYieldFromRegional;
                }
            };
            findBestRegionalYield(eBuildingType, xTotalYieldFromRegional);
            if (IsAllowIncomingRegionalStacking(eYield)) {
                xYield = xTotalYieldFromRegional;
            } else {
                GameCore::BuildingTypes eBestBuildingInCategory = eBuildingType;
                FixedPoint xBestYieldInCategory = xBestYieldFromRegional;
                for (const auto* pkMutuallyExclusiveInfo : pkBuildingType->GetMutuallyExclusiveBuildingReference()) {
                    if (!pkMutuallyExclusiveInfo ||
                        !pkMutuallyExclusiveInfo->GetMutuallyExclusiveBuildingReference()) continue;
                    const GameCore::BuildingTypes eBuildingInCategory = GameCore::BuildingTypes(
                        pkMutuallyExclusiveInfo->GetMutuallyExclusiveBuildingReference()->GetCollectionIndex());
                    if (eBuildingInCategory == eBuildingType || eBuildingInCategory == GameCore::BuildingTypes(-1))
                        continue;
                    FixedPoint xYieldInCategory(0);
                    FixedPoint xBestYieldFromRegionalInCategory(0);
                    const auto findYieldInCategory = [this, eYield, &xBestYieldFromRegionalInCategory](
                        const GameCore::BuildingTypes& eBuilding, FixedPoint& xTotal) {
                        xTotal = FixedPoint(0);
                        const auto& cities = Context::Globals::GetPlayer(GetOwner()).GetCities();
                        for (auto it = cities.begin(); it != cities.end(); ++it) {
                            const GameCore::City::Instance& rCity = *it;
                            const GameCore::City::Buildings& rCityBuildings = rCity.GetBuildings();
                            if (!rCityBuildings.HasBuilding(eBuilding) || rCityBuildings.IsPillaged(eBuilding)) continue;
                            const int iPlotIndex = rCityBuildings.GetBuildingLocation(eBuilding);
                            const GameCore::Map::Plot::Instance* pkPlot =
                                Context::Globals::GetMap()->GetPlot(iPlotIndex);
                            if (!pkPlot) continue;
                            const GameCore::District::Instance* pkPlotDistrict =
                                GameCore::City::CManager::GetDistrict(pkPlot->GetCityAttributes().GetDistrict());
                            const auto* pkBuilding = Definitions::GetBuildingDefinitions().Find(unsigned(eBuilding));
                            if (!pkBuilding) continue;
                            const int iRangeInCategory = pkBuilding->GetRegionalRange();
                            const int iExtraRange = pkPlotDistrict ? pkPlotDistrict->GetExtraRegionalRange() : 0;
                            if (Context::Globals::GetMap()->GetPlotDistance(GetLocation(), pkPlot->GetLocation()) >
                                iRangeInCategory + iExtraRange) continue;
                            const bool bPowered = rCity.GetPower().IsFullyPowered();
                            const FixedPoint xBase = GameCore::City::CalculateYieldFromBuildingType(
                                pkBuilding, eYield, bPowered, rCity.GetYieldChangesBonusWithPowerModifier(eYield));
                            FixedPoint xYield = xBase;
                            if (&rCity == this)
                                xYield = GameCore::City::ApplyYieldModifiers(xBase, eYield, eBuilding, rCityBuildings);
                            if (pkPlotDistrict) xYield += FixedPoint(pkPlotDistrict->GetExtraRegionalYield(eYield));
                            xTotal += xYield;
                            if (xYield > xBestYieldFromRegionalInCategory)
                                xBestYieldFromRegionalInCategory = xYield;
                        }
                    };
                    findYieldInCategory(eBuildingInCategory, xYieldInCategory);
                    const auto* pkBuildingInCategoryInfo =
                        Definitions::GetBuildingDefinitions().Find(unsigned(eBuildingInCategory));
                    const auto* pkBestBuildingInCategoryInfo =
                        Definitions::GetBuildingDefinitions().Find(unsigned(eBestBuildingInCategory));
                    if (pkBuildingInCategoryInfo && pkBestBuildingInCategoryInfo &&
                        (xBestYieldFromRegionalInCategory > xBestYieldInCategory ||
                         (xBestYieldFromRegionalInCategory == xBestYieldInCategory &&
                          (pkBuildingInCategoryInfo->GetCost() > pkBestBuildingInCategoryInfo->GetCost() ||
                           (pkBuildingInCategoryInfo->GetCost() == pkBestBuildingInCategoryInfo->GetCost() &&
                            pkBuildingInCategoryInfo->GetCollectionIndex() >
                                pkBestBuildingInCategoryInfo->GetCollectionIndex()))))) {
                        xBestYieldInCategory = xBestYieldFromRegionalInCategory;
                        eBestBuildingInCategory = eBuildingInCategory;
                    }
                }
                if (eBestBuildingInCategory != eBuildingType) continue;
                xYield = xBestYieldInCategory;
            }
        }
        if (xYield != FixedPoint(0))
            value.AddStep(xYield, "LOC_CITY_YIELD_FROM_BUILDINGS_TOOLTIP", pkBuildingType->GetName());
    }
    value.ShrinkToFit();
    return value;
}

// Linux XP2 RVA 0x2895950
GameCore::FixedPoint Instance::GetYieldFromTiles(GameCore::YieldTypes eYield) const {
    FixedPoint value(0);
    const int iNumPlotsAroundCity = CityHexspace::GetNumPlots();
    for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
        const GameCore::Map::Plot::Instance* pPlot = CityHexspace::GetPlotFromCityIndex(this, iI);
        if (!pPlot) continue;
        const int iNumWorkers = m_kCitizens.get().GetPlotWorkers(pPlot);
        if (iNumWorkers > 0)
            value += FixedPoint(iNumWorkers * pPlot->GetYield(eYield, m_eOwner.get(), false));
    }
    if (IsCapital()) {
        const auto& yieldDefinitions = Definitions::GetImprovement_YieldsOutsideTerritoryDefinitions();
        auto it = yieldDefinitions.begin();
        const auto end = yieldDefinitions.end();
        for (; it != end; ++it) {
            const auto& improvementDefinitions = Definitions::GetImprovementDefinitions();
            const auto* pImproveDef = improvementDefinitions.Find((*it)->GetImprovementTypeHash());
            if (!pImproveDef) continue;
            const auto& improvements = Context::Globals::GetPlayer(GetOwner()).GetImprovements();
            const auto& improvementPlots = improvements.GetImprovementPlots();
            auto plotIt = improvementPlots.begin();
            const auto plotEnd = improvementPlots.end();
            for (; plotIt != plotEnd; ++plotIt) {
                const auto* pPlot = Context::Globals::GetMap()->GetPlot(*plotIt);
                if (!pPlot || pPlot->GetImprovementType() == GameCore::ImprovementTypes(-1) ||
                    pPlot->GetImprovementType() !=
                        GameCore::ImprovementTypes(pImproveDef->GetCollectionIndex())) continue;
                value += FixedPoint(pPlot->GetYield(eYield, m_eOwner.get(), false));
            }
        }
    }
    return value;
}

// Linux XP2 RVA 0x2895f50
GameCore::FixedPoint Instance::GetYieldFromPopulation(GameCore::YieldTypes eYield) const {
    FixedPoint xPopulationYield(0);
    if (eYield == YIELD_SCIENCE) {
        xPopulationYield += FixedPoint(GetPopulation());
        xPopulationYield = xPopulationYield *
            FixedPoint(Context::Globals::GetParameters()->SCIENCE_PERCENTAGE_YIELD_PER_POP()) / FixedPoint(100);
    } else if (eYield == YIELD_CULTURE) {
        xPopulationYield += FixedPoint(GetPopulation());
        xPopulationYield = xPopulationYield *
            FixedPoint(Context::Globals::GetParameters()->CULTURE_PERCENTAGE_YIELD_PER_POP()) / FixedPoint(100);
    } else if (eYield == YIELD_GOLD) {
        const int iUnassignedCitizens = GetCitizens().GetNumUnassignedCitizens();
        if (iUnassignedCitizens > 0) {
            xPopulationYield += FixedPoint(iUnassignedCitizens);
            xPopulationYield = xPopulationYield *
                FixedPoint(Context::Globals::GetParameters()->GOLD_PERCENTAGE_YIELD_PER_UNASSIGNED_POP()) /
                FixedPoint(100);
        }
    }
    xPopulationYield += GetExtraYieldPerPopulation(eYield) * FixedPoint(GetPopulation());
    return xPopulationYield;
}

// Linux XP2 RVA 0x2896100
TrackedValue Instance::CalculateYieldFromDistricts(GameCore::YieldTypes eYield, bool bIncludeSteps) const {
    FixedPoint xZero(0);
    TrackedValue tv(bIncludeSteps, xZero);
    auto it = m_kDistricts.get().Begin();
    while (it != m_kDistricts.get().End()) {
        const GameCore::District::Instance* pkDistrict = m_kDistricts.get().Find(*it);
        if (pkDistrict && pkDistrict->IsComplete()) {
            const int iYield = pkDistrict->GetYield(eYield);
            tv.AddStep(FixedPoint(iYield), "LOC_CITY_YIELD_FROM_DISTRICTS_TOOLTIP", pkDistrict->GetName());
        }
        ++it;
    }
    if (m_aYieldPerDistrict.get()[int(eYield)] > 0) {
        int numDistricts = GetDistricts().GetNumDistricts(true, true, false, true, true);
        const int fromNumDistricts = numDistricts * m_aYieldPerDistrict.get()[int(eYield)];
        tv.AddStep(FixedPoint(fromNumDistricts), "LOC_CITY_YIELD_FROM_NUM_DISTRICTS_TOOLTIP", numDistricts);
    }
    tv.ShrinkToFit();
    return tv;
}

// Linux XP2 RVA 0x28963f0
int Instance::CalculateYieldPerTerrainType(GameCore::YieldTypes eYield) const {
    auto it = m_aYieldPerTerrainType.get().begin();
    int iReturn = 0;
    for (; it != m_aYieldPerTerrainType.get().end(); ++it) {
        if (it->m_eYieldType != eYield) continue;
        const GameCore::TerrainTypes eTerrainType = it->m_eTerrainType;
        const FixedPoint xMultiplier = it->m_xAmount;
        int iTerrainAmount = 0;
        const int iNumPlotsAroundCity = CityHexspace::GetNumPlots();
        for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
            const GameCore::Map::Plot::Instance* pPlot = CityHexspace::GetPlotFromCityIndex(this, iI);
            if (!pPlot) continue;
            const GameCore::City::Instance* pWorkingCity =
                Context::Globals::GetMap()->GetCityPlots().GetWorkingCity(pPlot->GetLocation());
            if (!pWorkingCity || pWorkingCity->GetID() != GetID()) continue;
            const GameCore::TerrainTypes eTerrain = pPlot->GetTerrainType();
            if (eTerrain != GameCore::TerrainTypes(-1) && eTerrain == eTerrainType) ++iTerrainAmount;
        }
        iReturn += (FixedPoint(iTerrainAmount) * xMultiplier).Floor();
    }
    return iReturn;
}

// Linux XP2 RVA 0x2897020
GameCore::FixedPoint Instance::CalculateYieldFromOwnedBuilding(
    GameCore::BuildingTypes eBuildingType, GameCore::YieldTypes eYield) const {
    if (!m_kBuildings.get().HasBuilding(eBuildingType) ||
        m_kBuildings.get().IsPillaged(eBuildingType)) return FixedPoint(0);
    const auto* pkBuildingType = Definitions::GetBuildingDefinitions().At(unsigned(eBuildingType));
    if (!pkBuildingType) return FixedPoint(0);

    const bool bPowered = GetPower().IsFullyPowered();
    const int iPowerYield = GetYieldChangesBonusWithPowerModifier(eYield);
    FixedPoint xBaseYield = GameCore::City::CalculateYieldFromBuildingType(
        pkBuildingType, eYield, bPowered, iPowerYield);
    const GameCore::City::Buildings& thisCityBuildings = GetBuildings();
    const int iErasSinceConstruction = int(GameCore::Game::Eras::Get().GetCurrentEra()) -
        int(thisCityBuildings.GetEraCreated(eBuildingType));
    if (iErasSinceConstruction > 0) {
        const auto& kBuildingDefs = Definitions::GetBuildingDefinitions();
        const auto& kEraDefs = Definitions::GetBuilding_YieldPerEraDefinitions();
        for (const auto* kDef : kEraDefs) {
            if (!kBuildingDefs.Find(kDef->GetBuildingTypeHash()) ||
                kBuildingDefs.Find(kDef->GetBuildingTypeHash())->GetCollectionIndex() != int(eBuildingType)) continue;
            const GameCore::YieldTypes eLoopYield =
                GameCore::Definition::Utility::NameToYieldType(kDef->GetYieldTypeHash());
            if (eLoopYield != eYield) continue;
            const int iYieldPerEra = kDef->GetYieldChange() * iErasSinceConstruction;
            xBaseYield += FixedPoint(iYieldPerEra);
        }
    }
    FixedPoint xBuildingYield = GameCore::City::ApplyYieldModifiers(
        xBaseYield, eYield, eBuildingType, thisCityBuildings);
    if (pkBuildingType->GetRegionalRange() > 0) {
        const int iPlotIndex = thisCityBuildings.GetBuildingLocation(eBuildingType);
        const GameCore::District::Instance* pkPlotDistrict = GameCore::City::CManager::GetDistrictAt(iPlotIndex);
        if (pkPlotDistrict) xBuildingYield += FixedPoint(pkPlotDistrict->GetExtraRegionalYield(eYield));
    }
    return xBuildingYield;
}

// Linux XP2 RVA 0x2897410
GameCore::FixedPoint Instance::GetYieldFromDistricts(GameCore::YieldTypes eYield) const {
    return CalculateYieldFromDistricts(eYield, false).Value();
}

// Linux XP2 RVA 0x289bd60
void Instance::SetLastTransferType(GameCore::CityTransferTypes eNewValue) {
    m_eLastTransferType = eNewValue;
}

// Linux XP2 RVA 0x289bd90
void Instance::SetTurnCityFounded(int iNewTurn) {
    m_iTurnCityFounded = iNewTurn;
}

// Linux XP2 RVA 0x289c200
GameCore::FixedPoint Instance::GetYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield) const {
    return m_aYieldModifiersPerGovernorTitle.get()[int(eYield)];
}

// Linux XP2 RVA 0x28c9010
void Instance::SetProjectProduction(bool bChange) {
    m_bProjectProduction = bChange;
}

// Linux XP2 RVA 0x2ab7820
void Instance::SetLastWarmongerPenalty(GameCore::PlayerTypes ePlayer, int iNewValue) {
    m_iLastWarmongerPenalty.edit()[int(ePlayer)] = iNewValue;
}

// Linux XP2 RVA 0x2ab7860
int Instance::GetLastWarmongerPenalty(GameCore::PlayerTypes ePlayer) const {
    return m_iLastWarmongerPenalty.get()[int(ePlayer)];
}

// Linux XP2 RVA 0x2898d10
void Instance::AddYieldPerTerrainType(GameCore::TerrainTypes eTerrain, GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    YieldPerTerrainType value;
    value.m_eTerrainType = eTerrain;
    value.m_eYieldType = eYield;
    value.m_xAmount = xValue;
    m_aYieldPerTerrainType.edit().push_back(value);
}

// Linux XP2 RVA 0x28949a0
void Instance::SetComponentID(GameCore::PlayerTypes eOwner, GameCore::IDType id) {
    m_id = id;
    m_eOwner = eOwner;
    m_syncArchive.SetID(GetComponentID().GetBits());
}

// Linux XP2 RVA 0x2894a10
bool Instance::IsOccupied(bool ignoreNoPenalty) const {
    if (!ignoreNoPenalty && Context::Globals::GetPlayer(GetOwner()).GetDiplomacy().IsNoOccupationPenalties())
        return false;
    return m_bOccupied.get();
}

// Linux XP2 RVA 0x2894a50
void Instance::SetOccupied(bool bNewValue) {
    const bool old = IsOccupied(true);
    m_bOccupied = bNewValue;
    if (old != m_bOccupied.get()) Reporting::Event::Send(Reporting::Event::Type(0xde2d2813), GetComponentID());
}

// Linux XP2 RVA 0x2896330
GameCore::FixedPoint Instance::GetYieldFromMajorTradePartners(GameCore::YieldTypes eYield) const {
    FixedPoint total(0);
    const auto rate = GetTrade().GetYieldPerMajorTradePartner(eYield);
    if (rate > FixedPoint(0))
        total += rate * FixedPoint(GameCore::Trade::Manager::Get().CountOutgoingMajorTradingPartners(GetComponentID()));
    return total;
}

// Linux XP2 RVA 0x2896ff0
bool Instance::IsAllowIncomingRegionalStacking(GameCore::YieldTypes eYield) const {
    return eYield != YieldTypes::NO_YIELD && int(eYield) < NUM_YIELD_TYPES &&
           m_aAllowIncomingRegionalStackingCounts.get()[int(eYield)] > 0;
}

// Linux XP2 RVA 0x2898800
void Instance::ChangeAllowIncomingRegionalStackingCount(GameCore::YieldTypes eYield, int iDelta) {
    if (eYield == YieldTypes::NO_YIELD || int(eYield) >= NUM_YIELD_TYPES) return;
    auto& count = m_aAllowIncomingRegionalStackingCounts.edit()[int(eYield)];
    count = static_cast<int>(unsigned(count) + iDelta);
}

// Linux XP2 RVA 0x2897460
void Instance::SetYieldModifier(GameCore::YieldTypes eYield, int iValue) {
    m_aYieldModifiers.edit()[int(eYield)] = iValue;
    Reporting::Event::Send(Reporting::Event::Type(0xef1e2348), GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x28974c0
void Instance::ChangeYieldModifier(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aYieldModifiers.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
    Reporting::Event::Send(Reporting::Event::Type(0xef1e2348), GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x2897520
void Instance::SetFollowerYieldModifier(GameCore::YieldTypes eYield, int iValue) {
    m_aFollowerYieldModifiers.edit()[int(eYield)] = iValue;
    Reporting::Event::Send(Reporting::Event::Type(0xef1e2348), GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x2897580
void Instance::ChangeFollowerYieldModifier(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aFollowerYieldModifiers.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
    Reporting::Event::Send(Reporting::Event::Type(0xef1e2348), GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x28975e0
void Instance::SetYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    m_aYieldModifiersPerGovernorTitle.edit()[int(eYield)] = xValue;
    Reporting::Event::Send(Reporting::Event::Type(0xef1e2348), GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x2897650
void Instance::ChangeYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    m_aYieldModifiersPerGovernorTitle.edit()[int(eYield)] += xDelta;
    Reporting::Event::Send(Reporting::Event::Type(0xef1e2348), GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x28976c0
void Instance::SetYieldChange(GameCore::YieldTypes eYield, int iValue) {
    m_aYieldChanges.edit()[int(eYield)] = iValue;
    Reporting::Event::Send(Reporting::Event::Type(0xef1e2348), GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x2897720
void Instance::ChangeYieldChange(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aYieldChanges.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
    Reporting::Event::Send(Reporting::Event::Type(0xef1e2348), GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x2897cf0
void Instance::AddCityHappinessModifier(GameCore::HappinessTypes eHappiness, GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eGreatPersonClass, int iYieldChange, int iGreatPersonChange) {
    if (iYieldChange > 0 || iGreatPersonChange > 0) {
        HappinessModifiers modifier;
        modifier.m_eHappinessType = eHappiness;
        modifier.m_eYieldType = eYield;
        modifier.m_eGreatPersonClassType = eGreatPersonClass;
        modifier.iYieldAmount = iYieldChange;
        modifier.iGreatPersonAmount = iGreatPersonChange;
        m_aCityHappinessModifierList.edit().push_back(modifier);
    }
}

// Linux XP2 RVA 0x2897d40
void Instance::RemoveCityHappinessModifier(GameCore::HappinessTypes eHappiness, GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eGreatPersonClass, int iYieldChange, int iGreatPersonChange) {
    if (iYieldChange >= 0 && iGreatPersonChange >= 0) return;
    // The first matching key stops the copy of the remaining rows.
    auto previous = m_aCityHappinessModifierList.edit();
    m_aCityHappinessModifierList.edit().clear();
    bool removed = false;
    for (const auto& row : previous) {
        if (removed) continue;
        if (row.m_eHappinessType == eHappiness || row.m_eYieldType == eYield ||
            row.m_eGreatPersonClassType == eGreatPersonClass) {
            removed = true;
            continue;
        }
        if (row.iYieldAmount == iYieldChange || row.iGreatPersonAmount == iGreatPersonChange) continue;
        m_aCityHappinessModifierList.edit().push_back(row);
    }
}

// Linux XP2 RVA 0x2897f90
void Instance::AddCityTerrainModifier(GameCore::TerrainTypes eTerrain, GameCore::ImprovementTypes eAdjacentImprovement, GameCore::YieldTypes eYield, int iYieldChange) {
    if (int(eAdjacentImprovement) != -1 && iYieldChange > 0) {
        TerrainModifiers modifier;
        modifier.m_eTerrainType = eTerrain;
        modifier.m_eYieldType = eYield;
        modifier.m_eAdjacentImprovementType = eAdjacentImprovement;
        modifier.iYieldAmount = iYieldChange;
        m_aCityTerrainModifierList.edit().push_back(modifier);
    }
}

// Linux XP2 RVA 0x2897fd0
void Instance::RemoveCityTerrainModifier(GameCore::TerrainTypes eTerrain, GameCore::ImprovementTypes eAdjacentImprovement, GameCore::YieldTypes eYield, int iYieldChange) {
    if (!(int(eAdjacentImprovement) != -1 && iYieldChange > 0)) return;
    // The first matching key stops the copy of the remaining rows.
    auto previous = m_aCityTerrainModifierList.edit();
    m_aCityTerrainModifierList.edit().clear();
    bool removed = false;
    for (const auto& row : previous) {
        if (removed) continue;
        if (row.m_eTerrainType == eTerrain || row.m_eAdjacentImprovementType == eAdjacentImprovement ||
            row.iYieldAmount == iYieldChange) {
            removed = true;
            continue;
        }
        m_aCityTerrainModifierList.edit().push_back(row);
    }
}

// Linux XP2 RVA 0x28981d0
void Instance::AddCityValidTerrainImprovement(GameCore::ImprovementTypes eImprovement, GameCore::TerrainTypes eTerrain) {
    if (int(eImprovement) != -1 && int(eTerrain) != -1) {
        const ImprovementValidTerrain modifier{eTerrain, eImprovement};
        m_aCityImprovementValidTerrainList.edit().push_back(modifier);
    }
}

// Linux XP2 RVA 0x2898200
void Instance::RemoveCityValidTerrainImprovement(GameCore::ImprovementTypes eImprovement, GameCore::TerrainTypes eTerrain) {
    if (!(int(eImprovement) != -1 && int(eTerrain) != -1)) return;
    // The first matching key stops the copy of the remaining rows.
    auto previous = m_aCityImprovementValidTerrainList.edit();
    m_aCityImprovementValidTerrainList.edit().clear();
    bool removed = false;
    for (const auto& row : previous) {
        if (removed) continue;
        if (row.m_eTerrainType == eTerrain || row.m_eImprovementType == eImprovement) {
            removed = true;
            continue;
        }
        m_aCityImprovementValidTerrainList.edit().push_back(row);
    }
}

// Linux XP2 RVA 0x2898350
void Instance::AddYieldPerTerrainClassCitiesImprovement(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement, int iDelta) {
    if (int(eYield) != -1 && int(eImprovement) != -1) {
        TerrainClassYieldImprovementModifiers modifier;
        modifier.m_eYieldType = eYield;
        modifier.m_eImprovementType = eImprovement;
        modifier.m_iAmount = iDelta;
        m_aCityYieldPerTerrainClassCitiesImprovementList.edit().push_back(modifier);
    }
}

// Linux XP2 RVA 0x2898390
void Instance::RemoveYieldPerTerrainClassCitiesImprovement(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement, int iDelta) {
    if (!(int(eYield) != -1 && int(eImprovement) != -1)) return;
    // The first matching key stops the copy of the remaining rows.
    auto previous = m_aCityYieldPerTerrainClassCitiesImprovementList.edit();
    m_aCityYieldPerTerrainClassCitiesImprovementList.edit().clear();
    bool removed = false;
    for (const auto& row : previous) {
        if (removed) continue;
        if (row.m_eYieldType == eYield || row.m_eImprovementType == eImprovement || row.m_iAmount == iDelta) {
            removed = true;
            continue;
        }
        m_aCityYieldPerTerrainClassCitiesImprovementList.edit().push_back(row);
    }
}

// Linux XP2 RVA 0x2897e70
GameCore::FixedPoint Instance::GetCityHappinessYieldModifier(GameCore::HappinessTypes eHappiness, GameCore::YieldTypes eYield) const {
    FixedPoint total(0);
    for (const auto& row : m_aCityHappinessModifierList.get())
        if (row.m_eHappinessType == eHappiness && row.m_eYieldType == eYield) total += FixedPoint(row.iYieldAmount);
    return total;
}

// Linux XP2 RVA 0x2897f00
GameCore::FixedPoint Instance::GetCityHappinessGreatPersonModifier(GameCore::HappinessTypes eHappiness, GameCore::GreatPersonClassTypes eGreatPerson) const {
    FixedPoint total(0);
    for (const auto& row : m_aCityHappinessModifierList.get())
        if (row.m_eHappinessType == eHappiness && row.m_eGreatPersonClassType == eGreatPerson) total += FixedPoint(row.iGreatPersonAmount);
    return total;
}

// Linux XP2 RVA 0x28980d0
GameCore::FixedPoint Instance::GetCityTerrainAdjacentImprovementModifier(GameCore::TerrainTypes eTerrain, GameCore::ImprovementTypes eAdjacentImprovement, GameCore::YieldTypes eYield) const {
    FixedPoint total(0);
    for (const auto& row : m_aCityTerrainModifierList.get())
        if (row.m_eTerrainType == eTerrain && row.m_eAdjacentImprovementType == eAdjacentImprovement &&
            row.m_eYieldType == eYield) total += FixedPoint(row.iYieldAmount);
    return total;
}

// Linux XP2 RVA 0x2898170
bool Instance::HasCityTerrainAdjacentImprovementModifier(GameCore::TerrainTypes eTerrain, GameCore::YieldTypes eYield) const {
    for (const auto& row : m_aCityTerrainModifierList.get())
        if (row.m_eTerrainType == eTerrain && row.m_eYieldType == eYield) return true;
    return false;
}

// Linux XP2 RVA 0x28982f0
bool Instance::HasCityValidTerrainImprovement(GameCore::ImprovementTypes eImprovement, GameCore::TerrainTypes eTerrain) const {
    for (const auto& row : m_aCityImprovementValidTerrainList.get())
        if (row.m_eTerrainType == eTerrain && row.m_eImprovementType == eImprovement) return true;
    return false;
}

// Linux XP2 RVA 0x2898490
int Instance::GetYieldPerTerrainClassCitiesImprovement(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement) const {
    unsigned total = 0;
    for (const auto& row : m_aCityYieldPerTerrainClassCitiesImprovementList.get())
        if (row.m_eYieldType == eYield && row.m_eImprovementType == eImprovement) total += row.m_iAmount;
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2898fb0
bool Instance::GetCityAllowedImprovement(GameCore::ImprovementTypes eImprovement) const {
    const auto& allowed = m_aAllowedImprovements.get();
    auto iter = allowed.begin();
    while (iter != allowed.end()) {
        if (*iter == eImprovement) return true;
        ++iter;
    }
    return false;
}

// Linux XP2 RVA 0x2898ed0
void Instance::RemoveCityAllowedImprovement(GameCore::ImprovementTypes eImprovement) {
    ::Types::Vector<ImprovementTypes, ::Types::LinearAlloc::Default<1, 0>> kept;
    bool removed = false;
    const auto& allowed = m_aAllowedImprovements.get();
    auto iter = allowed.begin();
    while (iter != allowed.end()) {
        const auto type = *iter;
        if (!removed && type == eImprovement) {
            removed = true;
        } else {
            kept.push_back(type);
        }
        ++iter;
    }
    m_aAllowedImprovements.edit() = kept;
}

// Linux XP2 RVA 0x2898840
void Instance::AddDynamicAdjacencyBonus(GameCore::DistrictTypes eDistrict, GameCore::TerrainTypes eTerrain, GameCore::FeatureTypes eFeature, bool bIsRiver, int iAppeal, bool bAdjacentDistrict, GameCore::YieldTypes eYield, int iTilesRequired, int iValue, GameCore::LocalizationString szString) {
    DynamicAdjacencyBonus bonus;
    bonus.m_eDistrict = eDistrict;
    bonus.m_eTerrainType = eTerrain;
    bonus.m_eFeatureType = eFeature;
    bonus.m_eImprovementType = ImprovementTypes(-1);
    bonus.m_bRiver = bIsRiver;
    bonus.m_iAppeal = iAppeal;
    bonus.m_bAdjacentDistrict = bAdjacentDistrict;
    bonus.m_eYield = eYield;
    bonus.m_iTilesRequired = iTilesRequired;
    bonus.m_iAmount = iValue;
    bonus.m_szDescription = szString;
    m_aDynamicBonuses.edit().push_back(bonus);
}

// Linux XP2 RVA 0x2898a90
void Instance::AddImprovementAdjacencyBonus(GameCore::DistrictTypes eDistrict, GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, int iTilesRequired, int iValue, GameCore::LocalizationString szString) {
    DynamicAdjacencyBonus bonus;
    bonus.m_eDistrict = eDistrict;
    bonus.m_eTerrainType = TerrainTypes(-1);
    bonus.m_eFeatureType = FeatureTypes(-1);
    bonus.m_eImprovementType = eImprovement;
    bonus.m_iAppeal = -1;
    bonus.m_eYield = eYield;
    bonus.m_iTilesRequired = iTilesRequired;
    bonus.m_bRiver = false;
    bonus.m_bAdjacentDistrict = false;
    bonus.m_iAmount = iValue;
    bonus.m_szDescription = szString;
    m_aDynamicBonuses.edit().push_back(bonus);
}

// Linux XP2 RVA 0x2898c80
GameCore::City::DynamicBonusList Instance::GetDynamicAdjacencyBonuses(GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield) const {
    DynamicBonusList result;
    const auto& bonuses = m_aDynamicBonuses.get();
    for (auto iter = bonuses.begin(); iter != bonuses.end(); ++iter) {
        const auto& row = *iter;
        if (Rules::Districts::Get().AreSameOrReplacement(row.m_eDistrict, eDistrict) &&
            (eYield == YieldTypes::NO_YIELD || row.m_eYield == eYield))
            result.push_back(row);
    }
    return result;
}

// Linux XP2 RVA 0x2898d70
void Instance::RemoveYieldPerTerrainType(GameCore::TerrainTypes eTerrain, GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    auto first = m_aYieldPerTerrainType.edit().begin();
    auto last = m_aYieldPerTerrainType.edit().end();
    const auto newEnd = std::remove_if(first, last, [eTerrain, eYield, xValue](const YieldPerTerrainType& row) {
        return row.m_eTerrainType == eTerrain && row.m_xAmount == xValue && row.m_eYieldType == eYield;
    });
    m_aYieldPerTerrainType.edit().erase(newEnd, m_aYieldPerTerrainType.edit().end());
}

// Linux XP2 RVA 0x2898b50
void Instance::RemoveImprovementAdjacencyBonus(GameCore::DistrictTypes eDistrict, GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield) {
    auto first = m_aDynamicBonuses.edit().begin();
    auto last = m_aDynamicBonuses.edit().end();
    const auto newEnd = std::remove_if(first, last, [eDistrict, eImprovement, eYield](const DynamicAdjacencyBonus& row) {
        return row.m_eDistrict == eDistrict && row.m_eImprovementType == eImprovement && row.m_eYield == eYield;
    });
    m_aDynamicBonuses.edit().erase(newEnd, m_aDynamicBonuses.edit().end());
}

// Linux XP2 RVA 0x2898910
void Instance::RemoveDynamicAdjacencyBonus(GameCore::DistrictTypes eDistrict, GameCore::TerrainTypes eTerrain, GameCore::FeatureTypes eFeature, bool bIsRiver, int iAppeal, bool bAdjacentDistrict, GameCore::YieldTypes eYield) {
    auto first = m_aDynamicBonuses.edit().begin();
    auto last = m_aDynamicBonuses.edit().end();
    const auto newEnd = std::remove_if(first, last,
        [eDistrict, eFeature, eTerrain, bIsRiver, iAppeal, bAdjacentDistrict, eYield](const DynamicAdjacencyBonus& row) {
            return row.m_eDistrict == eDistrict && row.m_eFeatureType == eFeature &&
                   row.m_eTerrainType == eTerrain && row.m_bRiver == bIsRiver && row.m_iAppeal == iAppeal &&
                   row.m_bAdjacentDistrict == bAdjacentDistrict && row.m_eYield == eYield;
        });
    m_aDynamicBonuses.edit().erase(newEnd, m_aDynamicBonuses.edit().end());
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x2894300
void Instance::SetModifierObject(GameEffects::ModifierObjectReference o) const {
    const_cast<Instance*>(this)->m_ModifierObject = std::move(o);
}

// Linux XP2 RVA 0x2894ac0
bool Instance::CanBuildUnitsOfDomain(GameCore::DomainTypes domain) const {
    bool canBuild = true;
    if (!m_kDistricts.get().HasDistrictOfMilitaryDomain(domain)) {
        if (domain == DomainTypes::DOMAIN_SEA) {
            const auto* plot = GetPlot();
            if (!plot->HasCityAttributes() ||
                !plot->GetCityAttributes().IsDomainValid(DomainMask::DOMAIN_MASK_SEA))
                canBuild = false;
        } else if (domain != DomainTypes::DOMAIN_LAND) {
            canBuild = false;
        }
    }
    return canBuild;
}

// Linux XP2 RVA 0x2894cf0
void Instance::ChangePopulation(int iChange) {
    int population = m_iPopulation.get() + iChange;
    if (population <= 0) return;
    m_iPopulation = static_cast<int>(population);
    EditCitizens().ChangeNumCitizens(iChange);
    EditReligion().DoPopulationChange(iChange);
    Context::Globals::GetGame()->GetSignals().OnCityPopulationChanged.Dispatch(this, iChange);
    Reporting::Event::Send(Reporting::Event::Type(0x10419f1f), GetComponentID(), m_iPopulation.get());
}

// Linux XP2 RVA 0x2894da0
void Instance::SetAsCapital(bool bNewValue) {
    if (m_bCapital != bNewValue) {
        m_bCapital = bNewValue;
        Context::Globals::GetGame()->GetSignals().OnCapitalCityChanged.Dispatch(this);
        Reporting::Event::Send(Reporting::Event::Type(0x7bbbe6e0), GetComponentID());
    }
}

// Linux XP2 RVA 0x2894e30
void Instance::SetAsOriginalCapital(bool bNewValue) {
    m_bOriginalCapital = bNewValue;
    Context::Globals::GetGame()->GetSignals().OnCapitalCityChanged.Dispatch(this);
    Reporting::Event::Send(Reporting::Event::Type(0x7bbbe6e0), GetComponentID());
}

// Linux XP2 RVA 0x28965a0
void Instance::AddProductionSpecificYield(GameAttribute& attr, GameCore::YieldTypes eYield,
    GameCore::City::ProductionKind eProductionKind) const {
    if (eYield != YIELD_PRODUCTION) return;

    if (eProductionKind == GameCore::City::ProductionKind::BUILDING) {
        attr.Base().AddStep(FixedPoint(GetBuildingProductionBonus()),
            "LOC_CITY_YIELD_FROM_BUILDING_PRODUCTION_BONUS");
        if (m_kBuildQueue.get().GetBuildingProductionModifier() != FixedPoint(1)) {
            const int iAmount = (FixedPoint(100) *
                (m_kBuildQueue.get().GetBuildingProductionModifier() - FixedPoint(1))).Round();
            attr.Modifier().AddStep(FixedPoint(iAmount), "LOC_CITY_GET_BUILDING_PRODUCTION_MODIFIER");
        }
    } else if (eProductionKind == GameCore::City::ProductionKind::DISTRICT) {
        attr.Base().AddStep(FixedPoint(GetDistrictProductionBonus()),
            "LOC_CITY_YIELD_FROM_DISTRICT_PRODUCTION_BONUS");
        if (m_kBuildQueue.get().GetDistrictProductionModifier() != FixedPoint(1)) {
            const int iAmount = (FixedPoint(100) *
                (m_kBuildQueue.get().GetDistrictProductionModifier() - FixedPoint(1))).Round();
            attr.Modifier().AddStep(FixedPoint(iAmount), "LOC_CITY_GET_DISTRICT_PRODUCTION_MODIFIER");
        }
    } else if (eProductionKind == GameCore::City::ProductionKind::UNIT) {
        attr.Base().AddStep(FixedPoint(GetUnitProductionBonus()),
            "LOC_CITY_YIELD_FROM_UNIT_PRODUCTION_BONUS");
        if (m_kBuildQueue.get().GetCityUnitProductionModifier() != FixedPoint(1)) {
            const int iAmount = (FixedPoint(100) *
                (m_kBuildQueue.get().GetCityUnitProductionModifier() - FixedPoint(1))).Round();
            attr.Modifier().AddStep(FixedPoint(iAmount), "LOC_CITY_GET_UNIT_PRODUCTION_MODIFIER");
        }
    }
}

// Linux XP2 RVA 0x2894390
void Instance::Initialize(const GameCore::City::IInitializationParameters& kParams) {
    m_kLocation.edit().x = -9999;
    m_kLocation.edit().y = -9999;
    m_iPopulation = 0;
    ResetCache();

    m_aYieldModifiers.edit().Reset(0);
    m_aFollowerYieldModifiers.edit().Reset(0);
    m_aYieldModifiersPerGovernorTitle.edit().Reset(FixedPoint(0));
    m_aYieldChanges.edit().Reset(0);
    m_aYieldPerDistrict.edit().Reset(0);
    m_aYieldPerUnitComplete.edit().Reset(0);
    m_aYieldPerBuildingComplete.edit().Reset(0);
    m_aYieldPerWonderComplete.edit().Reset(0);
    m_aYieldModifierFromFaithCity.edit().Reset(0);
    m_aYieldPerTerrainClassCities.edit().Reset(0);
    m_aExtraYieldPerPopulation.edit().Reset(FixedPoint(0));
    m_aAllowIncomingRegionalStackingCounts.edit().Reset(0);
    m_aProjectYield.edit().Reset(FixedPoint(0));

    m_aCityHappinessModifierList.edit().clear();
    m_aCityTerrainModifierList.edit().clear();
    m_aCityImprovementValidTerrainList.edit().clear();
    m_aCityYieldPerTerrainClassCitiesImprovementList.edit().clear();
    m_uiProjectYieldProjectHash = GameCore::INVALID_ID;
    m_iHousingPerDistrict = 0;
    m_aDynamicBonuses.edit().clear();
    m_aYieldPerTerrainType.edit().clear();
    m_iMaxUnitLevel = 2;
    m_xUnitExperienceModifier = FixedPoint(0);

    m_iAttacksPerTurn = 1;
    m_iGreatPersonPointBonusPercent = 0;
    m_bSettlerConsumePop = true;
    m_aYieldPerFlood.edit().Reset(0);
    m_aAllowedImprovements.edit().clear();
    const uint iUnitCount = Definitions::GetUnitDefinitions().GetCount();
    m_aPopulationChangeOnCreation.edit().clear();
    m_aPopulationChangeOnCreation.edit().resize(iUnitCount, 0);
    m_aYieldChangeBonusWithPowerModifier.edit().Reset(0);
    m_iEspionageDefenseBonus = 0;
    m_bProjectProduction = false;
    m_iPreventBypassOuterDefenses = 0;
    m_iPreventMeleeAttackOuterDefenses = 0;
    SetLastTransferType(kParams.m_eTransferType);

    ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> szName("");
    m_szName = std::move(szName);

    CopyAssignment(m_eOwnerBeforeOccupation, m_eOwner.get());
    m_eLiberator = GameCore::PlayerTypes(-1);
    m_eJustConqueredFrom = GameCore::PlayerTypes(-1);
    m_eJustRebelledFrom = GameCore::PlayerTypes(-1);
    m_iLastBarbarianInvasionTurn = -1;
    m_iWonderEnvoy = 0;

    GameCore::Player::Instance& player = Context::Globals::GetPlayer(m_eOwner.get());
    m_pCityBuildAI = player.GetCityManager().Create();
    if (m_pCityBuildAI) {
        m_pCityBuildAI->Initialize(this, false);
        m_cityAiId = m_pCityBuildAI->GetComponentID().GetID();
    } else {
        m_cityAiId = GameCore::INVALID_ID;
    }

    const int iTurnCityFounded =
        static_cast<const GameCore::City::InitializationParameters&>(kParams).m_iTurnCityFounded;
    if (iTurnCityFounded >= 0) {
        SetTurnCityFounded(iTurnCityFounded);
    } else {
        SetTurnCityFounded(Context::Globals::GetGame()->GetCurrentGameTurn());
    }

    for (int& WarmongerPenalty : m_iLastWarmongerPenalty.edit()) WarmongerPenalty = 0;
}

// Linux XP2 RVA 0x28968f0
GameAttribute Instance::CalculateProductionSpecificYield(GameCore::YieldTypes eYield, GameCore::City::ProductionKind eProductionKind, bool bIncludeSteps) const {
    GameAttribute attr(bIncludeSteps, FixedPoint(0), FixedPoint(0));
    attr.Modifier().SetMinValue(FixedPoint(-100));
    attr.Base().ReserveSteps(4);
    attr.Modifier().ReserveSteps(4);
    AddProductionSpecificYield(attr, eYield, eProductionKind);
    attr.Base().ShrinkToFit();
    attr.Modifier().ShrinkToFit();
    return attr;
}

// Linux XP2 RVA 0x2897270
GameCore::FixedPoint Instance::GetYield(GameCore::YieldTypes eYield) const {
    const auto index = Types::GetIndex(eYield);
    if (index == YieldTypes::NO_YIELD) return FixedPoint(0);
    if (!IsStateLocked()) {
        GameAttribute attr = CalculateYield(index, false);
        return attr.Value();
    }
    const auto& cached = m_aCachedYields[int(index)];
    return cached.IsCached()
        ? cached.Get()
        : cached.Set(CalculateYield(index, false).Value());
}

// Linux XP2 RVA 0x2897780
void Instance::GetCityYields(GameCore::City::Instance::CityYieldsArray & yields) const {
    yields.resize(Definitions::GetYieldDefinitions().GetCount());
    for (std::size_t i = 0; i < yields.size(); ++i)
        yields[i] = CalculateYield(YieldTypes(i), true);
}

// Linux XP2 RVA 0x2897840
void Instance::GetCityBuildingYields(GameCore::City::Instance::CityBuildingYieldsArray& rOut) const {
    const uint uiNumBuildingTypes = Definitions::GetBuildingDefinitions().GetCount();
    rOut.clear();
    rOut.reserve(uiNumBuildingTypes);
    for (uint uiBuildingType = 0; uiBuildingType < uiNumBuildingTypes; ++uiBuildingType) {
        const GameCore::BuildingTypes eBuildingType = GameCore::BuildingTypes(uiBuildingType);
        if (!m_kBuildings.get().HasBuilding(eBuildingType)) continue;
        rOut.emplace_back();
        GameCore::City::Instance::BuildingYields& rBuildingYields = rOut.back();
        rBuildingYields.m_eBuildingType = eBuildingType;
        rBuildingYields.m_axYields.Reset(FixedPoint(0));
        for (int uiYield = 0; uiYield < GameCore::NUM_YIELD_TYPES; ++uiYield) {
            rBuildingYields.m_axYields[uiYield] =
                CalculateYieldFromOwnedBuilding(eBuildingType, GameCore::YieldTypes(uiYield));
        }
    }
    rOut.shrink_to_fit();
}

// Linux XP2 RVA 0x28979d0
void Instance::GetCityBuildingPotentialYields(
    GameCore::City::Instance::CityBuildingYieldsArray& rOut, bool bWithCityPower) const {
    const uint uiNumBuildingTypes = Definitions::GetBuildingDefinitions().GetCount();
    rOut.clear();
    rOut.reserve(uiNumBuildingTypes);
    for (uint uiBuildingType = 0; uiBuildingType < uiNumBuildingTypes; ++uiBuildingType) {
        rOut.emplace_back();
        GameCore::City::Instance::BuildingYields& rBuildingYields = rOut.back();
        const GameCore::BuildingTypes eBuildingType = GameCore::BuildingTypes(uiBuildingType);
        rBuildingYields.m_eBuildingType = eBuildingType;
        rBuildingYields.m_axYields.Reset(FixedPoint(0));
        const GameCore::Definition::Building* const pkBuildingType =
            Definitions::GetBuildingDefinitions().At(uiBuildingType);
        if (!pkBuildingType) continue;

        const GameCore::District::Instance* pkRegionalYieldDistrict = nullptr;
        if (pkBuildingType->GetRegionalRange() > 0) {
            const GameCore::Definition::DistrictReference pkDistrictType =
                pkBuildingType->GetPrereqDistrictReference();
            if (pkDistrictType) {
                const GameCore::DistrictTypes eDistrictType =
                    GameCore::DistrictTypes(pkDistrictType->GetCollectionIndex());
                pkRegionalYieldDistrict = GetDistricts().GetDistrict(eDistrictType, false);
            }
        }
        if (pkRegionalYieldDistrict) {
            for (int uiYield = 0; uiYield < GameCore::NUM_YIELD_TYPES; ++uiYield) {
                const GameCore::YieldTypes eYield = GameCore::YieldTypes(uiYield);
                int iPowerYield = 0;
                if (bWithCityPower) iPowerYield = GetYieldChangesBonusWithPowerModifier(eYield);
                const FixedPoint xBaseYield = GameCore::City::CalculateYieldFromBuildingType(
                    pkBuildingType, eYield, bWithCityPower, iPowerYield);
                const FixedPoint xBuildingYield = GameCore::City::ApplyYieldModifiers(
                    xBaseYield, eYield, eBuildingType, GetBuildings());
                rBuildingYields.m_axYields[uiYield] = xBuildingYield +
                    FixedPoint(pkRegionalYieldDistrict->GetExtraRegionalYield(eYield));
            }
        } else {
            for (int uiYield = 0; uiYield < GameCore::NUM_YIELD_TYPES; ++uiYield) {
                const GameCore::YieldTypes eYield = GameCore::YieldTypes(uiYield);
                int iPowerYield = 0;
                if (bWithCityPower) iPowerYield = GetYieldChangesBonusWithPowerModifier(eYield);
                const FixedPoint xBaseYield = GameCore::City::CalculateYieldFromBuildingType(
                    pkBuildingType, eYield, bWithCityPower, iPowerYield);
                const FixedPoint xBuildingYield = GameCore::City::ApplyYieldModifiers(
                    xBaseYield, eYield, eBuildingType, GetBuildings());
                rBuildingYields.m_axYields[uiYield] = xBuildingYield;
            }
        }
    }
    rOut.shrink_to_fit();
}

// Linux XP2 RVA 0x2899050
bool Instance::GetManagedPlots(GameCore::City::Commands::ResultsType* pkResults) const {
    int iNumPlotsAroundCity = CityHexspace::GetNumPlots();
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1u, 0u>> aTargetPlots;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1u, 0u>> aTargetCitizens;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1u, 0u>> aTargetMaxCitizens;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1u, 0u>> aTargetLockedCitizens;
    for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
        const GameCore::Map::Plot::Instance* pPlot = CityHexspace::GetPlotFromCityIndex(this, iI);
        if (GetCitizens().CanWork(pPlot) || pPlot == GetPlot()) {
            int iTargetValue = pPlot->GetIndex();
            aTargetPlots.push_back(std::move(iTargetValue));
            iTargetValue = GetCitizens().GetPlotWorkers(pPlot);
            aTargetCitizens.push_back(std::move(iTargetValue));
            iTargetValue = GetCitizens().GetPlotWorkerCapacity(pPlot);
            aTargetMaxCitizens.push_back(std::move(iTargetValue));
            iTargetValue = GetCitizens().GetPlotForcedWorkers(pPlot);
            aTargetLockedCitizens.push_back(std::move(iTargetValue));
        }
    }
    bool bHasManagedPlots = false;
    if (aTargetPlots.size() != 0) {
        bHasManagedPlots = true;
        if (pkResults) {
            pkResults->SetVariant(0x7341ab55u, &aTargetPlots.front(), aTargetPlots.size());
            pkResults->SetVariant(0xe0f3226cu, &aTargetCitizens.front(), aTargetCitizens.size());
            pkResults->SetVariant(0x21864f9fu, &aTargetMaxCitizens.front(), aTargetMaxCitizens.size());
            pkResults->SetVariant(0x1e46e15eu, &aTargetLockedCitizens.front(), aTargetLockedCitizens.size());
        }
    }
    return bHasManagedPlots;
}

// Linux XP2 RVA 0x2898780
void Instance::PostAutoArchiveCreate() {
    m_syncArchive.SetID(GetComponentID().GetBits());
    m_pCityBuildAI = Context::Globals::GetPlayer(m_eOwner.get()).GetCityManager().Find(m_cityAiId.get());
    if (m_pCityBuildAI) m_pCityBuildAI->m_pCity = this;
}

// Linux XP2 RVA 0x2894c30
void Instance::SetLocalizedName(const GameCore::LocalizationString & szName) {
    const bool renamed = m_szName.get().GetLength() && m_szName.get() != szName;
    CopyAssignment(m_szName, szName);
    if (renamed) Context::Globals::GetGame()->GetSignals().OnCityRenamed.Dispatch(*this);
    if (GetLocation().IsValid())
        Reporting::Event::Send(Reporting::Event::Type(0xd4820ab3), GetComponentID());
}

} // namespace GameCore::City
