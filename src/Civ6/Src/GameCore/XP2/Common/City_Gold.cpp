#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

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

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace Serialization {

static const int CurrentVersion = 11;

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"

#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

namespace GameCore {

 extern YieldTypes YIELD_GOLD, YIELD_PRODUCTION;

} // namespace GameCore

namespace Serialization {

// Linux XP2 RVA 0x2887340
OStream& operator<<(OStream& stream, const GameCore::City::Gold& value) {
    stream << CurrentVersion;
    stream << value.m_iPlotCostModifier;
    WriteIndexHashArray(stream, value.m_aiUnitCostModifier.data(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, value.m_aiBuildingCostModifier.data(),
                        GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexHashArray(stream, value.m_aiDistrictCostModifier.data(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, value.m_aiPlotCostTerrainModifier.data(),
                        GameCore::Definitions::GetTerrainDefinitions());
    stream << value.m_iSiphonedGold;
    WriteIndexHashArray(stream, value.m_aiBuildingFaithPurchaseEnabled.data(),
                        GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexHashArray(stream, value.m_aiUnitFaithPurchaseEnabled.data(),
                        GameCore::Definitions::GetUnitDefinitions());
    stream << value.m_bCanPurchaseDistricts;
    stream << value.m_iGoldFromCitizens;
    return stream;
}

// Linux XP2 RVA 0x2887460
IStream& operator>>(IStream& stream, GameCore::City::Gold& value) {
    int version;
    stream >> version;
    stream >> value.m_iPlotCostModifier;

    if (version < 6) {
        ReadVersioned(stream, value.m_aiUnitCostModifier, version, 3, value.m_aiUnitCostModifier);
        ReadVersioned(stream, value.m_aiBuildingCostModifier, version, 5, value.m_aiBuildingCostModifier);
    }

    value.m_aiUnitCostModifier.resize(GameCore::Definitions::GetUnitDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiUnitCostModifier.data(),
                                GameCore::Definitions::GetUnitDefinitions(), version, 6, 0);
    value.m_aiBuildingCostModifier.resize(GameCore::Definitions::GetBuildingDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiBuildingCostModifier.data(),
                                GameCore::Definitions::GetBuildingDefinitions(), version, 6, 0);
    value.m_aiDistrictCostModifier.resize(GameCore::Definitions::GetDistrictDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiDistrictCostModifier.data(),
                                GameCore::Definitions::GetDistrictDefinitions(), version, 9, 0);
    value.m_aiPlotCostTerrainModifier.resize(GameCore::Definitions::GetTerrainDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiPlotCostTerrainModifier.data(),
                                GameCore::Definitions::GetTerrainDefinitions(), version, 10, 0);

    ReadVersioned(stream, value.m_iSiphonedGold, version, 2, 0);

    if (version < 11) {
        ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>> buildingFaith;
        ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>> unitFaith;
        if (version < 6) {
            ReadVersioned(stream, buildingFaith, version, 4, buildingFaith);
            ReadVersioned(stream, unitFaith, version, 4, unitFaith);
        }
        buildingFaith.resize(GameCore::Definitions::GetBuildingDefinitions().GetCount(), false);
        ReadIndexHashArrayVersioned(stream, buildingFaith.data(),
                                    GameCore::Definitions::GetBuildingDefinitions(), version, 6, false);
        unitFaith.resize(GameCore::Definitions::GetUnitDefinitions().GetCount(), false);
        ReadIndexHashArrayVersioned(stream, unitFaith.data(),
                                    GameCore::Definitions::GetUnitDefinitions(), version, 6, false);
    } else {
        value.m_aiBuildingFaithPurchaseEnabled.resize(
            GameCore::Definitions::GetBuildingDefinitions().GetCount(), 0);
        ReadIndexHashArrayVersioned(stream, value.m_aiBuildingFaithPurchaseEnabled.data(),
                                    GameCore::Definitions::GetBuildingDefinitions(), version, 11, 0);
        value.m_aiUnitFaithPurchaseEnabled.resize(GameCore::Definitions::GetUnitDefinitions().GetCount(), 0);
        ReadIndexHashArrayVersioned(stream, value.m_aiUnitFaithPurchaseEnabled.data(),
                                    GameCore::Definitions::GetUnitDefinitions(), version, 11, 0);
    }

    ReadVersioned(stream, value.m_bCanPurchaseDistricts, version, 7, false);
    ReadVersioned(stream, value.m_iGoldFromCitizens, version, 8, false);
    return stream;
}

} // namespace Serialization

namespace GameCore::City {

// Linux XP2 RVA 0x2887a50
void Gold::Initialize(Instance* pCity) {
    {
        ParentPtr<Instance> city(pCity);
        m_pCity = city;
    }
    m_iPlotCostModifier = m_iSiphonedGold = 0;
    m_bCanPurchaseDistricts = false;
    m_iGoldFromCitizens = 0;

    const uint unitCount = Definitions::GetUnitDefinitions().GetCount();
    const uint buildingCount = Definitions::GetBuildingDefinitions().GetCount();
    const uint terrainCount = Definitions::GetTerrainDefinitions().GetCount();
    const uint districtCount = Definitions::GetDistrictDefinitions().GetCount();
    m_aiUnitCostModifier.clear();
    m_aiUnitCostModifier.resize(unitCount, 0);
    m_aiBuildingCostModifier.clear();
    m_aiBuildingCostModifier.resize(buildingCount, 0);
    m_aiDistrictCostModifier.clear();
    m_aiDistrictCostModifier.resize(districtCount, 0);
    m_aiPlotCostTerrainModifier.clear();
    m_aiPlotCostTerrainModifier.resize(terrainCount, 0);
    m_aiBuildingFaithPurchaseEnabled.clear();
    m_aiBuildingFaithPurchaseEnabled.resize(buildingCount, 0);
    m_aiUnitFaithPurchaseEnabled.clear();
    m_aiUnitFaithPurchaseEnabled.resize(unitCount, 0);
}

Gold::Gold() = default;

Gold::~Gold() = default;

} // namespace GameCore::City

// Linux XP2 RVA 0x2887bb0
void GameCore::City::Gold::DoFoundCity() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x2887bc0
int Gold::GetUnitPurchaseCost(GameCore::YieldTypes ePurchaseYield,
    GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eFormation) const {
    const auto& kUnitTypes = Definitions::GetUnitDefinitions();
    const auto* pkUnitDefinition = kUnitTypes.At(static_cast<uint>(eUnit));
    if (!pkUnitDefinition) return 0;

    const auto& kBuildQueue = GetCity().GetBuildQueue();
    const int iProductionCost = kBuildQueue.GetUnitProductionCost(eUnit, eFormation);
    int iCost = Rules::Economic::Get().CalculatePurchaseCostFromProductionCost(
        iProductionCost, ePurchaseYield);

    int iDiscount = GetUnitCostModifier(eUnit);
    if (ePurchaseYield == YIELD_GOLD) {
        iDiscount += Player::Bonuses::Get(GetCity().GetOwner()).GetTotalBonus(GameCore::GovernmentBonusTypes(0x7530bd65u));
    } else {
        iDiscount += Player::Bonuses::Get(GetCity().GetOwner()).GetTotalBonus(GameCore::GovernmentBonusTypes(0xc25143f9u));
    }
    if (iDiscount != 0) {
        iCost = (iCost * (100 - iDiscount)) / 100;
        if (iCost < 1) iCost = 1;
    }

    const auto& kPlayerUnits = Context::Globals::GetPlayer(GetCity().GetOwner()).GetUnits();
    if (Definition::Utility::NameToFormationClassType(pkUnitDefinition->GetFormationClassHash()) !=
        static_cast<GameCore::FormationClassTypes>(2)) {
        if (ePurchaseYield == kPlayerUnits.GetFavoredProductionYield()) {
            iCost -= (kPlayerUnits.GetFavoredProductionYieldModifier() *
                GameCore::FixedPoint(iCost)).AsInt();
        } else if (kPlayerUnits.GetFavoredProductionYield() == YIELD_PRODUCTION) {
            if (kPlayerUnits.GetFavoredProductionYieldModifier() >= GameCore::FixedPoint(1)) {
                iCost = Rules::Economic::Get().CalculatePurchaseCostFromProductionCost(
                    kPlayerUnits.GetCost(eUnit), ePurchaseYield);
            } else {
                iCost = (GameCore::FixedPoint(iCost) / (GameCore::FixedPoint(1) -
                    kPlayerUnits.GetFavoredProductionYieldModifier())).AsInt();
            }
        }
    }

    const int iDivisor = Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    return iCost - iCost % iDivisor;
}

// Linux XP2 RVA 0x2887e30
int Gold::GetBuildingPurchaseCost(GameCore::YieldTypes ePurchaseYield,
    GameCore::BuildingTypes eBuilding) const {
    const auto& kBuildingTypes = Definitions::GetBuildingDefinitions();
    const auto* pkBuildingDefinition = kBuildingTypes.Find(static_cast<uint>(eBuilding));
    if (!pkBuildingDefinition) return 0;

    int iCost = Rules::Economic::Get().CalculatePurchaseCostFromProductionCost(
        pkBuildingDefinition->GetCost(), ePurchaseYield);
    iCost = Rules::Economic::Get().AdjustForGameSpeed(iCost);

    int iDiscount = GetBuildingCostModifier(eBuilding);
    if (ePurchaseYield == YIELD_GOLD) {
        iDiscount += Player::Bonuses::Get(GetCity().GetOwner()).GetTotalBonus(GameCore::GovernmentBonusTypes(0x7530bd65u));
    } else {
        iDiscount += Player::Bonuses::Get(GetCity().GetOwner()).GetTotalBonus(GameCore::GovernmentBonusTypes(0xc25143f9u));
    }

    const GameCore::ReligionTypes eReligion = GetCity().GetReligion().GetMajorityReligion();
    if (static_cast<int>(eReligion) > 0 && Game::Religion::Get().IsEnabledByThisReligion(eReligion, eBuilding)) {
        const Game::ReligionData* const pkReligion = Game::Religion::Get().GetReligion(eReligion);
        if (pkReligion) {
            const GameCore::PlayerTypes eFounder = pkReligion->m_eFounder;
            if (eFounder != GameCore::PlayerTypes::NO_PLAYER) {
                const int iFounderDiscount = Context::Globals::GetPlayer(eFounder).GetReligion().GetReligionBuildingDiscount();
                iDiscount += iFounderDiscount;
            }
        }
    }

    if (iDiscount > 0) {
        iCost = (iCost * (100 - iDiscount)) / 100;
        if (iCost < 1) iCost = 1;
    }

    const int iDivisor = Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    return iCost - iCost % iDivisor;
}

// Linux XP2 RVA 0x2887fa0
void Gold::SetUnitFaithPurchaseEnabled(GameCore::UnitTypes unitType, bool bNewValue) {
    if (unitType == GameCore::UnitTypes::NO_UNIT) return;
    const auto& units = Definitions::GetUnitDefinitions();
    const auto* unit = units.Find(static_cast<uint>(unitType));
    const int index = static_cast<int>(unit->GetCollectionIndex());
    if (bNewValue) ++m_aiUnitFaithPurchaseEnabled[index];
    else --m_aiUnitFaithPurchaseEnabled[index];
}

// Linux XP2 RVA 0x2887ff0
int Gold::GetDistrictPurchaseCost(GameCore::YieldTypes ePurchaseYield,
    GameCore::DistrictTypes eDistrict) const {
    const auto & kDistrictTypes = Definitions::GetDistrictDefinitions();
    const auto * district = kDistrictTypes.Find(static_cast<uint>(eDistrict));
    if (!district) return 0;

    int cost = Context::Globals::GetPlayer(GetCity().GetOwner()).GetDistricts().GetCost(eDistrict);
    cost = Rules::Economic::Get().CalculatePurchaseCostFromProductionCost(cost, ePurchaseYield);

    int iDiscount = GetDistrictCostModifier(eDistrict);
    if (ePurchaseYield == YIELD_GOLD) {
        iDiscount += Player::Bonuses::Get(GetCity().GetOwner()).GetTotalBonus(GameCore::GovernmentBonusTypes(0x7530bd65u));
    } else {
        iDiscount += Player::Bonuses::Get(GetCity().GetOwner()).GetTotalBonus(GameCore::GovernmentBonusTypes(0xc25143f9u));
    }
    if (iDiscount > 0) {
        cost = ((100 - iDiscount) * cost) / 100;
        if (cost < 1) cost = 1;
    }

    const int divisor = Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    return cost - cost % divisor;
}

// Linux XP2 RVA 0x2888100
void Gold::SetUnitFaithPurchaseByTag(std::string& kTag, bool bNewValue) {
    const auto& units = Definitions::GetUnitDefinitions();
    for (const auto& unit : units) {
        if (Game::HeroesManager::Get().IsActive()) {
            const auto eUnit = UnitTypes(unit->GetCollectionIndex());
            if (static_cast<int>(Game::HeroesManager::Get().GetUnitHeroClassType(eUnit)) != -1) continue;
        }
        const uint unitType = unit->GetTypeHash();
        const auto* tags = Context::Globals::GetTags();
        if (tags->HasTag(unitType, kTag)) {
            if (bNewValue)
                m_aiUnitFaithPurchaseEnabled[unit->GetCollectionIndex()] += 1;
            else
                m_aiUnitFaithPurchaseEnabled[unit->GetCollectionIndex()] -= 1;
        }
    }
}

// Linux XP2 RVA 0x2888220
void Gold::SetBuildingFaithPurchaseByDistrict(GameCore::DistrictTypes eDistrict, bool bNewValue) {
    const auto& buildings = Definitions::GetBuildingDefinitions();
    for (const auto& building : buildings) {
        const auto& district = building->GetPrereqDistrictReference();
        if (district && district->GetCollectionIndex() == uint(eDistrict)) {
            if (bNewValue) ++m_aiBuildingFaithPurchaseEnabled[building->GetCollectionIndex()];
            else --m_aiBuildingFaithPurchaseEnabled[building->GetCollectionIndex()];
        }
    }
}

// Linux XP2 RVA 0x28882b0
bool Gold::IsBuildingFaithPurchaseEnabled(GameCore::HashID itemHash) const {
    const auto& buildings = Definitions::GetBuildingDefinitions();
    // Linux XP2 RVA 0x2889170
    const auto it = std::find_if(buildings.begin(), buildings.end(), [&itemHash](const Definition::Building* building) {
        return building->GetTypeHash() == itemHash;
    });
    if (it != buildings.end()) return m_aiBuildingFaithPurchaseEnabled[(*it)->GetCollectionIndex()] > 0;
    return false;
}

// Linux XP2 RVA 0x2888360
bool Gold::IsUnitFaithPurchaseEnabled(GameCore::HashID itemHash) const {
    const auto& units = Definitions::GetUnitDefinitions();
    // Linux XP2 RVA 0x28891a0
    const auto it = std::find_if(units.begin(), units.end(), [&itemHash](const Definition::Unit* unit) {
        return unit->GetTypeHash() == itemHash;
    });
    if (it != units.end()) return m_aiUnitFaithPurchaseEnabled[(*it)->GetCollectionIndex()] > 0;
    return false;
}

// Linux XP2 RVA 0x28884b0
int Gold::GetPlotPurchaseCost(GameCore::PlotCoord kCoord, bool ignoreAdjacency) const {
    const auto* map = Context::Globals::GetMap();
    const auto* plot = map->GetPlot(kCoord);
    if (!plot->GetLocation().IsValid()) return -1;

    if (map->GetPlotDistance(plot->GetLocation(), GetCity().GetLocation()) > Context::Globals::GetParameters()->CITY_MAX_BUY_PLOT_RANGE()) return -1;
    if (plot->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) return -1;

    bool hasAdjacentPlot = false;
    for (int direction = 0; direction < 6; ++direction) {
        const auto* neighbor = map->GetAdjacentPlot(plot->GetLocation(),
            static_cast<GameCore::DirectionTypes>(direction));
        if (!neighbor) continue;
        if (!neighbor->GetLocation().IsValid()) continue;
        const auto neighborOwner = neighbor->GetOwner();
        if (neighborOwner == GetCity().GetOwner()) {
            hasAdjacentPlot = true;
            break;
        }
    }
    if (!hasAdjacentPlot && !ignoreAdjacency) return -1;

    const int distanceMultiplier =
        Context::Globals::GetParameters()->PLOT_INFLUENCE_DISTANCE_MULTIPLIER();
    const int distanceDivisor =
        Context::Globals::GetParameters()->PLOT_INFLUENCE_DISTANCE_DIVISOR();
    const int distance = map->GetPlotDistance(GetCity().GetLocation(), plot->GetLocation());
    const int influenceDistance = distance * distanceMultiplier / distanceDivisor;
    int cost = influenceDistance * Context::Globals::GetParameters()->PLOT_BUY_BASE_COST() / 100;

    const auto owner = GetCity().GetOwner();
    const auto& player = Context::Globals::GetPlayer(owner);
    int progress;
    if (player.GetTechs().GetPercentCompleteAllTechs() > player.GetCulture().GetPercentCompleteAllCivics())
        progress = player.GetTechs().GetPercentCompleteAllTechs();
    else
        progress = player.GetCulture().GetPercentCompleteAllCivics();

    cost = Rules::Economic::Get().ComputeCostEscalation(
        static_cast<GameCore::CostProgressionModels>(1), cost, 500, progress, &player);
    cost = Rules::Economic::Get().AdjustForGameSpeed(cost);
    const int purchaseDivisor = Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    cost -= cost % purchaseDivisor;

    const int plotModifier = GetPlotCostModifier();
    if (plotModifier != 0) cost = (cost * (100 + plotModifier)) / 100;

    if (plot) {
        if (plot->GetTerrainType() != static_cast<GameCore::TerrainTypes>(-1)) {
            const int terrainModifier = GetPlotCostTerrainModifier(plot->GetTerrainType());
            if (terrainModifier != 0) cost = (cost * (100 + terrainModifier)) / 100;
        }
    }
    return cost;
}

// Linux XP2 RVA 0x28887b0
int Gold::GetPurchaseCostByHash(GameCore::YieldTypes ePurchaseYield,
    GameCore::HashID itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    // Linux XP2 RVA 0x28891d0
    const auto matchesBuilding = [&itemHash](const Definition::Building* building) {
        return building->GetTypeHash() == itemHash;
    };
    const auto& buildings = Definitions::GetBuildingDefinitions();
    const auto building = std::find_if(buildings.begin(), buildings.end(), matchesBuilding);
    if (building != buildings.end())
        return GetBuildingPurchaseCost(ePurchaseYield,
            GameCore::BuildingTypes((*building)->GetCollectionIndex()));

    const auto& units = Definitions::GetUnitDefinitions();
    // Linux XP2 RVA 0x2889200
    const auto matchesUnit = [&itemHash](const Definition::Unit* unit) {
        return unit->GetTypeHash() == itemHash;
    };
    const auto unit = std::find_if(units.begin(), units.end(), matchesUnit);
    if (unit != units.end())
        return GetUnitPurchaseCost(ePurchaseYield, GameCore::UnitTypes((*unit)->GetCollectionIndex()),
            eMilitaryFormation);

    // Linux XP2 RVA 0x2889230
    const auto matchesDistrict = [&itemHash](const Definition::District* district) {
        return district->GetTypeHash() == itemHash;
    };
    const auto& districts = Definitions::GetDistrictDefinitions();
    const auto district = std::find_if(districts.begin(), districts.end(), matchesDistrict);
    if (district != districts.end())
        return GetDistrictPurchaseCost(ePurchaseYield,
            GameCore::DistrictTypes((*district)->GetCollectionIndex()));
    return 0;
}

// Linux XP2 RVA 0x2888930
::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> Gold::GetPurchasablePlots() const {
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> plots;
    for (int index = 0; index < CityHexspace::GetNumPlots(); ++index) {
        if (index == 0) continue;
        const auto* map = Context::Globals::GetMap();
        const auto* plot = CityHexspace::GetPlotFromCityIndex(m_pCity.get(), index);
        if (!map || !plot) continue;

        bool found = false;
        const auto cityID = GetCity().GetComponentID();
        map->IterateRing(plot, 1, [&found, &cityID](const Map::Plot::Instance* neighbor) {
            if (neighbor && neighbor->GetCityAttributes().GetOwningCity() == cityID) found = true;
        });
        if (!found) continue;

        if (GetPlotPurchaseCost(plot->GetLocation(), false) <= 0) continue;
        unsigned int plotIndex = plot->GetIndex();
        plots.push_back(static_cast<unsigned int&&>(plotIndex));
    }
    return plots;
}

// Linux XP2 RVA 0x2888a90
bool Gold::CanPurchasePlots(GameCore::City::Commands::ResultsType* pkResults) const {
    if (!(m_pCity != nullptr)) return false;
    const auto owner = GetCity().GetOwner();
    const auto level = Context::Globals::GetPlayer(owner).GetLevel();
    const auto* civilizationLevel = Definitions::GetCivilizationLevelDefinitions().Find(static_cast<uint>(level));
    if (!civilizationLevel) return false;
    if (civilizationLevel->IsCanAnnexTilesWithGold()) {
        auto plots = GetPurchasablePlots();
        if (plots.size() > 0) {
            if (pkResults) pkResults->SetVariant(0x7341ab55u, &plots.front(), plots.size());
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2888bb0
bool Gold::CanPlaceUnit(GameCore::UnitTypes eUnit) const {
    bool bCanPlace = false;
    if (m_pCity.get()) {
        [[maybe_unused]] const auto* pkMap = Context::Globals::GetMap();
        const auto* unit = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
        if (unit->IsStackable()) {
            bCanPlace = true;
        } else {
            [[maybe_unused]] const uint uiLayerID = Rules::Placement::GetInstance().GetDefaultMapLayer(eUnit);
            const bool bSpawnAtHolySite = unit->IsTrackReligion() ||
                Game::HeroesManager::Get().IsHeroUnitSpawnAtHolySite(eUnit);
            if (bSpawnAtHolySite) {
                GameCore::PlotCoord location;
                const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
                const auto& districts = GetCity().GetDistricts();
                for (auto districtIndex = districts.Begin(); districtIndex != districts.End(); ++districtIndex) {
                    const auto* district = districts.Find(*districtIndex);
                    if (!district || !district->IsComplete() || district->IsPillaged()) continue;
                    if (districts.IsOccupiedByEnemy(district->GetType())) continue;
                    if (!districtDefinitions.At(static_cast<uint>(district->GetType()))->IsAllowsHolyCity()) continue;
                    location = district->GetPlot()->GetLocation();
                }
                if (location.IsValid()) bCanPlace = CanPlaceAtLocation(eUnit, location);
            } else if (unit->GetCombat() > 0) {
                GameCore::PlotCoord location;
                const auto& districts = GetCity().GetDistricts();
                for (auto districtIndex = districts.Begin(); districtIndex != districts.End(); ++districtIndex) {
                    const auto* district = districts.Find(*districtIndex);
                    if (!district || !district->IsComplete() || district->IsPillaged()) continue;
                    const auto type = district->GetType();
                    if (districts.IsOccupiedByEnemy(type)) continue;
                    if (district->GetMilitaryDomain() !=
                        Definition::Utility::NameToDomainType(unit->GetDomainHash())) continue;
                    location = district->GetPlot()->GetLocation();
                    if (location.IsValid() && CanPlaceAtLocation(eUnit, location)) {
                        bCanPlace = true;
                        break;
                    }
                }
            }

            if (!bCanPlace) {
                const auto& cityLocation = GetCity().GetLocation();
                if (cityLocation.IsValid()) bCanPlace = CanPlaceAtLocation(eUnit, cityLocation);
            }
        }
    }
    return bCanPlace;
}

// Linux XP2 RVA 0x2888e90
bool Gold::CanPlaceAtLocation(GameCore::UnitTypes eUnit,
    const GameCore::PlotCoord& kLocation) const {
    const auto* map = Context::Globals::GetMap();
    const uint layer = Rules::Placement::GetInstance().GetDefaultMapLayer(eUnit);
    const auto& residentIDs = map->GetUnits().GetUnits(kLocation, layer);
    const auto* unit = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
    const auto eDomain = Definition::Utility::NameToDomainType(unit->GetDomainHash());
    if (eDomain == DomainTypes::DOMAIN_SEA) {
        const auto& cityLocation = GetCity().GetPlot()->GetLocation();
        if (cityLocation == kLocation && !GetCity().CanBuildUnitsOfDomain(DomainTypes::DOMAIN_SEA))
            return false;
    }

    const auto& manager = Unit::Manager::Get();
    for (auto resident = residentIDs.begin(); resident != residentIDs.end(); ++resident) {
        const auto * pkUnit = Unit::CManager::GetUnit(*resident);
#ifdef _MSC_VER
        if (!pkUnit) continue;
#endif
        const auto eLocationUnit = pkUnit->GetType();
        if (manager.AreTheSameType(eUnit, eLocationUnit)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2888fc0
bool Gold::CanPlaceUnitByHash(GameCore::HashID hID) const {
    const auto& units = Definitions::GetUnitDefinitions();
    // Linux XP2 RVA 0x2889380
    const auto matches = [&hID](const Definition::Unit* unit) {
        return unit->GetTypeHash() == hID.ID;
    };
    const auto unit = std::find_if(units.begin(), units.end(), matches);
    if (unit != units.end()) return CanPlaceUnit(GameCore::UnitTypes((*unit)->GetCollectionIndex()));
    return false;
}

// Linux XP2 RVA 0x2889060
GameCore::FixedPoint Gold::GetGoldFromCitizens() const {
    GameCore::FixedPoint result(0);
    if (m_iGoldFromCitizens > 0) {
        const int amount = m_pCity->GetPopulation() * m_iGoldFromCitizens;
        result = GameCore::FixedPoint(amount);
    }
    return result;
}

// Linux XP2 RVA 0x28890c0
AutoVariableString Gold::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_iPlotCostModifier=%i", m_iPlotCostModifier);
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2889120
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Gold & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::City {

void Gold::SetBuildingFaithPurchaseEnabled(GameCore::BuildingTypes buildingType, bool bNewValue) {
    if (buildingType == GameCore::BuildingTypes::NO_BUILDING) return;
    const auto& buildings = Definitions::GetBuildingDefinitions();
    const auto* building = buildings.Find(static_cast<uint>(buildingType));
    const int index = static_cast<int>(building->GetCollectionIndex());
    if (bNewValue) ++m_aiBuildingFaithPurchaseEnabled[index];
    else --m_aiBuildingFaithPurchaseEnabled[index];
}

// Linux XP2 RVA 0x2888410
bool Gold::IsUnitFaithPurchaseEnabled(GameCore::UnitTypes unitType) const {
    if (unitType != UnitTypes::NO_UNIT) {
        const auto& kUnitTypes = Definitions::GetUnitDefinitions();
        const int index = static_cast<int>(kUnitTypes.Find(static_cast<uint>(unitType))->GetCollectionIndex());
        return m_aiUnitFaithPurchaseEnabled[index] > 0;
    }
    return false;
}

bool Gold::IsBuildingFaithPurchaseEnabled(GameCore::BuildingTypes buildingType) const {
    if (buildingType != BuildingTypes::NO_BUILDING) {
        const auto buildingIndex = static_cast<uint>(buildingType);
        const auto& buildings = Definitions::GetBuildingDefinitions();
        const auto* definition = buildings.Find(buildingIndex);
        const int index = static_cast<int>(definition->GetCollectionIndex());
        return m_aiBuildingFaithPurchaseEnabled[index] > 0;
    }
    return false;
}

} // namespace GameCore::City
