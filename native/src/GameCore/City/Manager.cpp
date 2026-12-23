#include "GameCore/ParentPtr.inl"
#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Configuration/Game/Functions.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/InitializationParameters.hpp"
#include "GameCore/City/Placement.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/GreatWorkBuilding.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/CityPlotArray.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Rules/Buildings/Functions.hpp"
#include "GameCore/Rules/Buildings/Instance.hpp"
#include "GameCore/Rules/Buildings/Shared/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Message/Signal.inl"
#include "RecycledIDContainer.inl"
#include "Types/Vector.inl"
#include "FAutoArchiveHeader.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Manager.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28b93e0
void Manager::ChangeDamage(GameCore::District::Instance * pkDistrict, int iDamageDelta,
                           GameCore::DefenseTypes eDefenseType, GameCore::PlayerTypes eDamagedByWho) {
    if (pkDistrict) pkDistrict->ChangeDamage(eDefenseType, iDamageDelta, eDamagedByWho);
}

// Linux XP2 RVA 0x28b9400
void Manager::SetComplete(GameCore::District::Instance * pkDistrict, bool bState, bool bOriginalConstruction) {
    if (!pkDistrict) return;
    pkDistrict->SetComplete(bState, bOriginalConstruction);
    const auto * pkPlot = pkDistrict->GetPlot();
    const auto ePlayer = pkDistrict->GetOwner();
    auto * pkMap = Context::Globals::GetMap();
    auto & kRouteBuilder = pkMap->GetRouteBuilder();
    const auto eRoute = kRouteBuilder.GetBestRouteToBuild(pkPlot, ePlayer, static_cast<UnitTypes>(-1));
    if (eRoute == static_cast<RouteTypes>(-1)) return;
    if (!Context::Globals::GetMap()->GetRouteBuilder().CanHaveRoute(pkPlot, eRoute)) return;
    Context::Globals::GetPlayer(pkDistrict->GetOwner());
    auto & kEditRouteBuilder = Context::Globals::EditMap()->GetRouteBuilder();
    auto & kEditMap = *Context::Globals::EditMap();
    auto * pkEditPlot = kEditMap.EditPlot(pkPlot->GetIndex());
    kEditRouteBuilder.SetRouteType(pkEditPlot, eRoute, ePlayer);
}

// Linux XP2 RVA 0x28b94f0
void Manager::Heal(GameCore::City::Instance * pkCity) {
    const GameCore::City::Districts & kDistricts = pkCity->GetDistricts();
    GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(pkCity->GetOwner());
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>::const_iterator itr = kDistricts.Begin();
    while (itr != kDistricts.End()) {
        GameCore::District::Instance * pkDistrict = kPlayer.GetDistricts().Find(*itr);
        if (pkDistrict) {
            if (pkDistrict->IsBesieged()) {
                if (pkDistrict->IsCityCenter()) {
                    Context::Globals::GetGame()->GetSignals().OnCityBesieged.Dispatch(pkCity);
                    Localization::String szMessage;
                    Localization::String szSummary;
                    {
                        const Localization::String & szText = Localization::Lookup(
                            "LOC_NOTIFICATION_CITY_BESIEGED_BY_OTHER_PLAYER_MESSAGE");
                        szMessage = szText;
                    }
                    {
                        const Localization::String & szText = Localization::Lookup(
                            "LOC_NOTIFICATION_CITY_BESIEGED_BY_OTHER_PLAYER_SUMMARY");
                        szSummary = szText;
                    }
                    szMessage << pkCity->GetName();
                    const GameCore::Reporting::Notification::Type notificationType(0x17ca2d2f);
                    GameCore::Reporting::Notification::Send(kPlayer.GetID(), notificationType,
                                                             pkCity->GetLocation(), szMessage, szSummary);
                }
            } else if (!kDistricts.IsContaminated(pkDistrict->GetType()) && !pkDistrict->IsPillaged()) {
                const int iHeal = Context::Globals::GetParameters()->COMBAT_HEAL_CITY_GARRISON();
                pkDistrict->ChangeDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629), -iHeal,
                                         static_cast<GameCore::PlayerTypes>(-1));
            }
        }
        ++itr;
    }
}

// Linux XP2 RVA 0x28b9740
GameCore::Unit::Instance * Manager::CreateUnit(GameCore::City::Instance * pkCity,
                                               GameCore::UnitTypes eUnitType,
                                               const GameCore::PlotCoord & kLocation,
                                               GameCore::MilitaryFormationTypes eMilitaryFormation,
                                               bool bAllowUniqueOverride) {
    if (!pkCity) return nullptr;
    GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(pkCity->GetOwner());
    if (bAllowUniqueOverride) eUnitType = kPlayer.GetUnits().GetBuildUnit(eUnitType);
    const GameCore::Definition::UnitReference pUnitInfo =
        GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnitType));
    if (!pUnitInfo) return nullptr;
    GameCore::PlotCoord spawnLocation(kLocation);
    uint uiTargetUnitMapLayer = GameCore::Rules::Placement::GetInstance().GetDefaultMapLayer(eUnitType);
    GameCore::DomainTypes eUnitDomain = GameCore::Definition::Utility::NameToDomainType(pUnitInfo->GetDomainHash());
    const GameCore::Unit::Manager & kUnitManager = GameCore::Unit::Manager::Get();

    if (pUnitInfo->GetCombat() > 0) {
        const GameCore::City::Districts & kDistricts = pkCity->GetDistricts();
        ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>::const_iterator it = kDistricts.Begin();
        while (it != kDistricts.End()) {
            GameCore::District::Instance * pDistrict = kDistricts.Find(*it);
            if (pDistrict && pDistrict->IsComplete()) {
                GameCore::DistrictTypes eDistrict = pDistrict->GetType();
                if (!kDistricts.IsOccupiedByEnemy(eDistrict) && pDistrict->GetMilitaryDomain() == eUnitDomain &&
                    !kDistricts.IsOccupiedByEnemy(pDistrict->GetType()) &&
                    !kDistricts.IsContaminated(pDistrict->GetType()) &&
                    !kDistricts.AreAllPillaged(pDistrict->GetType())) {
                    GameCore::PlotCoord districtLocation = pDistrict->GetPlot()->GetLocation();
                    if (!pUnitInfo->IsStackable()) {
                        const auto * pkMap = Context::Globals::GetMap();
                        const GameCore::Map::ComponentIDFixedVector & kUnits =
                            pkMap->GetUnits().GetUnits(districtLocation, uiTargetUnitMapLayer);
                        bool bExistingDistrictUnit = false;
                        for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kUnits.begin();
                             itr != kUnits.end(); ++itr) {
                            const GameCore::Unit::Instance * pUnit = GameCore::Unit::CManager::GetUnit(*itr);
                            GameCore::UnitTypes eDistrictUnit = pUnit->GetType();
                            if (kUnitManager.AreTheSameType(eUnitType, eDistrictUnit)) bExistingDistrictUnit = true;
                        }
                        if (!bExistingDistrictUnit) {
                            spawnLocation = districtLocation;
                        } else if (pkCity->GetPlot()->IsCoastalLand(-1) ||
                                   eUnitDomain != static_cast<GameCore::DomainTypes>(0)) {
                            const GameCore::Map::ComponentIDFixedVector & kCityUnits =
                                pkMap->GetUnits().GetUnits(kLocation, uiTargetUnitMapLayer);
                            bool bExistingCityUnit = false;
                            for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kCityUnits.begin();
                                 itr != kCityUnits.end(); ++itr) {
                                const GameCore::Unit::Instance * pUnit = GameCore::Unit::CManager::GetUnit(*itr);
                                GameCore::UnitTypes eCityUnit = pUnit->GetType();
                                if (kUnitManager.AreTheSameType(eUnitType, eCityUnit)) bExistingCityUnit = true;
                            }
                            if (!bExistingCityUnit) spawnLocation = kLocation;
                        }
                    }
                }
            }
            ++it;
        }
    }

    bool bTrySpawnAtHolySite = pUnitInfo->IsTrackReligion();
    GameCore::ReligionTypes eUnitReligion = static_cast<GameCore::ReligionTypes>(-1);
    if (bTrySpawnAtHolySite) {
        eUnitReligion = pkCity->GetReligion().GetMajorityReligion();
        if (eUnitReligion == static_cast<GameCore::ReligionTypes>(-1))
            eUnitReligion = kPlayer.GetReligion().GetReligionTypeCreated();
        if (eUnitReligion == static_cast<GameCore::ReligionTypes>(-1))
            eUnitReligion = kPlayer.GetReligion().GetReligionInMajorityOfCities();
        if (eUnitReligion == static_cast<GameCore::ReligionTypes>(-1)) return nullptr;
    }
    bTrySpawnAtHolySite = bTrySpawnAtHolySite ||
        GameCore::Game::HeroesManager::Get().IsHeroUnitSpawnAtHolySite(eUnitType);
    if (bTrySpawnAtHolySite) {
        const GameCore::Definition::DistrictCollection & kDistrictDefs =
            GameCore::Definitions::GetDistrictDefinitions();
        const auto & kDistricts = pkCity->GetDistricts();
        ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>::const_iterator it = kDistricts.Begin();
        while (it != kDistricts.End()) {
            GameCore::District::Instance * pDistrict = kDistricts.Find(*it);
            if (pDistrict && pDistrict->IsComplete()) {
                GameCore::DistrictTypes eDistrict = pDistrict->GetType();
                if (!kDistricts.IsOccupiedByEnemy(eDistrict) &&
                    !kDistricts.IsContaminated(pDistrict->GetType()) &&
                    !kDistricts.AreAllPillaged(pDistrict->GetType()) &&
                    kDistrictDefs.At(static_cast<uint>(pDistrict->GetType()))->IsAllowsHolyCity() &&
                    !pUnitInfo->IsStackable()) {
                    GameCore::PlotCoord districtLocation = pDistrict->GetPlot()->GetLocation();
                    const auto * pkMap = Context::Globals::GetMap();
                    const GameCore::Map::ComponentIDFixedVector & kUnits =
                        pkMap->GetUnits().GetUnits(districtLocation, uiTargetUnitMapLayer);
                    bool bExistingDistrictUnit = false;
                    for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kUnits.begin();
                         itr != kUnits.end(); ++itr) {
                        const GameCore::Unit::Instance * pUnit = GameCore::Unit::CManager::GetUnit(*itr);
                        GameCore::UnitTypes eDistrictUnit = pUnit->GetType();
                        if (kUnitManager.AreTheSameType(eUnitType, eDistrictUnit)) bExistingDistrictUnit = true;
                    }
                    if (!bExistingDistrictUnit) spawnLocation = districtLocation;
                }
            }
            ++it;
        }
    }
    if (!spawnLocation.IsValid()) return nullptr;

    GameCore::Unit::InitializationParameters kUnitParams;
    kUnitParams.m_CityID = pkCity->GetComponentID();
    kUnitParams.m_eUnitTypeHash = pUnitInfo->GetTypeHash();
    GameCore::Unit::Manager & kEditUnitManager = GameCore::Unit::Manager::Edit();
    GameCore::Player::Instance * pPlayer = GameCore::Player::Manager::Edit().EditValidPlayer(pkCity->GetOwner());
    GameCore::PlotCoord kDefaultLocation;
    GameCore::Unit::Instance * pFirstUnit = kEditUnitManager.InitUnit(pPlayer, kDefaultLocation, kUnitParams);
    if (!pFirstUnit) return nullptr;
    pFirstUnit->SetMilitaryFormation(eMilitaryFormation);

    if (auto * pkDistrict = CManager::GetDistrictAt(spawnLocation)) {
        if (pkDistrict->IsComplete() && pFirstUnit->GetDomain() == static_cast<GameCore::DomainTypes>(1) &&
            pkDistrict->GetAirSlots() > 0) {
            GameCore::Player::DistrictID districtID = pkDistrict->GetComponentID();
            GameCore::Player::UnitID unitID = pFirstUnit->GetComponentID();
            GameCore::ObjectPairing::Manager::GetInstance().AddChild(districtID, unitID);
        }
    }
    if (pUnitInfo->IsTrackReligion()) {
        pFirstUnit->EditReligion().SetReligionType(eUnitReligion);
        const int iExtraPromotions = pkCity->GetReligion().GetNumExtraPromotions();
        if (iExtraPromotions > 0)
            pFirstUnit->EditExperience().ChangeStoredPromotions(
                pkCity->GetReligion().GetNumExtraPromotions());
    }
    if (pUnitInfo->IsExtractsArtifacts()) {
        pFirstUnit->EditArchaeology().SetHomeCityID(pkCity->GetID());
        const auto & kPrereqBuildings = pUnitInfo->GetPrereqBuildingCollection();
        for (const GameCore::Definition::Building * const & prereqBuilding : kPrereqBuildings) {
            if (prereqBuilding) {
                pFirstUnit->EditArchaeology().SetHomeBuilding(
                    static_cast<GameCore::BuildingTypes>(prereqBuilding->GetCollectionIndex()));
                break;
            }
        }
    }
    GameCore::Unit::Placement::Set(pFirstUnit, spawnLocation, 1, 0);
    const GameCore::PlayerTypes owner = pkCity->GetOwner();
    if (owner != static_cast<GameCore::PlayerTypes>(-1) &&
        pkCity->GetOwner() <= static_cast<GameCore::PlayerTypes>(63))
        Context::Globals::GetGame()->GetSignals().OnUnitCreatedInCity.Dispatch(pFirstUnit, pkCity);
    kPlayer.EditStats().UnitConstructed(pFirstUnit);
    kPlayer.EditUnits().RecomputeCost(eUnitType);
    return pFirstUnit;
}

// Linux XP2 RVA 0x28ba120
int Manager::GetGameAverageCitySize() {
    int iTotalSize = 0;
    int iNumCities = 0;
    for (const auto * pkPlayer : Context::Globals::GetPlayerManager().GetAliveMajors()) {
        const auto & kCities = pkPlayer->GetCities();
        auto itrCity = kCities.Begin();
        while (itrCity != kCities.End()) {
            ++iNumCities;
            iTotalSize += itrCity->GetPopulation();
            ++itrCity;
        }
    }
    if (iNumCities > 0) return iTotalSize / iNumCities;
    return 0;
}

// Linux XP2 RVA 0x28ba200
int Manager::GetNumBuildings(GameCore::BuildingTypes eBuilding) {
    return GameCore::Game::Stats::Get().GetNumBuildingsBuilt(eBuilding);
}

// Linux XP2 RVA 0x28ba390
GameCore::City::Instance * Manager::Transfer(GameCore::City::Instance * pkCity,
                                             GameCore::PlayerTypes eNewOwner,
                                             GameCore::CityTransferTypes eTransferType) {
    // Linux XP2 RVA 0x28bc8a0
    // Linux XP2 RVA 0x28bc8e0
    struct DistrictEntry {
        GameCore::PlotCoord location;
        GameCore::DistrictTypes type;
        bool complete;
        bool pillaged;
        int garrisonDamage;
        int outerDamage;
        int cost;
        GameCore::Player::ComponentID id;
    };
    // Linux XP2 RVA 0x28bc950
    // Linux XP2 RVA 0x28bca70
    // Linux XP2 RVA 0x28bcac0
    struct ImprovementEntry {
        GameCore::PlotCoord location;
        GameCore::ImprovementTypes type;
        GameCore::Player::ComponentID id;
        bool pillaged;
    };

    GameCore::Context::Globals::GetGame()->GetSignals().OnCityTransferred.Dispatch(
        pkCity, eNewOwner, eTransferType);
    GameCore::ObjectPairing::Manager & kObjPairingManager =
        GameCore::ObjectPairing::Manager::GetInstance();
    GameCore::Player::Instance & kNewOwner = GameCore::Context::Globals::GetPlayer(eNewOwner);
    GameCore::Map::Instance & kMap = GameCore::Map::EditInstance();
    const GameCore::PlotCoord kLocation = pkCity->GetLocation();
    const GameCore::PlayerTypes ePrevOwner = pkCity->GetOwner();
    GameCore::Player::Instance & kPreviousOwner = GameCore::Context::Globals::GetPlayer(ePrevOwner);
    const bool bWasCapital = pkCity->IsCapital();
    const bool bWasOriginalCapital = pkCity->IsOriginalCapital();
    const GameCore::PlayerTypes eOriginalOwner = pkCity->GetOriginalOwner();
    GameCore::City::GreatWorkBuildingArray kGreatWorks(pkCity->GetBuildings().GetGreatWorkBuildings());
    eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> aMovedGreatWorks;
    GameCore::Map::CityPlots & kMapCityPlots = kMap.GetCityPlots();
    GameCore::Map::CityPlotArray kPlots;
    const GameCore::Player::CityID kOldCityID = pkCity->GetComponentID();
    kMapCityPlots.GetPurchasedPlots(kOldCityID, kPlots);

    ::Types::Vector<DistrictEntry, ::Types::LinearAlloc::Default<1, 0> > kDistrictList;
    const GameCore::City::Districts & cityDistricts = pkCity->GetDistricts();
    kDistrictList.reserve(cityDistricts.GetList().size());
    for (const unsigned int & districtId : cityDistricts) {
        const GameCore::District::Instance * pkDistrict = cityDistricts.GetDistrictByID(districtId);
        if (pkDistrict->IsCityCenter() || !pkDistrict->IsComplete()) continue;
        if (pkDistrict->GetTypeHash() == 0x62f1b509 &&
            pkCity->GetBuildings().GetWonderAtLocation(
                kMap.GetPlotIndex(pkDistrict->GetLocation())) == static_cast<GameCore::BuildingTypes>(-1))
            continue;
        kDistrictList.push_back();
        DistrictEntry & kEntry = kDistrictList.back();
        kEntry.type = pkDistrict->GetType();
        kEntry.location = pkDistrict->GetLocation();
        kEntry.complete = pkDistrict->IsComplete();
        kEntry.pillaged = pkDistrict->IsPillaged();
        kEntry.garrisonDamage = pkDistrict->GetDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629));
        kEntry.outerDamage = pkDistrict->GetDamage(static_cast<GameCore::DefenseTypes>(0x6da56a3d));
        kEntry.cost = pkDistrict->GetCost();
        kEntry.id = pkDistrict->GetComponentID();
    }

    eastl::vector<ImprovementEntry, eastl::allocator> kImprovementList;
    for (int kCityPlot : kPlots) {
        GameCore::Map::Plot::Instance * pkPlot = kMap.EditPlot(kCityPlot);
        if (pkPlot->GetImprovementType() == static_cast<GameCore::ImprovementTypes>(-1) ||
            pkPlot->GetImprovementOwner() != ePrevOwner) continue;
        ImprovementEntry & kImprovement = kImprovementList.push_back();
        kImprovement.location = pkPlot->GetLocation();
        kImprovement.type = pkPlot->GetImprovementType();
        kImprovement.pillaged = pkPlot->IsImprovementPillaged();
        kImprovement.id = pkPlot->GetImprovementID();
        kMap.GetImprovementBuilder().SetImprovementType(
            pkPlot, static_cast<GameCore::ImprovementTypes>(-1),
            static_cast<GameCore::PlayerTypes>(-1), static_cast<GameCore::DirectionTypes>(-1), false);
    }

    const Data::TypedVariantMap kOldCityProps(pkCity->GetDynamicProperties());
    const int oldPopulation = pkCity->GetPopulation();
    const GameCore::FixedPoint oldLoyalty(pkCity->GetCulturalIdentity().GetLoyalty());
    const int iCityCenterGarrisonDamage =
        pkCity->GetDistrict().GetDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629));
    const int iCityCenterOuterDefenseDamage =
        pkCity->GetDistrict().GetDamage(static_cast<GameCore::DefenseTypes>(0x6da56a3d));
    GameCore::City::Buildings kTempBuildings(pkCity->GetBuildings());
    GameCore::City::Religion kTempReligion(pkCity->GetReligion());
    const GameCore::City::PlayerIdentityPresenceList kIdentitiesBeforeTransfer(
        pkCity->GetCulturalIdentity().m_aIdentitiesPresent.get());

    const GameCore::Map::Plot::Instance * pkPlot = pkCity->GetPlot();
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    bool bConverted = false;
    for (int iI = 0; iI < 6 && !bConverted; ++iI) {
        const GameCore::Map::Plot::Instance * pAdjacentPlot = pkMap->GetAdjacentPlot(
            pkPlot->GetX(), pkPlot->GetY(), static_cast<GameCore::DirectionTypes>(iI));
        if (!pAdjacentPlot) continue;
        const GameCore::Map::UnitContainer & kUnits = pkMap->GetUnits();
        for (int iLayerIndex = 0; iLayerIndex < kUnits.GetLayerCount(); ++iLayerIndex) {
            const GameCore::PlotCoord kAdjacentLocation = pAdjacentPlot->GetLocation();
            const GameCore::Map::ComponentIDFixedVector & kUnitList =
                kUnits.GetUnitsByIndex(kAdjacentLocation, iLayerIndex);
            for (auto itr = kUnitList.begin(); itr != kUnitList.end(); ++itr) {
                if (!itr->IsValid()) continue;
                const GameCore::Unit::Instance * pUnit = GameCore::Unit::CManager::GetUnit(*itr);
                if (!pUnit->IsDominantOnConquer()) continue;
                const GameCore::ReligionTypes eReligion = kNewOwner.GetReligion().GetReligionInMajorityOfCities();
                const GameCore::FixedPoint xReligiousPressure =
                    kTempReligion.PressureNeededForMajority(eReligion) * GameCore::FixedPoint(2);
                kTempReligion.AddReligiousPressure(
                    static_cast<GameCore::City::ReligiousFollowerChangeReason>(3), eReligion,
                    xReligiousPressure, static_cast<GameCore::PlayerTypes>(-1));
                bConverted = true;
                break;
            }
            if (bConverted) break;
        }
    }

    GameCore::Player::Manager & kPlayerManager = GameCore::Player::Manager::GetInstance();
    const auto playerList = kPlayerManager.GetAliveMajorIDs();
    for (GameCore::PlayerTypes ePlayer : playerList) {
        GameCore::Player::Governors & kPlayerGovernors = GameCore::Player::Governors::Edit(ePlayer);
        kPlayerGovernors.RemoveGovernorFromCity(pkCity);
    }

    GameCore::City::InitializationParameters kParams;
    kParams.m_eOriginalOwner = eOriginalOwner;
    kParams.m_bCapital = kNewOwner.GetCities().GetCount() == 0;
    kParams.m_bOriginalCapital = bWasOriginalCapital;
    kParams.m_eTransferType = eTransferType;
    kParams.m_iTurnCityFounded = pkCity->GetTurnCityFounded();
    kParams.m_szName = pkCity->GetName();
    pkCity->SetAsCapital(false);
    kPreviousOwner.EditCities().Destroy(pkCity, true);

    for (const ImprovementEntry & kImprovement : kImprovementList) {
        GameCore::Rules::Placement::Get().ExecuteForcedUnitRebase(
            kImprovement.id, kImprovement.location);
    }
    for (const DistrictEntry & kDistrict : kDistrictList) {
        GameCore::Rules::Placement::Get().ExecuteForcedUnitRebase(
            kDistrict.id, kDistrict.location);
    }
    if (bWasCapital) {
        if (bWasOriginalCapital && eOriginalOwner == ePrevOwner) {
            Localization::String szMessage;
            Localization::String szSummary;
            {
                Localization::String szText = Localization::Lookup("LOC_NOTIFICATION_CAPITAL_LOST_MESSAGE");
                szMessage = szText;
            }
            {
                Localization::String szText = Localization::Lookup("LOC_NOTIFICATION_CAPITAL_LOST_SUMMARY");
                szSummary = szText;
            }
            szMessage << GameCore::Context::Globals::GetConfiguration()->
                GetPlayerConfiguration(static_cast<uint>(ePrevOwner)).GetCivilizationShortDescription();
            szMessage << GameCore::Context::Globals::GetConfiguration()->
                GetPlayerConfiguration(static_cast<uint>(eNewOwner)).GetCivilizationShortDescription();
            const GameCore::Reporting::Notification::Type kCapitalCaptured(0xfb03a583);
            GameCore::Reporting::Notification::Send(eNewOwner, kCapitalCaptured,
                                                    kLocation, szMessage, szSummary);
            const GameCore::Reporting::Notification::Type kCapitalLost(0xf62e7eab);
            GameCore::Reporting::Notification::Send(ePrevOwner, kCapitalLost,
                                                    kLocation, szMessage, szSummary);
        }
        FindandMovetoNewCapital(ePrevOwner, kGreatWorks, aMovedGreatWorks);
    }
    kPreviousOwner.EditDiplomacy().CheckIfOccupyingCities(eNewOwner);
    GameCore::City::Placement::Parameters kPlacement(kLocation);
    GameCore::City::Instance * pkNewCity =
        kNewOwner.EditCities().Create(kParams, kPlacement, true);
    if (!pkNewCity) return nullptr;
    pkNewCity->SetLastTransferType(eTransferType);
    if (eTransferType == GameCore::CityTransferTypes::BY_GIFT ||
        eTransferType == GameCore::CityTransferTypes::BY_CULTURAL_IDENTITY) {
        pkNewCity->EditDistrict().SetDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629),
                                             iCityCenterGarrisonDamage);
        pkNewCity->EditDistrict().SetDamage(static_cast<GameCore::DefenseTypes>(0x6da56a3d),
                                             iCityCenterOuterDefenseDamage);
    } else {
        const int iDamagePercent = GameCore::Context::Globals::GetParameters()->
            CITY_CAPTURED_DAMAGE_PERCENTAGE();
        const int iCapturedCityDamage =
            pkNewCity->GetDistrict().GetMaxDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629)) *
            iDamagePercent / 100;
        pkNewCity->EditDistrict().SetDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629),
                                             iCapturedCityDamage);
        if (kNewOwner.GetCities().GetCityUrbanDefenses() > 0)
            pkNewCity->EditDistrict().SetDamage(static_cast<GameCore::DefenseTypes>(0x6da56a3d),
                                                 iCityCenterOuterDefenseDamage);
    }
    const GameCore::Player::CityID kNewCityID = pkNewCity->GetComponentID();
    kMapCityPlots.SetPurchasedPlots(kNewCityID, kPlots);

    const auto & kDistrictDefinitions = GameCore::Definitions::GetDistrictDefinitions();
    for (const DistrictEntry & kDistrict : kDistrictList) {
        const GameCore::Definition::District * pkDistrictInfo =
            kDistrictDefinitions.At(static_cast<uint>(kDistrict.type));
        if (!pkDistrictInfo || pkDistrictInfo->IsCaptureRemovesDistrict()) continue;
        if (!pkDistrictInfo->IsInternalOnly() && pkDistrictInfo->IsOnePerCity() &&
            pkNewCity->GetDistricts().HasDistrict(kDistrict.type, false, false)) continue;
        GameCore::DistrictTypes eDistrictToBuild =
            kNewOwner.GetDistricts().GetBuildDistrict(kDistrict.type);
        if (eDistrictToBuild == static_cast<GameCore::DistrictTypes>(-1)) {
            for (const auto * pkReplace : pkDistrictInfo->GetReplacesCollection()) {
                if (!pkReplace) continue;
                eDistrictToBuild = static_cast<GameCore::DistrictTypes>(
                    pkReplace->GetBaseDistrictReference()->GetCollectionIndex());
                break;
            }
        }
        if (eDistrictToBuild == static_cast<GameCore::DistrictTypes>(-1) ||
            !kNewOwner.GetDistricts().CanEverZone(eDistrictToBuild)) continue;
        GameCore::District::Instance * pkNewDistrict = pkNewCity->EditDistricts().Create(
            kDistrict.location, eDistrictToBuild, kDistrict.complete, false);
        if (!pkNewDistrict) continue;
        pkNewDistrict->SetCost(kDistrict.cost);
        pkNewCity->EditDistricts().SetPillaged(pkNewDistrict, kDistrict.pillaged,
                                               static_cast<GameCore::PlayerTypes>(-1), eTransferType);
        GameCore::City::Placement::Set(pkNewDistrict, kDistrict.location);
        pkNewDistrict->SetDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629),
                                 kDistrict.garrisonDamage);
        pkNewDistrict->SetDamage(static_cast<GameCore::DefenseTypes>(0x6da56a3d),
                                 kDistrict.outerDamage);
        const auto * pkDistrictXP2 = GameCore::Definitions::GetDistrict_XP2Definitions().Find(
            pkNewDistrict->GetTypeHash());
        if (pkDistrictXP2 && pkDistrictXP2->IsCanal() && !kDistrict.pillaged) {
            GameCore::Map::Instance * pkEditMap = Context::Globals::EditMap();
            GameCore::Map::Plot::Instance * pkCanalPlot =
                pkEditMap->EditPlot(pkNewDistrict->GetLocation());
            if (pkCanalPlot->IsWater()) {
                pkCanalPlot->EditCityAttributes().SetDomainValid(
                    GameCore::DomainMask::DOMAIN_MASK_SEA, true);
            }
            GameCore::Rules::Cities::Get().MarkAdjacentCitiesNavigable(pkCanalPlot);
        }
    }

    GameCore::Reporting::Event::BeginBlock(0xe05ec908);
    GameCore::City::Buildings & kNewCityBuildings = pkNewCity->EditBuildings();
    kNewCityBuildings.CopyBuildings(std::move(kTempBuildings));
    for (GameCore::GreatWorkListIndex iGreatWorkIndex : aMovedGreatWorks)
        kNewCityBuildings.RemoveGreatWork(iGreatWorkIndex);

    const auto & kBuildingDefinitions = GameCore::Definitions::GetBuildingDefinitions();
    for (const auto * pkBuilding : kBuildingDefinitions) {
        const GameCore::BuildingTypes eBuilding =
            static_cast<GameCore::BuildingTypes>(pkBuilding->GetCollectionIndex());
        if ((pkBuilding->GetPrereqDistrictReference() &&
             pkBuilding->GetPrereqDistrictReference()->IsCaptureRemovesDistrict()) ||
            pkBuilding->IsCapital()) {
            kNewCityBuildings.SetBuildingLocation(eBuilding, -1);
            continue;
        }
        if (!kNewCityBuildings.HasBuilding(eBuilding) || pkBuilding->IsIsWonder()) continue;
        const GameCore::BuildingTypes eGenericBuilding =
            GameCore::Rules::Buildings::Get().GetGenericEquivalent(eBuilding);
        const GameCore::BuildingTypes eThisCivsBuilding =
            kNewOwner.GetCities().GetBuildBuilding(eGenericBuilding);
        bool bNewBuildingValid = true;
        if (pkBuilding->GetPrereqDistrictReference()) {
            bNewBuildingValid = pkNewCity->GetDistricts().HasDistrict(
                static_cast<GameCore::DistrictTypes>(
                    pkBuilding->GetPrereqDistrictReference()->GetCollectionIndex()), true, true);
        }
        if (eThisCivsBuilding == eBuilding) continue;
        if (bNewBuildingValid) {
            const auto * pkReplacement = kBuildingDefinitions.Find(static_cast<uint>(eThisCivsBuilding));
            const int iPlotIndex = kNewCityBuildings.GetBuildingLocation(eBuilding);
            if (pkReplacement) kNewCityBuildings.SetBuildingLocation(eThisCivsBuilding, iPlotIndex);
            kNewCityBuildings.SetBuildingLocation(eBuilding, -1);
            if (pkReplacement)
                kNewCityBuildings.SetEraCreated(eThisCivsBuilding, kNewCityBuildings.GetEraCreated(eBuilding));
            kNewCityBuildings.SetEraCreated(eBuilding, static_cast<GameCore::EraTypes>(-1));
            for (auto & kBuildingWorks : kGreatWorks) {
                if (kBuildingWorks.m_eBuilding != eBuilding) continue;
                for (auto & kWork : kBuildingWorks.m_kSlots) {
                    if (kWork.m_eGreatWorkIndex == static_cast<GameCore::GreatWorkListIndex>(-1)) continue;
                    kNewCityBuildings.RemoveGreatWork(kWork.m_eGreatWorkIndex);
                    kNewOwner.EditCulture().ReceiveGreatWork(kWork.m_eGreatWorkIndex);
                }
            }
        } else {
            kNewCityBuildings.SetBuildingLocation(eThisCivsBuilding, -1);
            kNewCityBuildings.SetBuildingLocation(eBuilding, -1);
        }
    }

    GameCore::Game::Instance & kGame = *GameCore::Context::Globals::GetGame();
    for (const auto * pkBuilding : GameCore::Definitions::GetBuildingDefinitions()) {
        const GameCore::BuildingTypes eBuilding =
            static_cast<GameCore::BuildingTypes>(pkBuilding->GetCollectionIndex());
        if (!kNewCityBuildings.HasBuilding(eBuilding)) continue;
        GameCore::Rules::Cities::Get().OnConstructionComplete(eBuilding, kLocation, pkNewCity, true);
        const int iBuildingLocation = kNewCityBuildings.GetBuildingLocation(eBuilding);
        kGame.GetSignals().OnBuildingConstructed.Dispatch(
            pkNewCity, eBuilding, iBuildingLocation, false);
        const GameCore::PlotCoord kBuildingLocation =
            kMap.GetPlotXY(kNewCityBuildings.GetBuildingLocation(eBuilding));
        if (kBuildingLocation.IsValid()) {
            const GameCore::Reporting::Event::Type kConstruction(0x07c83dae);
            GameCore::Reporting::Event::Send(
                kConstruction, kBuildingLocation, static_cast<int>(eBuilding), 0);
            const GameCore::Reporting::Event::Type kBuilt(0xe66012a7, 0x79f8c073);
            GameCore::Reporting::Event::Send(kBuilt, pkNewCity->GetComponentID(), kBuildingLocation,
                                             static_cast<int>(eBuilding), 100);
            const auto eVisibility = GameCore::Context::Globals::GetLocalPlayerVisibility().
                GetRevealedState(kBuildingLocation);
            if (eVisibility != static_cast<GameCore::RevealedState>(0)) {
                const GameCore::Reporting::Event::Type kRevealed(0x037a1bee, static_cast<uint>(eBuilding));
                GameCore::Reporting::Event::Send(
                    kRevealed, kBuildingLocation, static_cast<int>(eVisibility));
            }
        }
        if (kNewCityBuildings.IsPillaged(eBuilding))
            kNewCityBuildings.SetPillaged(eBuilding, true, true,
                                          static_cast<GameCore::PlayerTypes>(-1));
        if (pkBuilding->IsIsWonder()) {
            GameCore::Map::Plot::Instance * pkWonderPlot = kMap.EditPlot(kBuildingLocation);
            kMap.GetImprovementBuilder().SetWonderType(pkWonderPlot, eBuilding,
                                                       static_cast<GameCore::PlayerTypes>(-1));
        }
    }

    const int iNewPopulation = eTransferType == GameCore::CityTransferTypes::BY_COMBAT
        ? kNewOwner.GetCities().CityPopulationAfterConquest(oldPopulation) : oldPopulation;
    pkNewCity->ChangePopulation(iNewPopulation - pkNewCity->GetPopulation());
    pkNewCity->EditCulturalIdentity().DoCityTransferred(
        kIdentitiesBeforeTransfer, ePrevOwner, eTransferType, oldLoyalty);

    for (const ImprovementEntry & kImprovement : kImprovementList) {
        GameCore::Map::Plot::Instance * pkImprovementPlot = kMap.EditPlot(kImprovement.location);
        if (!kMap.GetImprovementBuilder().CanBuildImprovement(
                kImprovement.type, eNewOwner, static_cast<GameCore::UnitTypes>(-1), false)) continue;
        GameCore::ImprovementInitializationParameters kImprovementParams;
        kImprovementParams.m_eType = kImprovement.type;
        kImprovementParams.m_eBuilder = eNewOwner;
        kImprovementParams.m_bFromCityTransfer = true;
        kMap.GetImprovementBuilder().SetImprovementType(pkImprovementPlot, kImprovementParams);
        if (kImprovement.pillaged)
            kMap.GetImprovementBuilder().SetImprovementPillaged(
                pkImprovementPlot, true, static_cast<GameCore::PlayerTypes>(-1));
    }

    GameCore::City::Religion & kNewCityReligion = pkNewCity->EditReligion();
    kNewCityReligion = kTempReligion;
    kNewCityReligion.DoConquest(kTempReligion.GetMajorityReligion(), eNewOwner, pkNewCity);
    GameCore::Rules::Espionage::Get().DisplaceSpiesOnCityCapture(pkNewCity);
    if (pkNewCity->HasCityBuildAI()) pkNewCity->EditCityBuildAI().DoFoundCity();
    GameCore::Game::Economic::Manager::Edit().CalculateResourceMonopolies();
    if (eTransferType == GameCore::CityTransferTypes::BY_CULTURAL_IDENTITY) {
        const GameCore::Reporting::Event::Type kTransferred(0xcf61eb26);
        GameCore::Reporting::Event::Send(kTransferred, pkNewCity->GetComponentID(),
                                         static_cast<int>(kPreviousOwner.GetID()));
    }
    GameCore::Rules::Cities::Get().TransferCityProperties(kOldCityProps, pkNewCity);
    GameCore::Reporting::Event::EndBlock(0xe05ec908);
    const GameCore::Reporting::Event::Type kTransferEvent(0xe05ec908);
    const GameCore::Reporting::Value kCityValue(0x23739f42, pkNewCity->GetComponentID());
    const GameCore::Reporting::Value kPlayerValue(
        0x5150e7c3, static_cast<int>(kPreviousOwner.GetID()));
    const GameCore::Reporting::Value kTypeValue(0x2be74a24, static_cast<int>(eTransferType));
    GameCore::Reporting::Event::Send(kTransferEvent, kCityValue, kPlayerValue, kTypeValue);
    return pkNewCity;
}

// Linux XP2 RVA 0x28bbdf0
void Manager::FindandMovetoNewCapital(
    GameCore::PlayerTypes ePlayer, GameCore::City::GreatWorkBuildingArray & kGreatWorks,
    eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> & aMovedGreatWorks) {
    GameCore::Player::Instance & kPrevOwner = Context::Globals::GetPlayer(ePlayer);
    GameCore::Player::Cities & kPrevOwnerCities = kPrevOwner.EditCities();
    GameCore::City::Instance * pkNewCapital = nullptr;
    int iHighestPop = 0;
    auto it = kPrevOwnerCities.Begin();
    while (it != kPrevOwnerCities.End()) {
        const int iPopulation = it.operator->()->GetPopulation();
        if (iPopulation > iHighestPop && !it.operator->()->IsOccupied(false)) {
            iHighestPop = it.operator->()->GetPopulation();
            pkNewCapital = &*it;
        }
        ++it;
    }
    if (pkNewCapital) {
        pkNewCapital->SetAsCapital(true);
        if (pkNewCapital->IsCapital()) kPrevOwnerCities.AddPalace(pkNewCapital);
    }
    const GameCore::Definition::BuildingCollection & kBuildingDefinitions =
        GameCore::Definitions::GetBuildingDefinitions();
    for (auto & kBldgWorks : kGreatWorks) {
        const auto * pkBuilding = kBuildingDefinitions.At(static_cast<uint>(kBldgWorks.m_eBuilding));
        if (!pkBuilding->IsCapital()) continue;
        for (auto & kWork : kBldgWorks.m_kSlots) {
            if (kWork.m_eGreatWorkIndex == static_cast<GameCore::GreatWorkListIndex>(-1)) continue;
            if (pkNewCapital) pkNewCapital->EditBuildings().AddGreatWork(kWork.m_eGreatWorkIndex);
            aMovedGreatWorks.push_back(kWork.m_eGreatWorkIndex);
        }
    }
}

// Linux XP2 RVA 0x28bbff0
void Manager::MoveCapital(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkNewCapital) {
    GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(ePlayer);
    const GameCore::Definition::BuildingCollection & kBuildings =
        GameCore::Definitions::GetBuildingDefinitions();
    GameCore::BuildingTypes ePalaceBuilding = static_cast<GameCore::BuildingTypes>(-1);
    for (const auto & kBldg : kBuildings) {
        if (kBldg->IsCapital()) ePalaceBuilding = static_cast<GameCore::BuildingTypes>(kBldg->GetCollectionIndex());
    }
    GameCore::City::Instance * pkOldCapital = kPlayer.GetCities().GetCapitalCity();
    if (ePalaceBuilding == static_cast<GameCore::BuildingTypes>(-1) || !pkNewCapital || !pkOldCapital) return;

    GameCore::City::GreatWorkBuildingArray kGreatWorks(pkOldCapital->GetBuildings().GetGreatWorkBuildings());
    pkOldCapital->EditBuildings().RemoveBuilding(ePalaceBuilding);
    pkOldCapital->SetAsCapital(false);
    pkNewCapital->EditBuildings().SetBuildingLocation(ePalaceBuilding, pkNewCapital->GetLocation());

    const GameCore::Reporting::Event::Type kPalacePlaced(0x07c83dae);
    GameCore::Reporting::Event::Send(kPalacePlaced, pkNewCapital->GetLocation(), static_cast<int>(ePalaceBuilding));

    const GameCore::Definition::BuildingCollection & kBuildingDefinitions =
        GameCore::Definitions::GetBuildingDefinitions();
    for (auto & kBldgWorks : kGreatWorks) {
        const auto * pkBuilding = kBuildingDefinitions.At(static_cast<uint>(kBldgWorks.m_eBuilding));
        if (!pkBuilding->IsCapital()) continue;
        for (auto & kWork : kBldgWorks.m_kSlots) {
            const GameCore::GreatWorkListIndex iGreatWork = kWork.m_eGreatWorkIndex;
            if (iGreatWork == static_cast<GameCore::GreatWorkListIndex>(-1)) continue;
            pkOldCapital->EditBuildings().RemoveGreatWork(iGreatWork);
            pkNewCapital->EditBuildings().AddGreatWork(iGreatWork);
            const GameCore::Reporting::Event::Type kWorkMoved(0x9648f000);
            const GameCore::Player::CityID oldID = pkOldCapital->GetComponentID();
            const GameCore::Player::CityID newID = pkNewCapital->GetComponentID();
            GameCore::Reporting::Event::Send(kWorkMoved, oldID, newID, static_cast<int>(iGreatWork),
                                             static_cast<int>(ePalaceBuilding));
        }
    }

    for (const GameCore::PlayerTypes playerID : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
        if (playerID == ePlayer) continue;
        GameCore::Player::Governors & kGovernors = GameCore::Player::Governors::Edit(playerID);
        const GameCore::Governor::Instance * pkCityGovernor = kGovernors.GetAssignedGovernor(pkOldCapital);
        if (!pkCityGovernor) continue;
        GameCore::GovernorTypes eGovernor = pkCityGovernor->GetType();
        if (eGovernor == static_cast<GameCore::GovernorTypes>(-1)) continue;
        GameCore::Governor::Instance * pkGovernor = kGovernors.EditGovernor(eGovernor);
        if (pkGovernor) kGovernors.UnassignGovernor(pkGovernor, false, true);
    }

    if (auto * pkOriginalCapital = kPlayer.EditCities().EditOriginalCapitalCity())
        pkOriginalCapital->SetAsOriginalCapital(false);
    kPlayer.EditCities().SetHomeContinent(pkNewCapital->GetPlot()->GetContinentType());
    pkNewCapital->SetAsOriginalCapital(true);
}

// Linux XP2 RVA 0x28b9f30
void Manager::RemoveOnePerRiverDistrictFromCities(GameCore::DistrictTypes eDistrict,
                                                   GameCore::NamedRiverTypes eRiver,
                                                   const GameCore::Player::CityID & kDistrictCompleteCity) {
    GameCore::Map::River::Manager & kRiverManager = GameCore::Map::River::Manager::Edit();
    for (auto * pkPlayer : Context::Globals::GetPlayerManager().GetAlive()) {
        GameCore::Player::Cities & kCities = pkPlayer->EditCities();
        auto itrCity = kCities.Begin();
        while (itrCity != kCities.End()) {
            if (itrCity.operator->()->GetComponentID() != kDistrictCompleteCity) {
                GameCore::City::Districts & kCityDistricts = itrCity.operator->()->EditDistricts();
                auto itrDistrict = kCityDistricts.Begin();
                while (itrDistrict != kCityDistricts.End()) {
                    const GameCore::District::Instance * pkDistrict = kCityDistricts.GetDistrictByID(*itrDistrict);
                    if (pkDistrict->GetType() == eDistrict && !pkDistrict->IsComplete()) {
                        const int iDistrictPlotIndex = Context::Globals::GetMap()->GetPlotIndex(pkDistrict->GetLocation());
                        const GameCore::NamedRiverTypes eRiverInHex = kRiverManager.GetRiverForFloodplain(iDistrictPlotIndex);
                        if (eRiverInHex != static_cast<GameCore::NamedRiverTypes>(-1) && eRiverInHex == eRiver) {
                            itrCity.operator->()->EditDistricts().RemoveDistrict(eDistrict);
                            itrCity.operator->()->EditBuildQueue().RemoveDistrict(eDistrict);
                            break;
                        }
                    }
                    ++itrDistrict;
                }
            }
            ++itrCity;
        }
    }
}

// Linux XP2 RVA 0x28bc380
void Manager::Destroy(GameCore::City::Instance * pkCity, bool toStayCity) {
    if (!pkCity) return;
    auto & kPlayer = Context::Globals::EditPlayer(pkCity->GetOwner());
    kPlayer.EditCities().Destroy(pkCity, toStayCity);
}

// Linux XP2 RVA 0x28bc3c0
void Manager::Destroy(GameCore::District::Instance * pkDistrict, bool toStayCity) {
    if (!pkDistrict) return;
    auto & kPlayer = Context::Globals::GetPlayer(pkDistrict->GetOwner());
    GameCore::City::Instance * pkCity = pkDistrict->EditCity();
    if (pkDistrict->IsCityCenter()) {
        Manager::Destroy(pkCity, toStayCity);
        return;
    }
    if (pkCity) {
        pkDistrict->EditCity()->EditDistricts().RemoveDistrict(pkDistrict);
    } else {
        kPlayer.EditDistricts().Destroy(pkDistrict);
    }
}

// Linux XP2 RVA 0x28bc470
FAutoArchive * Manager::CreateCity(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData) {
    const GameCore::Player::ComponentID id(archiveHeader.GetID());
    auto & cities = Context::Globals::EditPlayer(id.GetPlayer()).EditCities();
    auto * city = cities.CreateAt(id.GetID());
    if (!city) return nullptr;
    city->GetAutoArchive().load(archiveData);
    city->PostAutoArchiveCreate();
    city->RestoreVisualState();
    return &city->GetAutoArchive();
}

// Linux XP2 RVA 0x28bc500
bool Manager::DestroyCity(FAutoArchiveHeader & destroyArchive) {
    const GameCore::Player::ComponentID id(destroyArchive.GetID());
    auto * city = CManager::EditCity(id);
    if (!city) return false;
    Manager::Destroy(city, true);
    return true;
}

// Linux XP2 RVA 0x28bc540
bool Manager::DestroyCityAndMoveCapital(GameCore::City::Instance * pkCity, bool toStayCity) {
    if (!pkCity) return false;
    const GameCore::PlayerTypes owner = pkCity->GetOwner();
    GameCore::City::GreatWorkBuildingArray greatWorks(pkCity->GetBuildings().GetGreatWorkBuildings());
    eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> movedGreatWorks;
    const bool isCapital = pkCity->IsCapital();
    Manager::Destroy(pkCity, toStayCity);
    if (isCapital) Manager::FindandMovetoNewCapital(owner, greatWorks, movedGreatWorks);
    return true;
}

// Linux XP2 RVA 0x28bc600
FAutoArchive * Manager::CreateDistrict(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData) {
    const Player::ComponentID id(archiveHeader.GetID());
    auto& districts = Context::Globals::EditPlayer(id.GetPlayer()).EditDistricts();
    auto* district = districts.CreateAt(id.GetID());
    if (!district) return nullptr;
    district->GetAutoArchive().load(archiveData);
    district->RestoreVisualState();
    return &district->GetAutoArchive();
}

// Linux XP2 RVA 0x28bc690
bool Manager::DestroyDistrict(FAutoArchiveHeader & destroyArchive) {
    const Player::ComponentID id(destroyArchive.GetID());
    auto& districts = Context::Globals::EditPlayer(id.GetPlayer()).EditDistricts();
    auto* district = CManager::EditDistrict(id);
    if (!district) return false;
    districts.Destroy(district);
    return true;
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x28ba220
uint Manager::GetNumOriginalAICities(bool neverHuman) {
    const auto& config = Configuration::Game::GetInstance();
    uint count = 0;
    for (const auto* player : Player::Manager::GetInstance().GetAlive()) {
        const auto& cities = player->GetCities().GetList();
        for (auto city = cities.begin(); city != cities.end(); ++city) {
            if (city->IsDelayedDeath()) continue;
            const auto original = city->GetOriginalOwner();
            if (original == PlayerTypes::NO_PLAYER) continue;
            const auto& owner = Context::Globals::GetPlayer(original);
            if (!owner.IsAI() || !owner.IsMajor()) continue;
            if (neverHuman) {
                const auto* name = config.GetPlayerConfiguration(uint(original)).GetNickName();
                if (name && *name) continue;
            }
            ++count;
        }
    }
    return count;
}

} // namespace GameCore::City
