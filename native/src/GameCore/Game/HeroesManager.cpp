#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/ComponentID.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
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
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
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
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Hero.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/UnitID.hpp"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Game {

// Linux XP2 RVA 0x2655200
bool HeroesManager::IsActive() {
    return Capabilities::Manager::Get().HasCapability(0x82ef2304u);
}

// Linux XP2 RVA 0x2655280
void HeroesManager::Reset() {
    const int heroClassCount = static_cast<int>(Definitions::GetHeroClassDefinitions().GetCount());

    m_abHeroClaimPlayers.edit().clear();
    m_abHeroClaimPlayers.edit().resize(static_cast<uint>(heroClassCount), -1);

    m_abValidHeroClasses.edit().clear();
    m_abValidHeroClasses.edit().resize(static_cast<uint>(heroClassCount), true);

    int lowLifespanThreshold =
        Context::Globals::GetParameters()->HERO_NOTIFICATION_LOW_LIFESPAN_THRESHOLD();
    if (lowLifespanThreshold < 0)
        lowLifespanThreshold = 0;
    else
        lowLifespanThreshold =
            Context::Globals::GetParameters()->HERO_NOTIFICATION_LOW_LIFESPAN_THRESHOLD();
    m_iLowLifespanThreshold = lowLifespanThreshold;
    m_iLowLifespanThreshold = Rules::Economic::Get().AdjustForGameSpeed(
        m_iLowLifespanThreshold, GameSpeed_ScalingTypes(0x50b150fa));
}

// Linux XP2 RVA 0x2655ee0
void HeroesManager::RebuildValidHeroClasses() {
    const float cityStateCount = static_cast<float>(Player::Manager::Get().GetAliveMinorsCount());
    const float majorCount = static_cast<float>(Player::Manager::Get().GetAliveMajorsCount());
    const float cityStateRatio = cityStateCount / majorCount;
    const auto& heroClasses = Definitions::GetHeroClassDefinitions();
    for (const auto* heroClass : heroClasses) {
        const Data::TypedVariant* cityStateRatioProperty = heroClass->FindProperty(0xab9cc543u);
        const bool isValid = cityStateRatioProperty
            ? !(static_cast<float>(*cityStateRatioProperty) > cityStateRatio)
            : true;
        m_abValidHeroClasses.edit()[heroClass->GetCollectionIndex()] = isValid;
    }
}

// Linux XP2 RVA 0x2655ed0
void HeroesManager::InitializePostLoad() {
    RebuildValidHeroClasses();
    ValidatePlayerHeroDiscoveryOrders(false);
}

// Linux XP2 RVA 0x2655fc0
void HeroesManager::ValidatePlayerHeroDiscoveryOrders(const bool bForceRebuild) {
    Player::Manager& kPlayerManager = Player::Manager::EditInstance();
    for (const PlayerTypes ePlayer : kPlayerManager.GetAliveMajorIDs()) {
        Player::Instance* pkPlayer = kPlayerManager.EditValidPlayer(ePlayer);
        if (!pkPlayer)
            continue;
        if (!bForceRebuild && pkPlayer->GetHeroes().GetDiscoveryOrder().size() != 0)
            continue;
        pkPlayer->EditHeroes().RebuildHeroDiscoveryOrder();
    }
}

// Linux XP2 RVA 0x2655df0
void HeroesManager::UnsubscribeFromSignals() {
    m_kOnGameStarted.Unsubscribe();
    m_kOnUnitInitialized.Unsubscribe();
    m_kOnUnitDestroyed.Unsubscribe();
    m_kOnUnitTriggerGoodyHutHandle.Unsubscribe();
    m_kOnUnitPropertyChanged.Unsubscribe();
    m_kOnEncounterUnit.Unsubscribe();
    m_kOnPlayerGaveInfluenceTokenHandle.Unsubscribe();
    m_kOnCityConquered.Unsubscribe();
    m_kOnCombatOcurred.Unsubscribe();
    m_kOnPlayerChangedEra.Unsubscribe();
    m_kOnTechnologyResearched.Unsubscribe();
    m_kOnDistrictConstructed.Unsubscribe();
    m_kOnArtifactExtracted.Unsubscribe();
    m_kOnFindWonder.Unsubscribe();
    m_kOnFindNewContinent.Unsubscribe();
    m_kOnUnitFindWonder.Unsubscribe();
    m_kOnUnitFindNewContinent.Unsubscribe();
    m_kOnCheckNewFaithPurchases.Unsubscribe();
}

// Linux XP2 RVA 0x2656770
PlayerTypes HeroesManager::GetHeroClaimPlayer(const HeroClassTypes eHeroClassType) const {
    if (static_cast<int>(eHeroClassType) < 0)
        return PlayerTypes(-1);
    const auto& claimPlayers = m_abHeroClaimPlayers.get();
    if (static_cast<int>(claimPlayers.size()) <= static_cast<int>(eHeroClassType))
        return PlayerTypes(-1);
    return PlayerTypes(claimPlayers[static_cast<uint>(eHeroClassType)]);
}

// Linux XP2 RVA 0x26560b0
bool HeroesManager::IsAllowedToUse(const PlayerTypes ePlayer) const {
    if (!IsActive())
        return false;
    if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
        if (!Player::Manager::Get().IsHuman(ePlayer))
            return true;
        const int allowance = static_cast<int>(Capabilities::Manager::Get().GetAllowance(
            ePlayer, 0x82ef2304u));
        return allowance == 1 || allowance == 2;
    }
    if (Game::GetInstance().GetLocalPlayer() == PlayerTypes(-1))
        return true;
    return static_cast<int>(Capabilities::Manager::Get().GetAllowance(ePlayer, 0x82ef2304u)) == 1;
}

// Linux XP2 RVA 0x269edc0
bool HeroesManager::IsHeroClassValid(const HeroClassTypes eHeroClassType) const {
    return eHeroClassType != HeroClassTypes(-1) &&
        m_abValidHeroClasses.get()[static_cast<uint>(eHeroClassType)];
}

// Linux XP2 RVA 0x2658540
HeroClassTypes HeroesManager::GetUnitHeroClassType(const UnitTypes eUnitType) {
    if (eUnitType == UnitTypes(-1))
        return HeroClassTypes(-1);
    const auto& heroClasses = Definitions::GetHeroClassDefinitions();
    const auto begin = heroClasses.begin();
    const auto end = heroClasses.end();
    for (auto it = begin; it != end; ++it) {
        const auto* heroClass = *it;
        const auto* unit = heroClass->GetUnitReference();
        if (unit && unit->GetCollectionIndex() == static_cast<uint>(eUnitType))
            return HeroClassTypes(heroClass->GetCollectionIndex());
    }
    return HeroClassTypes(-1);
}

// Linux XP2 RVA 0x2658620
UnitTypes HeroesManager::GetHeroClassUnitType(const HeroClassTypes eHeroClass) {
    if (eHeroClass == HeroClassTypes(-1))
        return UnitTypes(-1);
    const auto* heroClass = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClass));
    return heroClass ? UnitTypes(heroClass->GetUnitReference()->GetCollectionIndex()) : UnitTypes(-1);
}

// Linux XP2 RVA 0x2659990
HeroClassTypes HeroesManager::GetProjectHeroClass(const ProjectTypes eProject) const {
    const auto* project = Definitions::GetProjectDefinitions().At(static_cast<uint>(eProject));
    if (!project)
        return HeroClassTypes(-1);
    for (const auto* heroClass : Definitions::GetHeroClassDefinitions()) {
        if (heroClass && heroClass->GetCreationProjectTypeHash() == project->GetTypeHash())
            return HeroClassTypes(heroClass->GetCollectionIndex());
    }
    return HeroClassTypes(-1);
}

// Linux XP2 RVA 0x2659bf0
int HeroesManager::GetHeroClassBaseCharges(const HeroClassTypes eHeroClassType) {
    if (eHeroClassType == HeroClassTypes(-1))
        return 0;
    const auto* heroClass = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClassType));
    if (!heroClass)
        return 0;
    const auto* unit = heroClass->GetUnitReference();
    if (!unit)
        return 0;
    const auto* unitMode = Definitions::GetUnit_MODEDefinitions().Find(unit->GetTypeHash());
    return unitMode ? unitMode->GetActionCharges() : 0;
}

// Linux XP2 RVA 0x2658660
bool HeroesManager::CanResurrectKill(const Unit::Instance* pkHeroUnit, const Unit::Instance* pkVictimUnit) {
    if (!pkHeroUnit || !pkVictimUnit)
        return false;
    if (pkHeroUnit->GetDomain() != pkVictimUnit->GetDomain() ||
        pkVictimUnit->IsHero() || pkVictimUnit->IsGreatPerson())
        return false;
    const auto* unit = pkVictimUnit->GetDefinition();
    if (!unit)
        return true;
    const auto* promotionClass = unit->GetPromotionClassReference();
    if (!promotionClass)
        return true;
    const uint promotionClassHash = promotionClass->GetTypeHash();
    if (promotionClassHash == 0xf3d8b4e2u)
        return false;
    if (promotionClassHash == 0x0d3ca786u)
        return false;
    return true;
}

// Linux XP2 RVA 0x2659c60
bool HeroesManager::CanStartCommand(const uint32 uiCommandHash, const Unit::Instance* pkUnit,
                                    const Unit::Commands::Command&, bool,
                                    Unit::Commands::ResultsType*) {
    if (!pkUnit || pkUnit->IsDelayedDeath())
        return false;
    if (pkUnit->IsHuman() && pkUnit->GetActivityType() != UnitActivityTypes::ACTIVITY_AWAKE)
        return false;
    const Unit::Hero& hero = pkUnit->GetHero();
    if (!hero.IsHero())
        return false;
    const auto* heroClass = hero.GetClassDefinition();
    for (const auto* command : Definitions::GetHeroClassUnitCommandDefinitions()) {
        if (command->GetUnitCommandTypeHash() != uiCommandHash ||
            command->GetHeroClassReference() != heroClass)
            continue;
        if (!command->IsPassive().IsValid())
            return true;
        return !command->IsPassive().Get();
    }
    return false;
}

// Linux XP2 RVA 0x2658d70
void HeroesManager::SetHeroClaimPlayer(const HeroClassTypes eHeroClassType, const PlayerTypes ePlayerType) {
    if (static_cast<int>(eHeroClassType) < 0)
        return;
    const auto& oldClaimPlayers = m_abHeroClaimPlayers.get();
    if (static_cast<int>(oldClaimPlayers.size()) <= static_cast<int>(eHeroClassType))
        return;
    auto& claimPlayers = m_abHeroClaimPlayers.edit();
    claimPlayers[static_cast<uint>(eHeroClassType)] = static_cast<int>(ePlayerType);
    Player::Instance& player = Context::Globals::EditPlayer(ePlayerType);
    player.EditHeroes().RegisterClaimData(eHeroClassType);
}

// Linux XP2 RVA 0x26572d0
void HeroesManager::OnPlayerChangedEra(const PlayerTypes ePlayer, const EraTypes, const EraTypes) {
    auto& players = Player::Manager::EditInstance();
    if (auto* player = players.EditValidPlayer(ePlayer))
        player->EditHeroes().RebuildHeroDiscoveryOrder();
}

// Linux XP2 RVA 0x2657300
void HeroesManager::OnTechnologyResearched(Player::Instance* pkPlayer, const TechTypes) {
    if (pkPlayer)
        pkPlayer->EditHeroes().RebuildHeroDiscoveryOrder();
}

// Linux XP2 RVA 0x2657320
void HeroesManager::OnDistrictConstructed(District::Instance* pkDistrict, bool) {
    auto& players = Player::Manager::EditInstance();
    if (auto* player = players.EditValidPlayer(pkDistrict->GetOwner()))
        player->EditHeroes().RebuildHeroDiscoveryOrder();
}

// Linux XP2 RVA 0x2656f70
void HeroesManager::OnEncounterUnit(const PlayerTypes ePlayer, const UnitTypes eEncounteredUnitType) {
    if (eEncounteredUnitType == UnitTypes(-1))
        return;
    const HeroClassTypes eHeroClassType = GetUnitHeroClassType(eEncounteredUnitType);
    if (eHeroClassType == HeroClassTypes(-1))
        return;
    if (!Context::Globals::GetPlayer(ePlayer).IsMajor())
        return;
    Player::Instance* player = Player::Manager::EditInstance().EditValidPlayer(ePlayer);
    if (!player || player->GetHeroes().IsHeroDiscovered(eHeroClassType))
        return;
    player->EditHeroes().DiscoverHeroOnEncounter(eHeroClassType);
}

// Linux XP2 RVA 0x2656cf0
void HeroesManager::OnUnitTriggerGoodyHut(const Unit::Instance* pkUnit, const GoodyHutTypes eGoodyHut) {
    if (!pkUnit || eGoodyHut == GoodyHutTypes(-1))
        return;
    Player::Instance& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (!player.IsMajor())
        return;
    const auto* plot = pkUnit->GetPlot();
    const ImprovementTypes eImprovement = plot->GetImprovementType();
    if (eImprovement == ImprovementTypes(-1))
        return;
    const auto* improvement = Definitions::GetImprovementDefinitions().At(static_cast<uint>(eImprovement));
    if (improvement && improvement->GetTypeHash() == m_uiGoodyHutImprovementHash)
        player.EditHeroes().GoodyHutAttemptDiscoverHero(false);
}

// Linux XP2 RVA 0x2656bb0
void HeroesManager::OnUnitDestroyed(Unit::Instance* pkUnit) {
    if (!pkUnit || !pkUnit->IsHero())
        return;
    const UnitTypes eUnitType = pkUnit->GetType();
    if (eUnitType == UnitTypes(-1))
        return;
    const PlotCoord& kLocation = pkUnit->GetLocation();
    const PlayerTypes eOwner = pkUnit->GetOwner();
    Player::Instance& kPlayer = Context::Globals::GetPlayer(eOwner);
    const Unit::Hero kHero = pkUnit->GetHero();
    const int iNumAppearances = kPlayer.GetStats().GetNumUnitsConstructed(eUnitType);
    if (iNumAppearances == 1) {
        CreateHeroEpicGreatWork(eOwner, kHero, kLocation);
        CreateHeroAntiquitySite(eOwner, kHero, kLocation);
    }
    const Player::CityID& kOriginCityID = kHero.GetOriginCityID();
    if (!kOriginCityID.IsValid())
        return;
    City::Instance* pkEditCity = City::CManager::EditCity(kOriginCityID);
    if (pkEditCity && !pkEditCity->GetGold().IsUnitFaithPurchaseEnabled(eUnitType))
        pkEditCity->EditGold().SetUnitFaithPurchaseEnabled(eUnitType, true);
}

// Linux XP2 RVA 0x2658dd0
Player::CityID HeroesManager::GetHeroOriginCityID(const HeroClassTypes eHeroClassType) const {
    if (eHeroClassType == HeroClassTypes(-1))
        return Player::CityID();
    const PlayerTypes eClaimPlayer = GetHeroClaimPlayer(eHeroClassType);
    if (eClaimPlayer == PlayerTypes(-1))
        return Player::CityID();
    Player::Manager& players = Player::Manager::GetInstance();
    const Player::Instance* player = players.GetValidPlayer(eClaimPlayer);
    if (!player)
        return Player::CityID();
    for (const City::Instance& city : player->GetCities()) {
        const auto* claimedHero = city.GetDynamicProperties().FindVariant(0x64a77ab9u);
        if (claimedHero && static_cast<int>(*claimedHero) == static_cast<int>(eHeroClassType))
            return city.GetComponentID();
    }
    return Player::CityID();
}

// Linux XP2 RVA 0x2657560
void HeroesManager::OnFindWonder(const PlayerTypes ePlayer, const FeatureTypes eNaturalWonderFeature, PlotCoord) {
    if (ePlayer == PlayerTypes(-1) || eNaturalWonderFeature == FeatureTypes(-1))
        return;
    Player::Instance& player = Context::Globals::GetPlayer(ePlayer);
    if (player.IsMajor())
        player.EditHeroes().NaturalWonderAttemptDiscoverHero(eNaturalWonderFeature, false);
}

// Linux XP2 RVA 0x26575b0
void HeroesManager::OnFindNewContinent(const PlayerTypes ePlayer, const ContinentTypes eContinent) {
    if (ePlayer == PlayerTypes(-1) || eContinent == ContinentTypes(-1))
        return;
    Player::Instance& player = Context::Globals::GetPlayer(ePlayer);
    if (player.IsMajor())
        player.EditHeroes().NewContinentAttemptDiscoverHero(eContinent, false);
}

// Linux XP2 RVA 0x2657010
void HeroesManager::OnCityConquered(const PlayerTypes, const City::Instance* pkCity) {
    if (!pkCity)
        return;
    RebuildValidHeroClasses();
    const auto* pkCityHeroClaimedProp = pkCity->GetDynamicProperties().FindVariant(0x64a77ab9u);
    if (!pkCityHeroClaimedProp)
        return;
    const HeroClassTypes eHeroClass = static_cast<HeroClassTypes>(static_cast<int>(*pkCityHeroClaimedProp));
    if (eHeroClass == HeroClassTypes(-1))
        return;
    const PlayerTypes eHeroClaimPlayer = GetHeroClaimPlayer(eHeroClass);
    if (pkCity->GetOwner() != eHeroClaimPlayer)
        return;
    const Player::Instance* pkPlayer = Player::Manager::GetInstance().GetValidPlayer(eHeroClaimPlayer);
    if (pkPlayer->GetHeroes().IsHeroUnitAlive(eHeroClass))
        return;
    const UnitTypes eUnitType = GetHeroClassUnitType(eHeroClass);
    if (pkCity->GetGold().IsUnitFaithPurchaseEnabled(eUnitType))
        return;
    City::Instance* pkEditCity = City::CManager::EditCity(pkCity->GetComponentID());
    pkEditCity->EditGold().SetUnitFaithPurchaseEnabled(eUnitType, true);
}

// Linux XP2 RVA 0x2659d70
void HeroesManager::OnCityBuildingOverrideAdded(City::Instance& kCity, const BuildingTypes eOldBuilding,
                                                const BuildingTypes eNewBuilding) const {
    Localization::String szOldBuildingName;
    if (!kCity.EditBuildings().GetBuildingNameOverride(eOldBuilding, szOldBuildingName))
        return;
    const auto* pkCityHeroClaimedProp = kCity.GetDynamicProperties().FindVariant(0x64a77ab9u);
    if (!pkCityHeroClaimedProp)
        return;
    const HeroClassTypes eCityHeroClaimed = static_cast<HeroClassTypes>(static_cast<int>(*pkCityHeroClaimedProp));
    if (eCityHeroClaimed == HeroClassTypes(-1))
        return;
    const auto* pkHeroInfo = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eCityHeroClaimed));
    const auto* pkNewBuildingInfo = Definitions::GetBuildingDefinitions().At(static_cast<uint>(eNewBuilding));
    Localization::String szBuildingName = Localization::Lookup("LOC_BUILDING_NAME_FOR_HERO");
    szBuildingName << pkNewBuildingInfo->GetName();
    szBuildingName << pkHeroInfo->GetName();
    kCity.EditBuildings().SetBuildingNameOverride(eNewBuilding, szBuildingName);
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
    const PlayerTypes eOwner = kCity.GetOwner();
    const Reporting::Notification::Type kType(0xd705417au);
    Reporting::Notification::Send(eOwner, kType, kCity.GetLocation(), szMessage, szSummary);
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

// Linux XP2 RVA 0x26585d0
void HeroesManager::OnPlayerGaveInfluenceToken(Player::Instance* pkFromPlayer,
                                               Player::Instance* pkToPlayer,
                                               int iTokensReceived) {
    if (pkFromPlayer && pkToPlayer && iTokensReceived > 0 && pkFromPlayer->IsMajor())
        pkFromPlayer->EditHeroes().InfluenceCityStateAttemptDiscoverHero(pkToPlayer, false);
}

// Linux XP2 RVA 0x2659a30
bool HeroesManager::CanAdvanceProject(const City::Instance& kCity, const ProjectTypes eProject,
                                      bool, City::Operations::ResultsType*) const {
    const HeroClassTypes eHeroClassType = GetProjectHeroClass(eProject);
    if (eHeroClassType == HeroClassTypes(-1))
        return true;
    const PlayerTypes eOwner = kCity.GetOwner();
    if (!IsAllowedToUse(eOwner) || kCity.GetDynamicProperties().FindVariant(0x64a77ab9u))
        return false;
    const auto* heroClass = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClassType));
    if (!heroClass)
        return false;
    const auto* unit = heroClass->GetUnitReference();
    if (!unit)
        return false;
    const DomainTypes eDomain = Definition::Utility::NameToDomainType(unit->GetDomainHash());
    if (!kCity.CanBuildUnitsOfDomain(eDomain))
        return false;
    const Player::Instance& player = Context::Globals::GetPlayer(eOwner);
    return !player.IsAI() || player.GetHeroes().CanAIClaimHeroNow(eHeroClassType);
}

// Linux XP2 RVA 0x2658c10
bool HeroesManager::CanTrain(const City::Instance& kCity, const UnitTypes eUnit,
                             const bool bIsExclusionTest,
                             City::Operations::ResultsType* pkResults) const {
    const HeroClassTypes eHeroClassType = GetUnitHeroClassType(eUnit);
    if (eHeroClassType == HeroClassTypes(-1))
        return true;
    const PlayerTypes eClaimPlayer = GetHeroClaimPlayer(eHeroClassType);
    if (eClaimPlayer == PlayerTypes(-1))
        return false;
    const auto* claimedHero = kCity.GetDynamicProperties().FindVariant(0x64a77ab9u);
    if (!claimedHero || static_cast<int>(*claimedHero) != static_cast<int>(eHeroClassType))
        return false;
    if (kCity.GetOwner() != eClaimPlayer || !kCity.GetGold().IsUnitFaithPurchaseEnabled(eUnit))
        return false;
    const Player::Instance& player = Context::Globals::GetPlayer(eClaimPlayer);
    const EraTypes eCurrentEra = player.GetHeroes().GetCurrentEra();
    const EraTypes eLastAppearanceEra = player.GetHeroes().GetHeroLastAppearanceEra(eHeroClassType);
    if (eCurrentEra != eLastAppearanceEra)
        return true;
    if (eCurrentEra == EraTypes(-1))
        return true;
    if (eLastAppearanceEra == EraTypes(-1))
        return true;
    if (!bIsExclusionTest && pkResults) {
        const Localization::String message =
            Localization::Lookup("LOC_CAN_TRAIN_FAILURE_SAME_ERA");
        Reporting::AddString(*pkResults, 0x87150719u, message);
    }
    return bIsExclusionTest;
}

// Linux XP2 RVA 0x2659b00
FixedPoint HeroesManager::CalculateLoyaltyChangePerTurn(
    const City::Instance& kCity, const Unit::Instance* pUnit) const {
    if (!pUnit)
        return FixedPoint(0);
    const auto* map = Context::Globals::GetMap();
    if (!map || !IsAllowedToUse(pUnit->GetOwner()) || !pUnit->IsHero())
        return FixedPoint(0);
    const auto* heroClass = pUnit->GetHero().GetClassDefinition();
    if (!heroClass)
        return FixedPoint(0);
    const int loyaltyRange = heroClass->GetProperty(0x11953d5cu);
    const int loyaltyChange = heroClass->GetProperty(0x86fe4a9du);
    if (loyaltyRange <= 0 || loyaltyChange == 0)
        return FixedPoint(0);
    if (map->GetPlotDistance(pUnit->GetLocation(), kCity.GetLocation()) > loyaltyRange)
        return FixedPoint(0);
    return FixedPoint(loyaltyChange);
}

// Linux XP2 RVA 0x2659980
bool HeroesManager::IsHeroProject(const ProjectTypes eProject) const {
    return GetProjectHeroClass(eProject) != HeroClassTypes(-1);
}

// Linux XP2 RVA 0x2654c20
HeroesManager* HeroesManager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.cpp",
        0x65, 0x33, 0) HeroesManager();
}

// Linux XP2 RVA 0x2654c90
HeroesManager::HeroesManager()
    : GameCore::Game::Component::IInstance(),
      m_syncArchive(*this, AutoVariableString("Game::HeroesManager"), AutoVariable::GetSyncManager()),
      m_abHeroClaimPlayers(AutoVariableString("m_abHeroClaimPlayers"), m_syncArchive),
      m_abValidHeroClasses(AutoVariableString("m_abValidHeroClasses"), m_syncArchive),
      m_iLowLifespanThreshold(10),
      m_uiGoodyHutImprovementHash(Utilities::MakeHash("IMPROVEMENT_GOODY_HUT")) {}

// Linux XP2 RVA 0x26550c0
HeroesManager::~HeroesManager() = default;

// Linux XP2 RVA 0x2655220
void HeroesManager::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    auto& syncArchive = m_syncArchive;
    Player::ComponentID id(PlayerTypes::NO_PLAYER, 0, Player::ComponentID::GAME_HEROESMANAGER);
    syncArchive.SetID(id.GetBits());
    HeroesManager::Reset();
    SubscribeToSignals();
    InitializeLogging();
}

// Linux XP2 RVA 0x2655da0
void HeroesManager::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
    m_abHeroClaimPlayers.edit().clear();
    m_abValidHeroClasses.edit().clear();
    UnsubscribeFromSignals();
}

uint HeroesManager::ms_uiComponentIndex = ~0u;
uint HeroesManager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x26567b0
void HeroesManager::OnGameStarted() {
    RebuildValidHeroClasses();
}

// Linux XP2 RVA 0x2658c00
bool HeroesManager::IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes) const {
    return false;
}

// Linux XP2 RVA 0x265a630
HeroesManager::PlayerHeroesTrackingData::PlayerHeroesTrackingData()
    : ePlayer(PlayerTypes(-1)), iNumDiscovered(0), iNumClaimed(0), iNumRecalled(0) {}

// Linux XP2 RVA 0x265a680
HeroesManager::HeroTrackingData::HeroTrackingData()
    : eClass(HeroClassTypes(-1)), iNumDiscoveries(0), iNumAppearances(0), eClaimPlayer(PlayerTypes(-1)) {}

// Linux XP2 RVA 0x2654b60
const GameCore::Game::HeroesManager & HeroesManager::Get() {
    return *static_cast<const HeroesManager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2654b80
GameCore::Game::HeroesManager & HeroesManager::Edit() {
    return *static_cast<HeroesManager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2654ba0
void HeroesManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2656090
const GameCore::Game::Instance * HeroesManager::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x26560a0
GameCore::Game::Instance * HeroesManager::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x265a670
HeroesManager::PlayerHeroesTrackingData::~PlayerHeroesTrackingData() = default;

// Linux XP2 RVA 0x265a700
HeroesManager::HeroTrackingData::~HeroTrackingData() = default;

} // namespace GameCore::Game
