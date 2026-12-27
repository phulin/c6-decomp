#pragma once
#include "GameCore/Game/HeroesManager.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "c6elems.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Definition/HeroClass.inl"
#include "GameCore/Player/HeroesAccess.inl"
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
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/UnitID.hpp"
namespace GameCore::Game {
inline bool HeroesManager::IsActive() {
    return Capabilities::Manager::Get().HasCapability(0x82ef2304u);
}
}
namespace GameCore::Game {
inline void HeroesManager::InitializePostLoad() {
    RebuildValidHeroClasses();
    ValidatePlayerHeroDiscoveryOrders(false);
}
}
namespace GameCore::Game {
inline void HeroesManager::ValidatePlayerHeroDiscoveryOrders(const bool bForceRebuild) {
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
}
namespace GameCore::Game {
inline void HeroesManager::UnsubscribeFromSignals() {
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
}
namespace GameCore::Game {
inline PlayerTypes HeroesManager::GetHeroClaimPlayer(const HeroClassTypes eHeroClassType) const {
    if (static_cast<int>(eHeroClassType) < 0)
        return PlayerTypes(-1);
    const auto& claimPlayers = m_abHeroClaimPlayers.get();
    if (static_cast<int>(claimPlayers.size()) <= static_cast<int>(eHeroClassType))
        return PlayerTypes(-1);
    return PlayerTypes(claimPlayers[static_cast<uint>(eHeroClassType)]);
}
}
namespace GameCore::Game {
inline bool HeroesManager::IsAllowedToUse(const PlayerTypes ePlayer) const {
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
}
namespace GameCore::Game {
inline HeroClassTypes HeroesManager::GetUnitHeroClassType(const UnitTypes eUnitType) {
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
}
namespace GameCore::Game {
inline UnitTypes HeroesManager::GetHeroClassUnitType(const HeroClassTypes eHeroClass) {
    if (eHeroClass == HeroClassTypes(-1))
        return UnitTypes(-1);
    const auto* heroClass = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClass));
    return heroClass ? UnitTypes(heroClass->GetUnitReference()->GetCollectionIndex()) : UnitTypes(-1);
}
}
namespace GameCore::Game {
inline HeroClassTypes HeroesManager::GetProjectHeroClass(const ProjectTypes eProject) const {
    const auto* project = Definitions::GetProjectDefinitions().At(static_cast<uint>(eProject));
    if (!project)
        return HeroClassTypes(-1);
    for (const auto* heroClass : Definitions::GetHeroClassDefinitions()) {
        if (heroClass && heroClass->GetCreationProjectTypeHash() == project->GetTypeHash())
            return HeroClassTypes(heroClass->GetCollectionIndex());
    }
    return HeroClassTypes(-1);
}
}
namespace GameCore::Game {
inline int HeroesManager::GetHeroClassBaseCharges(const HeroClassTypes eHeroClassType) {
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
}
namespace GameCore::Game {
inline bool HeroesManager::CanResurrectKill(const Unit::Instance* pkHeroUnit, const Unit::Instance* pkVictimUnit) {
    if (!pkHeroUnit || !pkVictimUnit)
        return false;
    if (pkHeroUnit->GetDomain() != pkVictimUnit->GetDomain() ||
        pkVictimUnit->IsHero() || pkVictimUnit->IsGreatPerson())
        return false;
    const auto* pkUnitInfo = pkVictimUnit->GetDefinition();
    if (pkUnitInfo) {
        const auto* pkPromotionClass = pkUnitInfo->GetPromotionClassReference();
        if (pkPromotionClass) {
            const uint uiPromotionClassHash = pkPromotionClass->GetTypeHash();
            if (uiPromotionClassHash == 0xf3d8b4e2u || uiPromotionClassHash == 0x0d3ca786u)
                return false;
        }
    }
    return true;
}
}
namespace GameCore::Game {
inline void HeroesManager::CreateHeroEpicGreatWork(const PlayerTypes eActingPlayer,
                                             const Unit::Hero& kHero,
                                             const PlotCoord& kLocation) {
    if (!kHero.IsHero())
        return;
    const auto* pkHeroInfo = kHero.GetClassDefinition();
    if (!pkHeroInfo || !pkHeroInfo->GetEpicGreatWorkType())
        return;
    const auto* pkGreatWorkInfo = Definitions::GetGreatWorkDefinitions().Find(
        pkHeroInfo->GetEpicGreatWorkTypeHash());
    if (!pkGreatWorkInfo)
        return;
    const GreatWorkTypes eGreatWorkType = static_cast<GreatWorkTypes>(
        pkGreatWorkInfo->GetCollectionIndex());
    Game::Culture& kCulture = Game::Culture::Edit();
    const int iGreatWork = kCulture.FindOrAddGreatWork(eGreatWorkType);
    kCulture.SetGreatWorkPlayer(iGreatWork, eActingPlayer);
    TryPlaceHeroEpic(kHero, GreatWorkListIndex(iGreatWork));
}
}
namespace GameCore::Game {
inline void HeroesManager::SetHeroClaimPlayer(const HeroClassTypes eHeroClassType, const PlayerTypes ePlayerType) {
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
}
namespace GameCore::Game {
inline void HeroesManager::OnPlayerChangedEra(const PlayerTypes ePlayer, const EraTypes, const EraTypes) {
    auto& players = Player::Manager::EditInstance();
    if (auto* player = players.EditValidPlayer(ePlayer))
        player->EditHeroes().RebuildHeroDiscoveryOrder();
}
}
namespace GameCore::Game {
inline void HeroesManager::OnTechnologyResearched(Player::Instance* pkPlayer, const TechTypes) {
    if (pkPlayer)
        pkPlayer->EditHeroes().RebuildHeroDiscoveryOrder();
}
}
namespace GameCore::Game {
inline void HeroesManager::OnDistrictConstructed(District::Instance* pkDistrict, bool) {
    auto& players = Player::Manager::EditInstance();
    if (auto* player = players.EditValidPlayer(pkDistrict->GetOwner()))
        player->EditHeroes().RebuildHeroDiscoveryOrder();
}
}
namespace GameCore::Game {
inline void HeroesManager::OnEncounterUnit(const PlayerTypes ePlayer, const UnitTypes eEncounteredUnitType) {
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
}
namespace GameCore::Game {
inline void HeroesManager::OnUnitTriggerGoodyHut(const Unit::Instance* pkUnit, const GoodyHutTypes eGoodyHut) {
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
}
namespace GameCore::Game {
inline void HeroesManager::OnFindWonder(const PlayerTypes ePlayer, const FeatureTypes eNaturalWonderFeature, PlotCoord) {
    if (ePlayer == PlayerTypes(-1) || eNaturalWonderFeature == FeatureTypes(-1))
        return;
    Player::Instance& player = Context::Globals::GetPlayer(ePlayer);
    if (player.IsMajor())
        player.EditHeroes().NaturalWonderAttemptDiscoverHero(eNaturalWonderFeature, false);
}
}
namespace GameCore::Game {
inline void HeroesManager::OnFindNewContinent(const PlayerTypes ePlayer, const ContinentTypes eContinent) {
    if (ePlayer == PlayerTypes(-1) || eContinent == ContinentTypes(-1))
        return;
    Player::Instance& player = Context::Globals::GetPlayer(ePlayer);
    if (player.IsMajor())
        player.EditHeroes().NewContinentAttemptDiscoverHero(eContinent, false);
}
}
namespace GameCore::Game {
inline bool HeroesManager::CanAdvanceProject(const City::Instance& kCity, const ProjectTypes eProject,
                                      bool, City::Operations::ResultsType*) const {
    const HeroClassTypes eHeroClassType = GetProjectHeroClass(eProject);
    if (eHeroClassType == HeroClassTypes(-1))
        return true;
    if (!IsAllowedToUse(kCity.GetOwner()) ||
        kCity.GetDynamicProperties().FindVariant(0x64a77ab9u))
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
    const Player::Instance& player = Context::Globals::GetPlayer(kCity.GetOwner());
    if (player.IsAI()) {
        if (!player.GetHeroes().CanAIClaimHeroNow(eHeroClassType)) return false;
    }
    return true;
}
}
namespace GameCore::Game {
inline bool HeroesManager::IsHeroProject(const ProjectTypes eProject) const {
    return GetProjectHeroClass(eProject) != HeroClassTypes(-1);
}
}
namespace GameCore::Game {
inline HeroesManager* HeroesManager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.cpp",
        0x65, 0x33, 0) HeroesManager();
}
}
namespace GameCore::Game {
inline void HeroesManager::OnGameStarted() {
    RebuildValidHeroClasses();
}
}
namespace GameCore::Game {
inline bool HeroesManager::IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes) const {
    return false;
}
}
namespace GameCore::Game {
inline const GameCore::Game::HeroesManager & HeroesManager::Get() {
    return *static_cast<const HeroesManager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Game {
inline GameCore::Game::HeroesManager & HeroesManager::Edit() {
    return *static_cast<HeroesManager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Game {
inline void HeroesManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}
}
