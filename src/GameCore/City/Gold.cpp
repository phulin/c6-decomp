#include "GameCore/Game/BuyPlotRange.inl"
#include "GameCore/City/Gold.hpp"
#include "GameCore/ParentPtr.inl"
#include "FixedPointT.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x2889700
const GameCore::City::Instance & Gold::GetCity() const {
    return *m_pCity;
}

} // namespace GameCore::City

#include "Types/Vector.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DistrictHolyCity.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/BuildQueue.inl"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/District/Instance.inl"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/UnitContainer.inl"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore { extern YieldTypes YIELD_GOLD, YIELD_PRODUCTION; }

namespace GameCore::City {

// Linux XP2 RVA 0x2887930
Gold::Gold() = default;

// Linux XP2 RVA 0x2887a50
void Gold::Initialize(Instance* pCity) {
    {
        ParentPtr<Instance> city(pCity);
        m_pCity = city;
    }
    m_iGoldFromCitizens = 0;
    m_bCanPurchaseDistricts = false;
    m_iPlotCostModifier = m_iSiphonedGold = 0;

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

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x28887b0
int Gold::GetPurchaseCostByHash(GameCore::YieldTypes ePurchaseYield,
    GameCore::HashID itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    const auto& buildings = Definitions::GetBuildingDefinitions();
    // Linux XP2 RVA 0x28891d0
    const auto matchesBuilding = [&itemHash](const Definition::Building* building) {
        return building->GetTypeHash() == itemHash;
    };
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

    const auto& districts = Definitions::GetDistrictDefinitions();
    // Linux XP2 RVA 0x2889230
    const auto matchesDistrict = [&itemHash](const Definition::District* district) {
        return district->GetTypeHash() == itemHash;
    };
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

// Linux XP2 RVA 0x2888fc0
bool Gold::CanPlaceUnitByHash(GameCore::HashID hID) const {
    const auto& units = Definitions::GetUnitDefinitions();
    // Linux XP2 RVA 0x2889380
    const auto matches = [&hID](const Definition::Unit* unit) {
        return unit->GetTypeHash() == hID.ID;
    };
    const auto unit = std::find_if(units.begin(), units.end(), matches);
    if (unit == units.end()) return false;
    return CanPlaceUnit(GameCore::UnitTypes((*unit)->GetCollectionIndex()));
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
        const auto eLocationUnit = Unit::CManager::GetUnit(*resident)->GetType();
        if (manager.AreTheSameType(eUnit, eLocationUnit)) return false;
    }
    return true;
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
    const auto eGoldYield = YIELD_GOLD;
    const auto& kBonuses = Player::Bonuses::Get(GetCity().GetOwner());
    const GameCore::GovernmentBonusTypes eBonus = ePurchaseYield == eGoldYield
        ? GameCore::GovernmentBonusTypes(0x7530bd65u)
        : GameCore::GovernmentBonusTypes(0xc25143f9u);
    iDiscount += kBonuses.GetTotalBonus(eBonus);
    if (iDiscount != 0) {
        iCost = ((100 - iDiscount) * iCost) / 100;
        if (iCost < 1) iCost = 1;
    }

    const auto& kPlayerUnits = Context::Globals::GetPlayer(GetCity().GetOwner()).GetUnits();
    if (Definition::Utility::NameToFormationClassType(pkUnitDefinition->GetFormationClassHash()) !=
        static_cast<GameCore::FormationClassTypes>(2)) {
        if (kPlayerUnits.GetFavoredProductionYield() == ePurchaseYield) {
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
    const auto* building = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(eBuilding));
    if (!building) return 0;

    int cost = Rules::Economic::Get().CalculatePurchaseCostFromProductionCost(
        building->GetCost(), ePurchaseYield);
    cost = Rules::Economic::Get().AdjustForGameSpeed(cost);

    const int iDiscount = GetBuildingCostModifier(eBuilding);
    const auto goldYield = YIELD_GOLD;
    int iTotalDiscount;
    const auto& bonuses = Player::Bonuses::Get(GetCity().GetOwner());
    if (ePurchaseYield == goldYield)
        iTotalDiscount = bonuses.GetTotalBonus(GameCore::GovernmentBonusTypes(0x7530bd65u));
    else
        iTotalDiscount = bonuses.GetTotalBonus(GameCore::GovernmentBonusTypes(0xc25143f9u));
    iTotalDiscount += iDiscount;

    const auto majorityReligion = GetCity().GetReligion().GetMajorityReligion();
    if (static_cast<int>(majorityReligion) > 0) {
        if (Game::Religion::Get().IsEnabledByThisReligion(majorityReligion, eBuilding)) {
            const auto* religionInfo = Game::Religion::Get().GetReligion(majorityReligion);
            if (religionInfo && religionInfo->m_eFounder != GameCore::PlayerTypes::NO_PLAYER) {
                const auto& founder = Context::Globals::GetPlayer(religionInfo->m_eFounder);
                iTotalDiscount += founder.GetReligion().GetReligionBuildingDiscount();
            }
        }
    }

    if (iTotalDiscount > 0) {
        cost = ((100 - iTotalDiscount) * cost) / 100;
        if (cost < 1) cost = 1;
    }
    const int divisor = Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    return cost - cost % divisor;
}

// Linux XP2 RVA 0x2887ff0
int Gold::GetDistrictPurchaseCost(GameCore::YieldTypes ePurchaseYield,
    GameCore::DistrictTypes eDistrict) const {
    const auto* district = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(eDistrict));
    if (!district) return 0;

    int cost = Context::Globals::GetPlayer(GetCity().GetOwner()).GetDistricts().GetCost(eDistrict);
    cost = Rules::Economic::Get().CalculatePurchaseCostFromProductionCost(cost, ePurchaseYield);

    const int iDiscount = GetDistrictCostModifier(eDistrict);
    const auto goldYield = YIELD_GOLD;
    const auto& bonuses = Player::Bonuses::Get(GetCity().GetOwner());
    const auto bonusType = ePurchaseYield == goldYield
        ? GameCore::GovernmentBonusTypes(0x7530bd65u)
        : GameCore::GovernmentBonusTypes(0xc25143f9u);
    int iTotalDiscount = bonuses.GetTotalBonus(bonusType);
    iTotalDiscount += iDiscount;
    if (iTotalDiscount > 0) {
        cost = ((100 - iTotalDiscount) * cost) / 100;
        if (cost < 1) cost = 1;
    }

    const int divisor = Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    return cost - cost % divisor;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2887bb0
void GameCore::City::Gold::DoFoundCity() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x2887a00
Gold::~Gold() = default;

// Linux XP2 RVA 0x2b9c870
int Gold::GetSiphonedGold() const {
    return m_iSiphonedGold;
}

// Linux XP2 RVA 0x2b9c880
void Gold::ChangeSiphonedGold(int iDelta) {
    m_iSiphonedGold += iDelta;
}

// Linux XP2 RVA 0x2423020
void Gold::ChangeUnitCostModifier(GameCore::UnitTypes eUnit, int iDelta) {
    m_aiUnitCostModifier[int(eUnit)] += iDelta;
}

// Linux XP2 RVA 0x2889710
int Gold::GetUnitCostModifier(GameCore::UnitTypes eUnit) const {
    return m_aiUnitCostModifier[int(eUnit)];
}

// Linux XP2 RVA 0x241feb0
void Gold::ChangeBuildingCostModifier(GameCore::BuildingTypes eBuilding, int iDelta) {
    m_aiBuildingCostModifier[int(eBuilding)] += iDelta;
}

// Linux XP2 RVA 0x2889740
int Gold::GetBuildingCostModifier(GameCore::BuildingTypes eBuilding) const {
    return m_aiBuildingCostModifier[int(eBuilding)];
}

// Linux XP2 RVA 0x242ae40
void Gold::ChangeDistrictCostModifier(GameCore::DistrictTypes eDistrict, int iDelta) {
    m_aiDistrictCostModifier[int(eDistrict)] += iDelta;
}

// Linux XP2 RVA 0x2889770
int Gold::GetDistrictCostModifier(GameCore::DistrictTypes eDistrict) const {
    return m_aiDistrictCostModifier[int(eDistrict)];
}

// Linux XP2 RVA 0x2422180
void Gold::ChangePlotCostModifier(int iDelta) {
    m_iPlotCostModifier += iDelta;
}

// Linux XP2 RVA 0x242cad0
void Gold::ChangePlotCostTerrainModifier(GameCore::TerrainTypes eTerrain, int iDelta) {
    m_aiPlotCostTerrainModifier[int(eTerrain)] += iDelta;
}

// Linux XP2 RVA 0x2428500
void Gold::SetCanPurchaseDistricts(bool bEnabled) {
    m_bCanPurchaseDistricts = bEnabled;
}

// Linux XP2 RVA 0x2705c40
bool Gold::CanPurchaseDistricts() const {
    return m_bCanPurchaseDistricts;
}

// Linux XP2 RVA 0x2428540
void Gold::ChangeGoldFromCitizens(int iDelta) {
    m_iGoldFromCitizens += iDelta;
}

// Linux XP2 RVA 0x2888410
bool Gold::IsUnitFaithPurchaseEnabled(GameCore::UnitTypes unitType) const {
    if (unitType == UnitTypes::NO_UNIT) return false;
    const auto* definition = Definitions::GetUnitDefinitions().Find(static_cast<uint>(unitType));
    const int index = static_cast<int>(definition->GetCollectionIndex());
    return m_aiUnitFaithPurchaseEnabled[index] > 0;
}

// Linux XP2 RVA 0x2888460
bool Gold::IsBuildingFaithPurchaseEnabled(GameCore::BuildingTypes buildingType) const {
    if (buildingType == BuildingTypes::NO_BUILDING) return false;
    const auto* definition = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(buildingType));
    const int index = static_cast<int>(definition->GetCollectionIndex());
    return m_aiBuildingFaithPurchaseEnabled[index] > 0;
}

// Linux XP2 RVA 0x28882b0
bool Gold::IsBuildingFaithPurchaseEnabled(GameCore::HashID itemHash) const {
    const auto& buildings = Definitions::GetBuildingDefinitions();
    const auto& enabled = m_aiBuildingFaithPurchaseEnabled;
    // Linux XP2 RVA 0x2889170
    const auto matches = [&itemHash](const Definition::Building* building) {
        return building->GetTypeHash() == itemHash;
    };
    const auto it = std::find_if(buildings.begin(), buildings.end(), matches);
    if (it == buildings.end()) return false;
    const auto index = (*it)->GetCollectionIndex();
    return enabled[index] > 0;
}

// Linux XP2 RVA 0x2888360
bool Gold::IsUnitFaithPurchaseEnabled(GameCore::HashID itemHash) const {
    const auto& units = Definitions::GetUnitDefinitions();
    const auto& enabled = m_aiUnitFaithPurchaseEnabled;
    // Linux XP2 RVA 0x28891a0
    const auto matches = [&itemHash](const Definition::Unit* unit) {
        return unit->GetTypeHash() == itemHash;
    };
    const auto it = std::find_if(units.begin(), units.end(), matches);
    if (it == units.end()) return false;
    const auto index = (*it)->GetCollectionIndex();
    return enabled[index] > 0;
}

// Linux XP2 RVA 0x2887fa0
void Gold::SetUnitFaithPurchaseEnabled(GameCore::UnitTypes unitType, bool bNewValue) {
    if (unitType == GameCore::UnitTypes::NO_UNIT) return;
    const auto* unit = Definitions::GetUnitDefinitions().Find(static_cast<uint>(unitType));
    const int index = static_cast<int>(unit->GetCollectionIndex());
    int& count = m_aiUnitFaithPurchaseEnabled[index];
    int value = count;
    if (bNewValue) value += 1;
    else value -= 1;
    count = value;
}

// Linux XP2 RVA 0x28881d0
void Gold::SetBuildingFaithPurchaseEnabled(GameCore::BuildingTypes buildingType, bool bNewValue) {
    if (buildingType == GameCore::BuildingTypes::NO_BUILDING) return;
    const auto* building = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(buildingType));
    const int index = static_cast<int>(building->GetCollectionIndex());
    int& count = m_aiBuildingFaithPurchaseEnabled[index];
    int value = count;
    if (bNewValue) value += 1;
    else value -= 1;
    count = value;
}

// Linux XP2 RVA 0x2888100
void Gold::SetUnitFaithPurchaseByTag(std::string& kTag, bool bNewValue) {
    const auto& units = Definitions::GetUnitDefinitions();
    for (const auto& unit : units) {
        if (Game::HeroesManager::Get().IsActive()) {
            const auto index = unit->GetCollectionIndex();
            if (static_cast<int>(Game::HeroesManager::Get().GetUnitHeroClassType(GameCore::UnitTypes(index))) != -1)
                continue;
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

} // namespace GameCore::City

// Linux XP2 RVA 0x28897c0
int GameCore::City::Gold::GetPlotCostModifier() const { return m_iPlotCostModifier; }

namespace GameCore::City {

// Linux XP2 RVA 0x28897d0
int Gold::GetPlotCostTerrainModifier(GameCore::TerrainTypes eTerrain) const {
    return m_aiPlotCostTerrainModifier[static_cast<unsigned long long>(eTerrain)];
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

// Linux XP2 RVA 0x28884b0
int Gold::GetPlotPurchaseCost(GameCore::PlotCoord kCoord, bool ignoreAdjacency) const {
    const auto* map = Context::Globals::GetMap();
    const auto* plot = map->GetPlot(kCoord);
    if (!plot->GetLocation().IsValid()) return -1;

    const int maxRange = Context::Globals::GetParameters()->CITY_MAX_BUY_PLOT_RANGE();
    if (map->GetPlotDistance(plot->GetLocation(), GetCity().GetLocation()) > maxRange) return -1;
    if (plot->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) return -1;

    int direction = 0;
    for (; direction < 6; ++direction) {
        const auto* neighbor = map->GetAdjacentPlot(plot->GetLocation(),
            static_cast<GameCore::DirectionTypes>(direction));
        if (!neighbor) continue;
        if (!neighbor->GetLocation().IsValid()) continue;
        const auto neighborOwner = neighbor->GetOwner();
        if (neighborOwner == GetCity().GetOwner()) {
            break;
        }
    }
    if (direction == 6 && !ignoreAdjacency) return -1;

    const int distanceMultiplier =
        Context::Globals::GetParameters()->PLOT_INFLUENCE_DISTANCE_MULTIPLIER();
    const int distanceDivisor =
        Context::Globals::GetParameters()->PLOT_INFLUENCE_DISTANCE_DIVISOR();
    const int baseCost = Context::Globals::GetParameters()->PLOT_BUY_BASE_COST();
    const int distance = map->GetPlotDistance(GetCity().GetLocation(), plot->GetLocation());
    const int influenceDistance = distance * distanceMultiplier / distanceDivisor;
    int cost = influenceDistance * baseCost / 100;

    const auto owner = GetCity().GetOwner();
    const auto& player = Context::Globals::GetPlayer(owner);
    const int techPercent = player.GetTechs().GetPercentCompleteAllTechs();
    const int civicPercent = player.GetCulture().GetPercentCompleteAllCivics();
    int progress;
    if (techPercent > civicPercent)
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
