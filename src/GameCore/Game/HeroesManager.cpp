#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "c6elems.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Definition/HeroClass.inl"
#include "GameCore/Player/HeroesAccess.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Context/Configuration.inl"
#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "String/Functions.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/HeroTrackingData.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/HeroClassProgression.hpp"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Heroes.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Hero.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "au/GameCore/Game/HeroesManager.cpp.h"

// XP2 looks up HeroClass definitions without an exception cleanup.
template GameCore::Definition::HeroClass* const& std::vector<GameCore::Definition::HeroClass*>::operator[](size_t) const;

namespace GameCore { extern YieldTypes YIELD_GOLD; }
namespace GameCore { extern YieldTypes YIELD_FAITH; }
namespace GameCore { extern GreatWorkObjectTypes GREATWORKOBJECT_HERO; }
namespace GameCore { extern GreatWorkSlotTypes GREATWORKSLOT_HERO; }

namespace GameCore::Game {





// Linux XP2 RVA 0x2656140
void HeroesManager::DoTurn() {
    eastl::vector<HeroTrackingData, eastl::allocator> vHeroData;
    eastl::vector<PlayerHeroesTrackingData, eastl::allocator> vPlayerData;
    const Player::Manager& kPlayerManager = Player::Manager::GetInstance();
    const auto& kHeroInfos = Definitions::GetHeroClassDefinitions();
    const auto& kMajorIDs = kPlayerManager.GetAliveMajorIDs();
    const int iGameTurn = GetParent()->GetCurrentGameTurn();

    for (const PlayerTypes ePlayer : kMajorIDs) {
        PlayerHeroesTrackingData kNewPlayerData;
        kNewPlayerData.ePlayer = ePlayer;
        vPlayerData.push_back(kNewPlayerData);
    }

    for (const auto* pkHeroInfo : kHeroInfos) {
        HeroClassTypes eHeroType = static_cast<HeroClassTypes>(
            pkHeroInfo->GetCollectionIndex());
        HeroTrackingData kNewHeroData;
        kNewHeroData.eClass = eHeroType;
        for (const PlayerTypes ePlayer : kMajorIDs) {
            const Player::Instance* pkPlayer = kPlayerManager.GetValidPlayer(ePlayer);
            if (!pkPlayer) continue;
            int iPlayerDiscoveries = 0;
            int iPlayerClaims = 0;
            int iPlayerRecalls = 0;
            if (pkPlayer->GetHeroes().IsHeroDiscovered(eHeroType)) {
                ++iPlayerDiscoveries;
                ++kNewHeroData.iNumDiscoveries;
                if (GetHeroClaimPlayer(eHeroType) == ePlayer) {
                    ++iPlayerClaims;
                    int iNumAppearances = pkPlayer->GetStats().GetNumUnitsConstructed(
                        UnitTypes(pkHeroInfo->GetUnitReference()->GetCollectionIndex()));
                    iPlayerRecalls = iNumAppearances - 1;
                    kNewHeroData.eClaimPlayer = ePlayer;
                    kNewHeroData.iNumAppearances = iNumAppearances;
                }
            }

            for (PlayerHeroesTrackingData& kPlayerTrackingData : vPlayerData) {
                if (kPlayerTrackingData.ePlayer != ePlayer)
                    continue;
                kPlayerTrackingData.iNumDiscovered += iPlayerDiscoveries;
                kPlayerTrackingData.iNumClaimed += iPlayerClaims;
                kPlayerTrackingData.iNumRecalled += iPlayerRecalls;
                break;
            }
        }
        vHeroData.push_back(kNewHeroData);
    }

    // XP2 uses each completed log line as the format. Localized hero names and
    // discovery strings must contain no unescaped format directives.
    Interfaces::ILogFile1* pPlayerLog = Context::Globals::GetLogging()->GetLogFile(0x5ed607b8u);
    if (pPlayerLog) {
        for (const PlayerHeroesTrackingData kPlayerData : vPlayerData) {
            const Player::Instance* pkPlayer = kPlayerManager.GetValidPlayer(kPlayerData.ePlayer);
            String::Basic sControlString(pkPlayer->IsAI() ? "AI" : "Human");
            String::Basic sDiscoveryOrderString = pkPlayer->GetHeroes().DiscoveryOrderToString();
            String::Basic sLogString("");
            sLogString.Format("%i, %i, %s, %i, %i, %i, %s", iGameTurn,
                static_cast<int>(kPlayerData.ePlayer), sControlString.c_str(),
                kPlayerData.iNumDiscovered, kPlayerData.iNumClaimed,
                kPlayerData.iNumRecalled, sDiscoveryOrderString.c_str());
            pPlayerLog->MessageV(sLogString.c_str());
        }
    }

    Interfaces::ILogFile1* pHeroLog = Context::Globals::GetLogging()->GetLogFile(0x3eb5a126u);
    if (pHeroLog) {
        for (const HeroTrackingData kHeroData : vHeroData) {
            const auto* pkHeroInfo = kHeroInfos.At(static_cast<uint>(kHeroData.eClass));
            const char* strName = pkHeroInfo ? pkHeroInfo->GetName() : "None";
            String::Basic sLogString("");
            sLogString.Format("%i, %s, %i, %i", iGameTurn, Localization::Lookup(strName).toUTF8(),
                kHeroData.iNumDiscoveries, kHeroData.iNumAppearances);
            pHeroLog->MessageV(sLogString.c_str());
        }
    }
}































// Linux XP2 RVA 0x26567c0
void HeroesManager::OnUnitInitialized(Unit::Instance* pkUnit, const City::Instance* pkCity) {
    if (!pkUnit)
        return;
    const auto& kHero = pkUnit->GetHero();
    if (!kHero.IsHero())
        return;
    const auto* pkHeroInfo = pkUnit->GetHero().GetClassDefinition();
    if (!pkHeroInfo)
        return;

    HeroClassTypes eHeroClass = static_cast<HeroClassTypes>(
        pkHeroInfo->GetCollectionIndex());

    Player::Instance& kPlayer = Context::Globals::EditPlayer(pkUnit->GetOwner());
    if (!kPlayer.IsMajor() || !pkCity)
        return;
    const UnitTypes eUnitType = pkUnit->GetType();
    if (eUnitType == UnitTypes(-1))
        return;

    pkUnit->EditHero().SetOriginCityID(pkCity->GetComponentID());
    if (pkCity->GetGold().IsUnitFaithPurchaseEnabled(eUnitType)) {
        auto* pkEditCity = City::CManager::EditCity(pkCity->GetComponentID());
        pkEditCity->EditGold().SetUnitFaithPurchaseEnabled(eUnitType, false);
    }

    EraTypes eCurrentEra = kPlayer.GetHeroes().GetCurrentEra();
    const auto& kEras = Definitions::GetEraDefinitions();
    const auto* pkCurrentEra = kEras.At(static_cast<uint>(eCurrentEra));
    if (pkCurrentEra) {
        for (const auto* pkProgression : Definitions::GetHeroClassProgressionDefinitions()) {
            if (!pkProgression) continue;
            if (pkProgression->GetHeroClassTypeHash() != pkHeroInfo->GetTypeHash())
                continue;
            const auto* pkProgressionEra = kEras.Find(pkProgression->GetEraTypeHash());
            if (pkProgressionEra &&
                pkProgressionEra->GetChronologyIndex() == pkCurrentEra->GetChronologyIndex()) {
                ApplyHeroClassProgression(pkUnit, *pkProgression);
                break;
            }
        }
    }

    int iCurrentLifespan = static_cast<int>(pkUnit->GetDynamicProperties().GetVariant(0xb16c65f9u));
    if (iCurrentLifespan > 0) {
        const int iLifespanModifier = kPlayer.GetHeroes().GetHeroTotalLifespanMod(eHeroClass);
        if (iLifespanModifier > 0) {
            const FixedPoint xNewLifespan = FixedPoint(iCurrentLifespan).ScaleByPercentage(
                FixedPoint(100 + iLifespanModifier), nullptr);
            iCurrentLifespan = xNewLifespan.Round();
            pkUnit->EditDynamicProperties().SetVariant(0xb16c65f9u, iCurrentLifespan);
        }
    }

    int iNumAppearances = kPlayer.GetStats().GetNumUnitsConstructed(eUnitType);
    if (iNumAppearances > 0)
        kPlayer.EditHeroes().SetHeroLastAppearanceEra(eHeroClass, eCurrentEra);
    SendHeroClaimedByPlayerNotifications(kPlayer, *pkHeroInfo, pkUnit->GetLocation());

    String::Basic strLogString("");
    strLogString.Format("Created, appearance %i", iNumAppearances);
    LogEvent(eHeroClass, kPlayer.GetID(), String::Basic(strLogString.c_str()));
    auto& kGameSignals = Context::Globals::GetGame()->GetSignals();
    kGameSignals.OnHeroCreated.Dispatch(pkUnit, eHeroClass);
    Reporting::Event::Send(0x9b294d70u, pkUnit->GetComponentID(),
                           static_cast<int>(eHeroClass));
}



// Linux XP2 RVA 0x2658ed0
bool HeroesManager::CreateHero(const PlayerTypes eRecipient, const HeroClassTypes eHeroClass,
                               const PlotCoord& kLocation,
                               const BuildingTypes eAtBuildingType) {
    if (!IsAllowedToUse(eRecipient))
        return false;
    if (eRecipient == PlayerTypes(-1))
        return false;
    const auto* pGame = GetParent();
    if (!pGame)
        return false;
    Player::Instance& kRecipient = Context::Globals::GetPlayer(eRecipient);
    const auto* const pkHeroInfo = Definitions::GetHeroClassDefinitions().At(
        static_cast<uint>(eHeroClass));
    if (!pkHeroInfo)
        return false;
    const auto* const pkUnitInfo = pkHeroInfo->GetUnitReference();
    if (!pkUnitInfo)
        return false;
    const Map::Instance* pkMap = Context::Globals::GetMap();
    if (!pkMap)
        return false;
    const Map::Plot::Instance* pkStartPlot = pkMap->GetPlot(kLocation);
    if (!pkStartPlot)
        return false;
    Player::CityID kPlotCityID = pkStartPlot->GetCityAttributes().GetOwningCity();
    if (!kPlotCityID.IsValid())
        return false;
    City::Instance* pkCreatingCity = City::CManager::EditCity(kPlotCityID);
    SetHeroClaimPlayer(eHeroClass, eRecipient);
    if (pkCreatingCity) {
        pkCreatingCity->EditDynamicProperties().SetVariant(0x64a77ab9u,
            static_cast<int>(eHeroClass));
        const BuildingTypes eBuildingType = kRecipient.GetCities().GetBuildBuilding(
            eAtBuildingType);
        if (eBuildingType != BuildingTypes(-1)) {
            pkCreatingCity->EditBuildings().ChangeExtraGreatWorkSlots(
                eBuildingType, GREATWORKSLOT_HERO, 2);
            const auto* const pkBuildingInfo = Definitions::GetBuildingDefinitions().At(
                static_cast<uint>(eBuildingType));
            if (pkBuildingInfo) {
                Localization::String szBuildingName = Localization::Lookup(
                    "LOC_BUILDING_NAME_FOR_HERO");
                szBuildingName << pkBuildingInfo->GetName();
                szBuildingName << pkHeroInfo->GetName();
                pkCreatingCity->EditBuildings().SetBuildingNameOverride(
                    eBuildingType, Localization::String(szBuildingName));
            }
        }
    }
    UnitTypes eUnitType = static_cast<UnitTypes>(pkUnitInfo->GetCollectionIndex());
    Unit::Instance* pkHeroUnit = City::Manager::CreateUnit(pkCreatingCity, eUnitType,
        kLocation, MilitaryFormationTypes(0), false);
    if (!pkHeroUnit)
        return false;

    ProjectTypes eHeroCreationProject = ProjectTypes(-1);
    const auto* const pkCreationProjectInfo = Definitions::GetProjectDefinitions().Find(
        pkHeroInfo->GetCreationProjectTypeHash());
    if (pkCreationProjectInfo)
        eHeroCreationProject = ProjectTypes(pkCreationProjectInfo->GetCollectionIndex());
    Player::Manager& kPlayerManager = Player::Manager::EditInstance();
    for (const PlayerTypes ePlayer : kPlayerManager.GetAliveMajorIDs()) {
        Player::Instance* pkPlayer = kPlayerManager.EditValidPlayer(ePlayer);
        if (!pkPlayer)
            continue;
        pkPlayer->EditHeroes().RebuildHeroDiscoveryOrder();
        if (eHeroCreationProject != ProjectTypes(-1)) {
            for (const City::Instance& kCity : pkPlayer->GetCities()) {
                if (kCity.GetBuildQueue().HasProductionProgress(eHeroCreationProject)) {
                    City::Instance* pkEditCity = City::CManager::EditCity(kCity.GetComponentID());
                    FixedPoint xSalvagePercent(
                        Context::Globals::GetParameters()->HERO_LOST_CLAIM_SALVAGE_PERCENT());
                    FixedPoint xProjectProgress(
                        pkEditCity->GetBuildQueue().GetProgress(eHeroCreationProject));
                    FixedPoint xProductionSalvage =
                        xProjectProgress * xSalvagePercent / FixedPoint(100);
                    pkEditCity->EditBuildQueue().RemoveProject(eHeroCreationProject);
                    if (ePlayer != eRecipient && xProductionSalvage > FixedPoint(0)) {
                        pkEditCity->EditBuildQueue().AddSalvageProgress(xProductionSalvage);
                        Localization::String szMessage;
                        Localization::String szSummary;
                        szMessage = Localization::Lookup(
                            "LOC_NOTIFICATION_HERO_CLAIM_FAILED_MESSAGE");
                        szSummary = Localization::Lookup(
                            "LOC_NOTIFICATION_HERO_CLAIM_FAILED_SUMMARY");
                        szSummary << pkHeroInfo->GetName();
                        szSummary << xProductionSalvage.AsInt();
                        szSummary << pkEditCity->GetName();
                        Reporting::Notification::Send(pkPlayer->GetID(),
                            0x78f4c1d1u, pkEditCity->GetLocation(),
                            szMessage, szSummary);
                    }
                }
            }
            pkPlayer->RemoveSpecialAllowedProject(eHeroCreationProject);
        }
    }
    return true;
}

// Linux XP2 RVA 0x2657370
void HeroesManager::OnArtifactExtracted(Unit::Instance* pkUnit, Map::Plot::Instance*,
                                        const GreatWorkTypes eGreatWork) {
    const auto* const pkGreatWorkInfo = Definitions::GetGreatWorkDefinitions().At(
        static_cast<uint>(eGreatWork));
    if (!pkGreatWorkInfo)
        return;
    GreatWorkObjectTypes eObjectType = static_cast<GreatWorkObjectTypes>(
        pkGreatWorkInfo->GetGreatWorkObjectReference()->GetCollectionIndex());
    if (eObjectType != static_cast<GreatWorkObjectTypes>(GREATWORKOBJECT_HERO))
        return;

    HeroClassTypes eHeroClass = static_cast<HeroClassTypes>(-1);
    for (auto* const pkHeroInfo : Definitions::GetHeroClassDefinitions()) {
        if (pkHeroInfo->GetArtifactGreatWorkTypeHash() == pkGreatWorkInfo->GetTypeHash()) {
            eHeroClass = static_cast<HeroClassTypes>(pkHeroInfo->GetCollectionIndex());
            break;
        }
    }

    String::Basic strLogString("");
    if (eHeroClass != HeroClassTypes(-1)) {
        strLogString.Format("Artifact extracted: %s", Localization::Lookup(pkGreatWorkInfo->GetName()).toUTF8());
    } else {
        strLogString.Format("Unknown Hero artifact extracted: %s", Localization::Lookup(pkGreatWorkInfo->GetName()).toUTF8());
    }
    LogEvent(eHeroClass, pkUnit->GetOwner(), String::Basic(strLogString.c_str()));
}



// Linux XP2 RVA 0x26594f0
bool HeroesManager::TryPlaceHeroEpic(const Unit::Hero& kHero,
                                     const GreatWorkListIndex iGreatWorkIndex) {
    const Unit::Instance* const pkUnit = kHero.GetUnit();
    if (!pkUnit)
        return false;
    PlayerTypes eOwner = pkUnit->GetOwner();
    Player::CityID kOriginCityID = kHero.GetOriginCityID();
    const Map::Instance& kMap = Map::Get();
    City::Instance* pkIdealCity = nullptr;
    int iNearestDistance = 0x7fffffff;
    BuildingTypes eBuildingType = static_cast<BuildingTypes>(-1);
    int iFreeSlot = 0;
    Player::Instance& kPlayer = Context::Globals::EditPlayer(eOwner);
    for (City::Instance& kCity : kPlayer.EditCities()) {
        if (kCity.GetBuildings().CanAddGreatWork(iGreatWorkIndex, &eBuildingType)) {
            const int iCandidateSlot =
                kCity.GetBuildings().GetFreeSlotOfType(eBuildingType, GREATWORKSLOT_HERO);
            if (iCandidateSlot >= 0) {
                if (kCity.GetID() == kOriginCityID.GetID()) {
                    pkIdealCity = &kCity;
                    iFreeSlot = iCandidateSlot;
                    break;
                }
                int iDistance = kMap.GetPlotDistance(kCity.GetLocation(), pkUnit->GetLocation());
                if (!pkIdealCity || iDistance < iNearestDistance) {
                    pkIdealCity = &kCity;
                    iFreeSlot = iCandidateSlot;
                    iNearestDistance = iDistance;
                }
            }
        }
    }
    if (pkIdealCity) {
        pkIdealCity->EditBuildings().AddGreatWorkToSlot(iGreatWorkIndex, eBuildingType, iFreeSlot);
        Player::UnitID kNoID(eOwner, 0xffffffffu);
        Reporting::Event::Send(0x1a71e9f0u,
            kNoID, pkIdealCity->GetLocation(),
            static_cast<int>(eBuildingType), static_cast<int>(iGreatWorkIndex));
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2659750
bool HeroesManager::TryAddHeroArtifactToBuilding(Unit::Instance* pkUnit) {
    Player::Instance& kPlayer = Context::Globals::EditPlayer(pkUnit->GetOwner());
    GreatWorkListIndex iGreatWorkIndex = pkUnit->GetArchaeology().GetGreatWorkIndex();
    const IDType kHomeCityID = pkUnit->GetArchaeology().GetHomeCityID();
    const Map::Instance& kMap = Map::Get();
    City::Instance* pkIdealCity = nullptr;
    int iNearestDistance = 0x7fffffff;
    BuildingTypes eBuildingType = static_cast<BuildingTypes>(-1);
    int iFreeSlot = 0;
    for (City::Instance& kCity : kPlayer.EditCities()) {
        if (kCity.GetBuildings().CanAddGreatWork(iGreatWorkIndex, &eBuildingType)) {
            int iSlot = kCity.GetBuildings().GetFreeSlotOfType(eBuildingType, GREATWORKSLOT_HERO);
            if (iSlot >= 0) {
                if (kCity.GetID() == kHomeCityID) {
                    pkIdealCity = &kCity;
                    iFreeSlot = iSlot;
                    break;
                } else {
                    int iDistance = kMap.GetPlotDistance(kCity.GetLocation(), pkUnit->GetLocation());
                    if (!pkIdealCity || iDistance < iNearestDistance) {
                        pkIdealCity = &kCity;
                        iNearestDistance = iDistance;
                        iFreeSlot = iSlot;
                    }
                }
            }
        }
    }
    if (!pkIdealCity)
        return false;
    pkIdealCity->EditBuildings().AddGreatWorkToSlot(iGreatWorkIndex, eBuildingType, iFreeSlot);
    Reporting::Event::Send(0x1a71e9f0u, pkUnit->GetComponentID(),
        pkIdealCity->GetLocation(), static_cast<int>(eBuildingType),
        static_cast<int>(iGreatWorkIndex));
    return true;
}



// Linux XP2 RVA 0x2657840
void HeroesManager::OnCheckNewFaithPurchases(const PlayerTypes ePlayer,
                                              const FixedPoint xNewFaithTotal,
                                              const FixedPoint xOldFaithTotal) {
    if (ePlayer == PlayerTypes(-1) || !IsAllowedToUse(ePlayer))
        return;
    Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
    const auto& kHeroInfos = Definitions::GetHeroClassDefinitions();
    for (const City::Instance& kCity : kPlayer.GetCities()) {
        const auto* pkHeroClaimedProperty =
            kCity.GetDynamicProperties().FindVariant(0x64a77ab9u);
        if (!pkHeroClaimedProperty)
            continue;
        const int iHeroClass = static_cast<int>(*pkHeroClaimedProperty);
        if (iHeroClass == -1)
            continue;
        const auto* pkHeroInfo = kHeroInfos.At(static_cast<uint>(iHeroClass));
        if (!pkHeroInfo)
            continue;
        const auto* pkHeroUnitInfo = pkHeroInfo->GetUnitReference();
        if (!pkHeroUnitInfo)
            continue;
        const UnitTypes eHeroUnitType = static_cast<UnitTypes>(
            pkHeroUnitInfo->GetCollectionIndex());
        if (!kCity.GetBuildQueue().CanTrain(eHeroUnitType, false, nullptr,
                MilitaryFormationTypes(0), false, false))
            continue;
        const FixedPoint xFaithCost(kCity.GetGold().GetUnitPurchaseCost(
            YIELD_FAITH, eHeroUnitType, MilitaryFormationTypes(0)));
        if (xFaithCost > xOldFaithTotal && xFaithCost <= xNewFaithTotal)
            SendCanFaithPurchaseHeroNotification(kCity, *pkHeroInfo);
    }
}

// Linux XP2 RVA 0x2657c60
void HeroesManager::SendHeroClaimedByPlayerNotifications(
    const Player::Instance& kClaimingPlayer, const Definition::HeroClass& kHeroInfo,
    const PlotCoord& kLocation) const {
    Localization::String szMessage;
    Localization::String szSummary;
    szMessage = Localization::Lookup("LOC_NOTIFICATION_HERO_CLAIMED_OTHER_MESSAGE");
    for (Player::Instance* pkOtherPlayer : Player::Manager::GetInstance().GetAlive()) {
        if (!pkOtherPlayer->IsHuman() || pkOtherPlayer->GetID() == kClaimingPlayer.GetID())
            continue;
        const HeroClassTypes eHeroClass = HeroClassTypes(kHeroInfo.GetCollectionIndex());
        if (!pkOtherPlayer->GetHeroes().IsHeroDiscovered(eHeroClass))
            continue;

        if (pkOtherPlayer->GetDiplomacy().HasMet(kClaimingPlayer.GetID())) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_HERO_CLAIMED_OTHER_SUMMARY");
            szSummary << Context::Globals::GetConfiguration()
                ->GetPlayerConfiguration(static_cast<uint>(kClaimingPlayer.GetID())).GetPlayerName();
            szSummary << kHeroInfo.GetName();
        } else {
            szSummary = Localization::Lookup(
                "LOC_NOTIFICATION_HERO_CLAIMED_OTHER_UNMET_SUMMARY");
            szSummary << kHeroInfo.GetName();
        }

        if (pkOtherPlayer->GetVisibility().IsVisible(kLocation)) {
            Reporting::Notification::Send(pkOtherPlayer->GetID(),
                0x7ac5d0d8u, kLocation, szMessage, szSummary);
        } else {
            Data::TypedVariantVectorMap kDummyValues;
            Reporting::Notification::Send(pkOtherPlayer->GetID(),
                0x7ac5d0d8u, szMessage, szSummary, kDummyValues);
        }
    }
}

// Linux XP2 RVA 0x2658210
void HeroesManager::SendHeroExpiredNotifications(const Unit::Instance& kHeroUnit,
                                                 const PlotCoord& kLocation,
                                                 const bool bKilled) const {
    Localization::String szMessage;
    Localization::String szSummary;
    uint uiNotificationType;
    if (bKilled) {
        szMessage = Localization::Lookup("LOC_NOTIFICATION_HERO_KILLED_OTHER_MESSAGE");
        szSummary = Localization::Lookup("LOC_NOTIFICATION_HERO_KILLED_OTHER_SUMMARY");
        uiNotificationType = 0xccbd79eeu;
    } else {
        szMessage = Localization::Lookup("LOC_NOTIFICATION_HERO_EXPIRED_OTHER_MESSAGE");
        szSummary = Localization::Lookup("LOC_NOTIFICATION_HERO_EXPIRED_OTHER_SUMMARY");
        uiNotificationType = 0x8f25ce4du;
    }

    const auto* const pkHeroInfo = kHeroUnit.GetHero().GetClassDefinition();
    if (!pkHeroInfo)
        return;
    szSummary << pkHeroInfo->GetName();
    for (Player::Instance* pkOtherPlayer : Player::Manager::GetInstance().GetAlive()) {
        if (!pkOtherPlayer->IsHuman() || pkOtherPlayer->GetID() == kHeroUnit.GetOwner())
            continue;
        const HeroClassTypes eHeroClass = HeroClassTypes(pkHeroInfo->GetCollectionIndex());
        if (!pkOtherPlayer->GetHeroes().IsHeroDiscovered(eHeroClass))
            continue;
        if (pkOtherPlayer->GetVisibility().IsVisible(kLocation)) {
            Reporting::Notification::Send(pkOtherPlayer->GetID(),
                Reporting::Notification::Type(uiNotificationType), kLocation, szMessage, szSummary);
        } else {
            Data::TypedVariantVectorMap kDummyValues;
            Reporting::Notification::Send(pkOtherPlayer->GetID(),
                Reporting::Notification::Type(uiNotificationType), szMessage, szSummary, kDummyValues);
        }
    }
}



























// Linux XP2 RVA 0x2658840
void HeroesManager::SendCanFaithPurchaseHeroNotification(const City::Instance& kCity,
                                                        const Definition::HeroClass& kHeroInfo) const {
    Localization::String szMessage =
        Localization::Lookup("LOC_NOTIFICATION_HERO_CAN_PURCHASE_WITH_FAITH_MESSAGE");
    Localization::String szSummary =
        Localization::Lookup("LOC_NOTIFICATION_HERO_CAN_PURCHASE_WITH_FAITH_SUMMARY");
    szSummary << kHeroInfo.GetName();
    szSummary << kCity.GetName();
    Reporting::Notification::Send(kCity.GetOwner(), 0xd705417au,
                                  kCity.GetLocation(), szMessage, szSummary);
}

// Linux XP2 RVA 0x2657600
void HeroesManager::OnUnitFindWonder(const Unit::Instance* pkViewingUnit, FeatureTypes, PlotCoord) {
    if (!pkViewingUnit || !pkViewingUnit->IsHero())
        return;
    const int iGoldOnFindWonder = static_cast<int>(
        pkViewingUnit->GetDynamicProperties().GetVariant(0x78610348u));
    if (iGoldOnFindWonder <= 0)
        return;
    Player::Instance& kPlayer = Context::Globals::EditPlayer(pkViewingUnit->GetOwner());
    kPlayer.GrantYield(YIELD_GOLD, FixedPointT<8>(iGoldOnFindWonder));
    Localization::String szString = Localization::Lookup("LOC_WORLD_GOLD_INCREASE_FLOATER");
    szString << iGoldOnFindWonder;
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x45b517d6u, 0),
                                     pkViewingUnit->GetComponentID(), pkViewingUnit->GetLocation(),
                                     szString);
}

// Linux XP2 RVA 0x2657720
void HeroesManager::OnUnitFindNewContinent(const Unit::Instance* pkViewingUnit, ContinentTypes) {
    if (!pkViewingUnit || !pkViewingUnit->IsHero())
        return;
    const int iGoldOnFindNewContinent = static_cast<int>(
        pkViewingUnit->GetDynamicProperties().GetVariant(0x3f3a5b90u));
    if (iGoldOnFindNewContinent <= 0)
        return;
    Player::Instance& kPlayer = Context::Globals::EditPlayer(pkViewingUnit->GetOwner());
    kPlayer.GrantYield(YIELD_GOLD, FixedPointT<8>(iGoldOnFindNewContinent));
    Localization::String szString = Localization::Lookup("LOC_WORLD_GOLD_INCREASE_FLOATER");
    szString << iGoldOnFindNewContinent;
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x45b517d6u, 0),
                                     pkViewingUnit->GetComponentID(), pkViewingUnit->GetLocation(),
                                     szString);
}













// Linux XP2 RVA 0x2654c90
HeroesManager::HeroesManager()
    : GameCore::Game::Component::IInstance(),
      m_syncArchive(*this, AutoVariableString("Game::HeroesManager"), AutoVariable::GetSyncManager()),
      m_abHeroClaimPlayers(AutoVariableString("m_abHeroClaimPlayers"), m_syncArchive),
      m_abValidHeroClasses(AutoVariableString("m_abValidHeroClasses"), m_syncArchive),
      m_iLowLifespanThreshold(10),
      m_uiGoodyHutImprovementHash(Utilities::MakeHash("IMPROVEMENT_GOODY_HUT")) {}








uint HeroesManager::ms_uiComponentIndex = ~0u;
uint HeroesManager::ms_uiComponentID = 0;



// Linux XP2 RVA 0x2655360
void HeroesManager::SubscribeToSignals() {
    if (!GetParent() || !IsActive())
        return;
    auto& kSignals = EditParent()->GetSignals();
    m_kOnGameStarted = kSignals.OnGameStarted.Subscribe(
        Message::Slot(this, &HeroesManager::OnGameStarted));
    m_kOnUnitInitialized = kSignals.OnUnitInitialized.Subscribe(
        Message::Slot(this, &HeroesManager::OnUnitInitialized));
    m_kOnUnitDestroyed = kSignals.OnUnitDestroyed.Subscribe(
        Message::Slot(this, &HeroesManager::OnUnitDestroyed));
    m_kOnUnitTriggerGoodyHutHandle = kSignals.OnUnitTriggerGoodyHut.Subscribe(
        Message::Slot(this, &HeroesManager::OnUnitTriggerGoodyHut));
    m_kOnUnitPropertyChanged = kSignals.OnUnitPropertyChanged.Subscribe(
        Message::Slot(this, &HeroesManager::OnUnitPropertyChanged));
    m_kOnEncounterUnit = kSignals.OnEncounterUnit.Subscribe(
        Message::Slot(this, &HeroesManager::OnEncounterUnit));
    m_kOnPlayerGaveInfluenceTokenHandle = kSignals.OnPlayerGaveInfluenceToken.Subscribe(
        [this](Player::Instance* pkPlayer, Player::Instance* pkRecipient, int iTokensGiven,
               PlayerTypes, bool) {
            OnPlayerGaveInfluenceToken(pkPlayer, pkRecipient, iTokensGiven);
        });
    m_kOnCityConquered = kSignals.OnCityConquered.Subscribe(
        Message::Slot(this, &HeroesManager::OnCityConquered));
    m_kOnCombatOcurred = kSignals.OnCombatOccurred.Subscribe(
        Message::Slot(this, &HeroesManager::OnCombatOcurred));
    m_kOnPlayerChangedEra = kSignals.OnPlayerChangeEra.Subscribe(
        Message::Slot(this, &HeroesManager::OnPlayerChangedEra));
    m_kOnTechnologyResearched = kSignals.OnTechnologyResearched.Subscribe(
        Message::Slot(this, &HeroesManager::OnTechnologyResearched));
    m_kOnDistrictConstructed = kSignals.OnDistrictConstructed.Subscribe(
        Message::Slot(this, &HeroesManager::OnDistrictConstructed));
    m_kOnArtifactExtracted = kSignals.OnArtifactExtracted.Subscribe(
        Message::Slot(this, &HeroesManager::OnArtifactExtracted));
    m_kOnFindWonder = kSignals.OnFindWonder.Subscribe(
        Message::Slot(this, &HeroesManager::OnFindWonder));
    m_kOnFindNewContinent = kSignals.OnFindNewContinent.Subscribe(
        Message::Slot(this, &HeroesManager::OnFindNewContinent));
    m_kOnUnitFindWonder = kSignals.OnUnitFindWonder.Subscribe(
        Message::Slot(this, &HeroesManager::OnUnitFindWonder));
    m_kOnUnitFindNewContinent = kSignals.OnUnitFindNewContinent.Subscribe(
        Message::Slot(this, &HeroesManager::OnUnitFindNewContinent));
    m_kOnCheckNewFaithPurchases = kSignals.OnCheckNewFaithPurchases.Subscribe(
        Message::Slot(this, &HeroesManager::OnCheckNewFaithPurchases));
}













} // namespace GameCore::Game

#include "AutoVariableBodies.hpp"

namespace GameCore::Game {

}
