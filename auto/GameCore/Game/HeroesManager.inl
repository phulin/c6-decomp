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
namespace GameCore::Game {
inline void HeroesManager::Reset() {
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
}
namespace GameCore::Game {
inline void HeroesManager::RebuildValidHeroClasses() {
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
}
namespace GameCore::Game {
inline void HeroesManager::LogEvent(HeroClassTypes eHeroClass, PlayerTypes ePlayer, ::String::Basic sEvent) const {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x6f716dadu);
    if (!log || !log->IsEnabled() || !GetParent()) return;
    const auto* definition = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClass));
    const char* name = definition ? definition->GetName() : "None";
    const int gameTurn = GetParent()->GetCurrentGameTurn();
    ::String::Basic text("");
    text.Format("%d, %i, %s, %s", gameTurn, ePlayer, Localization::Lookup(name).toUTF8(), sEvent.c_str());
    log->MessageV(text.c_str());
}
}
namespace GameCore::Game {
inline void HeroesManager::ResurrectKill(const Unit::Instance* pkHeroUnit,
                                  const Unit::Instance* pkVictimUnit,
                                  const PlotCoord& kLocation,
                                  const int iPreCombatDamage) {
    if (!pkHeroUnit || !pkHeroUnit->IsHero() || !pkVictimUnit)
        return;
    if (!static_cast<bool>(pkHeroUnit->GetDynamicProperties().GetVariant(0xf989c41bu)))
        return;

    Player::Instance& kPlayer = Context::Globals::GetPlayer(pkHeroUnit->GetOwner());
    Unit::InitializationParameters kUnitParameters;
    UnitTypes eUnitType = pkVictimUnit->GetType();
    Unit::Instance* pkNewUnit = Unit::Manager::Edit().InitUnit(&kPlayer, eUnitType, PlotCoord());
    const auto* pkZombieInfo = Definitions::GetUnitDefinitions().Find("UNIT_MODE_ZOMBIE");
    const bool bRestoreDamage = pkZombieInfo && pkZombieInfo->GetCollectionIndex() == static_cast<uint>(eUnitType);
    if (!pkNewUnit)
        return;
    Unit::Placement::Set(pkNewUnit, kLocation, 0, 0);
    if (bRestoreDamage && iPreCombatDamage >= 0)
        pkNewUnit->SetDamage(iPreCombatDamage);
    Unit::Manager::Edit().RestoreMovement(pkNewUnit);
    kPlayer.EditStats().UnitConstructed(pkNewUnit);
}
}
namespace GameCore::Game {
inline void HeroesManager::OnCombatOcurred(const Combat::Results& kResults) {
    Unit::Instance* pkAttacker = kResults.GetUnit(Combat::MEMBER_ATTACKER);
    Unit::Instance* pkDefender = kResults.GetUnit(Combat::MEMBER_DEFENDER);
    if (!pkAttacker || !pkDefender)
        return;

    Unit::Instance* pkHeroUnit = nullptr;
    Unit::Instance* pkVictimUnit = nullptr;
    int iPreCombatDamage = 0;
    if (pkAttacker->IsHero()) {
        pkHeroUnit = pkAttacker;
        pkVictimUnit = pkDefender;
        iPreCombatDamage = kResults.GetFinalDamageTo(Combat::MEMBER_DEFENDER) -
                           kResults.GetDamageTo(Combat::MEMBER_DEFENDER);
    } else if (pkDefender->IsHero()) {
        pkHeroUnit = pkDefender;
        pkVictimUnit = pkAttacker;
        iPreCombatDamage = kResults.GetFinalDamageTo(Combat::MEMBER_ATTACKER) -
                           kResults.GetDamageTo(Combat::MEMBER_ATTACKER);
    }

    if (!pkHeroUnit || !pkVictimUnit)
        return;
    if (!pkHeroUnit->IsDead() && pkVictimUnit->IsDead()) {
        const bool bResurrectKill = static_cast<bool>(
            pkHeroUnit->GetDynamicProperties().GetVariant(0xf989c41bu));
        if (bResurrectKill && CanResurrectKill(pkHeroUnit, pkVictimUnit))
            ResurrectKill(pkHeroUnit, pkVictimUnit, kResults.GetLocation(), iPreCombatDamage);
        return;
    }

    if (!pkHeroUnit->IsDead())
        return;
    HeroClassTypes eHeroClass = pkHeroUnit->GetHero().GetClass();
    Context::Globals::GetGame()->GetSignals().OnHeroExpired.Dispatch(pkHeroUnit, eHeroClass);
    SendHeroExpiredNotifications(*pkHeroUnit, kResults.GetLocation(), true);
    LogEvent(eHeroClass, pkHeroUnit->GetOwner(), "Killed in combat");
}
}
namespace GameCore::Game {
inline void HeroesManager::ApplyHeroClassProgression(
    Unit::Instance* pkUnit, const Definition::HeroClassProgression& kProgression) const {
    if (!pkUnit)
        return;

    if (kProgression.GetCombatStrength().IsValid()) {
        const int iDelta = kProgression.GetCombatStrength().Get() - pkUnit->GetCombat(false);
        pkUnit->EditCombatModifiers().ChangeCombatStrengthModifier(iDelta);
    }

    if (kProgression.GetRangedCombatStrength().IsValid()) {
        const int iDelta = kProgression.GetRangedCombatStrength().Get() - pkUnit->GetRangedCombat();
        pkUnit->EditCombatModifiers().ChangeRangedStrengthModifier(iDelta);
    }

    if (kProgression.GetAbilityCharges().IsValid())
        pkUnit->SetActionCharges(kProgression.GetAbilityCharges().Get());
}
}
namespace GameCore::Game {
inline void HeroesManager::OnUnitPropertyChanged(Unit::Instance* pkUnit, const uint uiKey) {
    if (!pkUnit || !pkUnit->IsHero())
        return;
    const auto& kHero = pkUnit->GetHero();
    if (uiKey != 0xb16c65f9u)
        return;
    const auto* pkLifespanProperty = pkUnit->GetDynamicProperties().FindVariant(0xb16c65f9u);
    if (!pkLifespanProperty)
        return;
    const int iLifespan = static_cast<int>(*pkLifespanProperty);
    if (iLifespan != 0) {
        if (iLifespan != m_iLowLifespanThreshold - 1)
            return;
        Localization::String szMessage = Localization::Lookup(
            "LOC_NOTIFICATION_HERO_LOW_LIFESPAN_MESSAGE");
        Localization::String szSummary = Localization::Lookup(
            "LOC_NOTIFICATION_HERO_LOW_LIFESPAN_SUMMARY");
        szSummary << kHero.GetClassDefinition()->GetName();
        szSummary << m_iLowLifespanThreshold;
        Reporting::Notification::Send(pkUnit->GetOwner(),
            0xf5ed3caau, pkUnit->GetLocation(), szMessage, szSummary);
        return;
    }
    HeroClassTypes eHeroClass = kHero.GetClass();
    Context::Globals::GetGame()->GetSignals().OnHeroExpired.Dispatch(pkUnit, eHeroClass);
    SendHeroExpiredNotifications(*pkUnit, pkUnit->GetLocation(), false);
    LogEvent(eHeroClass, pkUnit->GetOwner(), String::Basic("Lifespan expired"));
}
}
namespace GameCore::Game {
inline void HeroesManager::CreateHeroAntiquitySite(const PlayerTypes eActingPlayer,
                                             const Unit::Hero& kHero,
                                             const PlotCoord& kLocation) {
    if (!kHero.IsHero())
        return;
    const auto* pkHeroInfo = kHero.GetClassDefinition();
    if (!pkHeroInfo || !pkHeroInfo->GetArtifactGreatWorkType())
        return;
    const Map::Instance* const pMap = Context::Globals::GetMap();
    PlotCoord kAntiquitySiteLocation(kLocation);
    Utilities::WeightedVector<int, 1> aWeightedValidLocations;
    pMap->IterateNeighbors(kLocation, 10,
        [&pMap, &kLocation, &aWeightedValidLocations](const Map::Plot::Instance* pkPlot) {
            if (pkPlot->IsImpassable() || pkPlot->IsMountain() || pkPlot->IsWater() ||
                pkPlot->IsCity() || pkPlot->GetResourceType() != ResourceTypes(-1))
                return;
            const int iDistance = pMap->GetPlotDistance(kLocation, pkPlot->GetLocation());
            aWeightedValidLocations.push_back(pkPlot->GetIndex(), std::max(0, 10 - iDistance));
        });

    if (aWeightedValidLocations.size() > 0) {
        auto kRandomNumber = fastdelegate::MakeDelegate(
            Context::Globals::GetGame(), &Game::Instance::GetRandNum);
        int iPlotIndex = aWeightedValidLocations.ChooseByWeight(
            &kRandomNumber,
            "[HeroesManager::CreateHeroAntiquitySite] Choosing Weighted Hero Antiquity Plot");
        const auto* pkPlot = pMap->GetPlot(iPlotIndex);
        if (pkPlot)
            kAntiquitySiteLocation = pkPlot->GetLocation();
    }

    auto& kArchaeology = Game::Archaeology::Edit();
    if (!kArchaeology.CreateCustomAntiquitySite(
            Game::ArtifactType::HERO_DIED, eActingPlayer, kAntiquitySiteLocation))
        return;
    Map::Plot::Instance* pkPlot = Context::Globals::EditMap()->EditPlot(kAntiquitySiteLocation);
    if (pkPlot)
        pkPlot->EditDynamicProperties().SetVariant(0x311d2410u,
            pkHeroInfo->GetArtifactGreatWorkTypeHash());
}
}
namespace GameCore::Game {
inline bool HeroesManager::CanStartCommand(const uint32 uiCommandHash, const Unit::Instance* pkUnit,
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
}
namespace GameCore::Game {
inline void HeroesManager::OnUnitDestroyed(Unit::Instance* pkUnit) {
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
}
namespace GameCore::Game {
inline Player::CityID HeroesManager::GetHeroOriginCityID(const HeroClassTypes eHeroClassType) const {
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
}
namespace GameCore::Game {
inline void HeroesManager::OnCityConquered(const PlayerTypes, const City::Instance* pkCity) {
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
}
namespace GameCore::Game {
inline void HeroesManager::OnCityBuildingOverrideAdded(City::Instance& kCity, const BuildingTypes eOldBuilding,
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
}
namespace GameCore::Game {
inline void HeroesManager::OnPlayerGaveInfluenceToken(Player::Instance* pkFromPlayer,
                                               Player::Instance* pkToPlayer,
                                               int iTokensReceived) {
    if (pkFromPlayer && pkToPlayer && iTokensReceived > 0 && pkFromPlayer->IsMajor())
        pkFromPlayer->EditHeroes().InfluenceCityStateAttemptDiscoverHero(pkToPlayer, false);
}
}
namespace GameCore::Game {
inline bool HeroesManager::CanTrain(const City::Instance& kCity, const UnitTypes eUnit,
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
    if (eLastAppearanceEra != EraTypes(-1) && eCurrentEra != EraTypes(-1) &&
        eCurrentEra == eLastAppearanceEra) {
        const bool bCanTrainNow = bIsExclusionTest;
        if (!bCanTrainNow && pkResults) {
            const Localization::String message =
                Localization::Lookup("LOC_CAN_TRAIN_FAILURE_SAME_ERA");
            Reporting::AddString(*pkResults, 0x87150719u, message);
        }
        return bCanTrainNow;
    }
    return true;
}
}
namespace GameCore::Game {
inline FixedPoint HeroesManager::CalculateLoyaltyChangePerTurn(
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
}
namespace GameCore::Game {
inline void HeroesManager::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes::NO_PLAYER, 0,
        Player::ComponentID::GAME_HEROESMANAGER).GetBits());
    HeroesManager::Reset();
    SubscribeToSignals();
    InitializeLogging();
}
}
namespace GameCore::Game {
inline void HeroesManager::InitializeLogging() {
    ::String::Basic statsHeader(
        "Turn, PlayerIndex, Control, HeroesDiscovered, HeroesClaimed, HeroesRecalled, DiscoveryOrder");
    Context::Globals::GetLogging()->SetLogFileName(
        0x5ed607b8u, L"Game_HeroesManager_PlayerStats.csv", 0, statsHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x5ed607b8u, true);

    statsHeader = "Turn, Hero, Discoveries, Appearances";
    Context::Globals::GetLogging()->SetLogFileName(
        0x3eb5a126u, L"Game_HeroesManager_HeroStats.csv", 0, statsHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x3eb5a126u, true);

    ::String::Basic eventsHeader("Turn, Player, Hero, Event");
    Context::Globals::GetLogging()->SetLogFileName(
        0x6f716dadu, L"Game_HeroesManager_Events.csv", 0, eventsHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x6f716dadu, true);
}
}
namespace GameCore::Game {
inline void HeroesManager::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
    m_abHeroClaimPlayers.edit().clear();
    m_abValidHeroClasses.edit().clear();
    UnsubscribeFromSignals();
}
}
namespace GameCore::Game {
inline const GameCore::Game::Instance * HeroesManager::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Game {
inline GameCore::Game::Instance * HeroesManager::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Game {
inline HeroesManager::~HeroesManager() = default;
}
