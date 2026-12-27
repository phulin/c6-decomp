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

// XP2 looks up HeroClass definitions without an exception cleanup.
template GameCore::Definition::HeroClass* const& std::vector<GameCore::Definition::HeroClass*>::operator[](size_t) const;

namespace GameCore { extern YieldTypes YIELD_GOLD; }
namespace GameCore { extern YieldTypes YIELD_FAITH; }
namespace GameCore { extern GreatWorkObjectTypes GREATWORKOBJECT_HERO; }
namespace GameCore { extern GreatWorkSlotTypes GREATWORKSLOT_HERO; }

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

// Linux XP2 RVA 0x2657a00
void HeroesManager::LogEvent(HeroClassTypes eHeroClass, PlayerTypes ePlayer, ::String::Basic sEvent) const {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x6f716dadu);
    if (!log || !log->IsEnabled() || !GetParent()) return;
    const auto* definition = Definitions::GetHeroClassDefinitions().At(static_cast<uint>(eHeroClass));
    const char* name = definition ? definition->GetName() : "None";
    const int gameTurn = GetParent()->GetCurrentGameTurn();
    ::String::Basic text("");
    text.Format("%d, %i, %s, %s", gameTurn, ePlayer, Localization::Lookup(name).toUTF8(), sEvent.c_str());
    log->MessageV(text.c_str());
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

// Linux XP2 RVA 0x26586f0
void HeroesManager::ResurrectKill(const Unit::Instance* pkHeroUnit,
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

// Linux XP2 RVA 0x2657100
void HeroesManager::OnCombatOcurred(const Combat::Results& kResults) {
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

// Linux XP2 RVA 0x2657b50
void HeroesManager::ApplyHeroClassProgression(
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
    Reporting::Event::Send(Reporting::Event::Type(0x9b294d70u), pkUnit->GetComponentID(),
                           static_cast<int>(eHeroClass));
}

// Linux XP2 RVA 0x2656d80
void HeroesManager::OnUnitPropertyChanged(Unit::Instance* pkUnit, const uint uiKey) {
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
            Reporting::Notification::Type(0xf5ed3caau), pkUnit->GetLocation(), szMessage, szSummary);
        return;
    }
    HeroClassTypes eHeroClass = kHero.GetClass();
    Context::Globals::GetGame()->GetSignals().OnHeroExpired.Dispatch(pkUnit, eHeroClass);
    SendHeroExpiredNotifications(*pkUnit, pkUnit->GetLocation(), false);
    LogEvent(eHeroClass, pkUnit->GetOwner(), String::Basic("Lifespan expired"));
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
                            Reporting::Notification::Type(0x78f4c1d1u), pkEditCity->GetLocation(),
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

// Linux XP2 RVA 0x2657f80
void HeroesManager::CreateHeroEpicGreatWork(const PlayerTypes eActingPlayer,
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
        Reporting::Event::Send(Reporting::Event::Type(0x1a71e9f0u),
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
    Reporting::Event::Send(Reporting::Event::Type(0x1a71e9f0u), pkUnit->GetComponentID(),
        pkIdealCity->GetLocation(), static_cast<int>(eBuildingType),
        static_cast<int>(iGreatWorkIndex));
    return true;
}

// Linux XP2 RVA 0x2658020
void HeroesManager::CreateHeroAntiquitySite(const PlayerTypes eActingPlayer,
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
                Reporting::Notification::Type(0x7ac5d0d8u), kLocation, szMessage, szSummary);
        } else {
            Data::TypedVariantVectorMap kDummyValues;
            Reporting::Notification::Send(pkOtherPlayer->GetID(),
                Reporting::Notification::Type(0x7ac5d0d8u), szMessage, szSummary, kDummyValues);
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
    Reporting::Notification::Send(kCity.GetOwner(), Reporting::Notification::Type(0xd705417au),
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
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes::NO_PLAYER, 0,
        Player::ComponentID::GAME_HEROESMANAGER).GetBits());
    HeroesManager::Reset();
    SubscribeToSignals();
    InitializeLogging();
}

// Linux XP2 RVA 0x2655c50
void HeroesManager::InitializeLogging() {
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

// Linux XP2 RVA 0x2658c00
bool HeroesManager::IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes) const {
    return false;
}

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
