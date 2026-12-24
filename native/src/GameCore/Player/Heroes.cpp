#include <climits>
#include "FAutoVariableAccess.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FixedPointT.inl"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/HeroDiscoverySourceData.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Game/HeroesManager.inl"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Units/Shared/Instance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Message/Signal.inl"
#include <EASTL/sort.h>
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Heroes.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x269b610
Heroes::Heroes(GameCore::Player::Instance* pkParent)
    : m_syncArchive(*this, "Heroes", AutoVariable::GetSyncManager()),
      m_pkParent(pkParent),
      m_iGoodyHutDiscoveryChance("m_iGoodyHutDiscoveryChance", m_syncArchive, 0, false),
      m_abHeroesDiscovered("m_abHeroesDiscovered", m_syncArchive),
      m_aiPlayerInfluenceChances("m_aiPlayerInfluenceChances", m_syncArchive),
      m_aiPlayerSuzerainCount("m_aiPlayerSuzerainCount", m_syncArchive),
      m_aeHeroDiscoveryOrder("m_aeHeroDiscoveryOrder", m_syncArchive),
      m_aeHeroClaims("m_aeHeroClaims", m_syncArchive),
      m_eDiscoverHeroProject(ProjectTypes::NO_PROJECT) {}

// Linux XP2 RVA 0x269b910
Heroes::~Heroes() = default;

// Linux XP2 RVA 0x269b9a0
void Heroes::Initialize(GameCore::Player::Instance* pkPlayer) {
    m_pkParent = pkPlayer;
    if (pkPlayer->IsParticipant()) {
        const ComponentID id(pkPlayer->GetID(), 0, ComponentID::PLAYER_HEROES);
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }

    Reset();
    if (!IsAllowedToUse()) return;
    SubscribeToSignals();
    const auto* project = Definitions::GetProjectDefinitions().Find(
        Utilities::MakeHash("PROJECT_DISCOVER_NEXT_HERO"));
    if (project) m_eDiscoverHeroProject = static_cast<ProjectTypes>(project->GetCollectionIndex());
}

// Linux XP2 RVA 0x269ba50
void Heroes::Reset() {
    m_iGoodyHutDiscoveryChance = 0;

    const int heroCount = Definitions::GetHeroClassDefinitions().GetCount();
    m_abHeroesDiscovered.edit().clear();
    m_abHeroesDiscovered.edit().resize(heroCount, false);
    m_aiPlayerInfluenceChances.edit().clear();
    m_aiPlayerInfluenceChances.edit().resize(64, 0);
    m_aiPlayerSuzerainCount.edit().clear();
    m_aiPlayerSuzerainCount.edit().resize(64, 0);
    m_aeHeroDiscoveryOrder.edit().clear();
    m_aeHeroClaims.edit().clear();
}

// Linux XP2 RVA 0x269bb90
void Heroes::SubscribeToSignals() {
    if (!m_pkParent || !IsAllowedToUse()) return;

    auto& signals = Context::Globals::EditGame()->GetSignals();
    m_kOnPlayerInitialized = signals.OnPlayerInitialized.Subscribe(
        Message::Slot(this, &Heroes::OnPlayerInitialized));
    m_kOnPlayerPropertyChanged = signals.OnPlayerPropertyChanged.Subscribe(
        Message::Slot(this, &Heroes::OnPlayerPropertyChanged));
    m_kOnCityPropertyChanged = signals.OnCityPropertyChanged.Subscribe(
        Message::Slot(this, &Heroes::OnCityPropertyChanged));
    m_kOnBuildingConstructed = signals.OnBuildingConstructed.Subscribe(
        Message::Slot(this, &Heroes::OnBuildingConstructed));
}

// Linux XP2 RVA 0x269be80
bool Heroes::IsHeroDiscovered(GameCore::HeroClassTypes eHeroClass) const {
    const GameCore::HeroClassTypes index = Types::GetIndex(eHeroClass);
    return index != static_cast<GameCore::HeroClassTypes>(-1) &&
        m_abHeroesDiscovered.get()[static_cast<unsigned int>(index)];
}

// Linux XP2 RVA 0x269beb0
void Heroes::SetHeroDiscovered(GameCore::HeroClassTypes eHeroClass, bool bDiscovered,
                               GameCore::Player::HeroDiscoverySourceData eSourceData) {
    const GameCore::HeroClassTypes eHeroClassType = Types::GetIndex(eHeroClass);
    if (eHeroClassType == static_cast<GameCore::HeroClassTypes>(-1)) return;

    GameCore::Player::Instance& player = Context::Globals::EditPlayer(m_pkParent->GetID());
    if (!player.IsMajor()) return;

    const auto* hero = Definitions::GetHeroClassDefinitions().At(
        static_cast<unsigned int>(eHeroClassType));
    if (!hero) return;

    auto itr = m_aeHeroDiscoveryOrder.edit().begin();
    for (; itr != m_aeHeroDiscoveryOrder.edit().end(); ++itr) {
        if (itr->m_eHeroClass == eHeroClassType) {
            m_aeHeroDiscoveryOrder.edit().erase(itr);
            break;
        }
    }

    if (m_abHeroesDiscovered.get()[static_cast<unsigned int>(eHeroClassType)] == bDiscovered) return;
    const auto* project = Definitions::GetProjectDefinitions().Find(hero->GetCreationProjectTypeHash());
    if (!project) return;

    m_abHeroesDiscovered.edit()[static_cast<unsigned int>(eHeroClassType)] = bDiscovered;
    const auto projectType = static_cast<ProjectTypes>(project->GetCollectionIndex());
    if (!bDiscovered) {
        player.RemoveSpecialAllowedProject(projectType);
        return;
    }

    player.AddSpecialAllowedProject(projectType);
    RefreshHeroDiscoveryProject();
    Context::Globals::GetGame()->GetSignals().OnPlayerDiscoveredHero.Dispatch(m_pkParent, eHeroClassType);

    {
        const Reporting::Event::Type eventType(0xf133f3c8u);
        const Reporting::Value heroValue(0x0b7da8dau, static_cast<int>(eHeroClassType));
        const Reporting::Value playerValue(0xf06a2af2u, static_cast<int>(m_pkParent->GetID()));
        const Reporting::Value sourceValue(0xa1e5a149u, static_cast<int>(eSourceData.eSource));
        const Reporting::Value sourceIdValue(0x79677747u, eSourceData.iSourceID);
        Reporting::Event::Send(eventType, heroValue, playerValue, sourceValue, sourceIdValue);
    }

    const auto* heroInfo = Definitions::GetHeroClassDefinitions().At(
        static_cast<unsigned int>(eHeroClassType));
    Localization::String message = Localization::Lookup("LOC_NOTIFICATION_HERO_DISCOVERED_MESSAGE");
    Localization::String summary = Localization::Lookup("LOC_NOTIFICATION_HERO_DISCOVERED_SUMMARY");
    summary << heroInfo->GetName();

    Data::TypedVariantVectorMap variables;
    variables.SetVariant(0x81b8f1aeu, static_cast<int>(eHeroClassType));
    variables.SetVariant(0xa1e5a149u, static_cast<int>(eSourceData.eSource));
    variables.SetVariant(0x79677747u, eSourceData.iSourceID);
    Reporting::Notification::Send(m_pkParent->GetID(), Reporting::Notification::Type(0x6dc4c5fau),
                                  message, summary, variables);
}

// Linux XP2 RVA 0x269c350
GameCore::HeroClassTypes Heroes::GetNextHeroClassDiscovery() const {
    if (!IsAllowedToUse()) return static_cast<GameCore::HeroClassTypes>(-1);
    const auto& order = m_aeHeroDiscoveryOrder.get();
    if (order.size() == 0) return static_cast<GameCore::HeroClassTypes>(-1);
    GameCore::HeroClassTypes eNextHero = static_cast<GameCore::HeroClassTypes>(-1);
    for (const auto& entry : order) {
        eNextHero = entry.m_eHeroClass != static_cast<GameCore::HeroClassTypes>(-1)
            ? entry.m_eHeroClass : eNextHero;
        if (entry.m_eHeroClass != static_cast<GameCore::HeroClassTypes>(-1)) break;
    }
    return eNextHero;
}

// Linux XP2 RVA 0x269c620
int Heroes::GetHeroTotalLifespanMod(GameCore::HeroClassTypes eHeroClass) const {
    int result = static_cast<int>(m_pkParent->GetDynamicProperties().GetVariant(0x625f6199u));
    const auto origin = Game::HeroesManager::Get().GetHeroOriginCityID(eHeroClass);
    if (origin.IsValid() && origin.GetOwner() == m_pkParent->GetID()) {
        const auto* city = m_pkParent->GetCities().Find(origin.GetID());
        if (city)
            result += static_cast<int>(city->GetDynamicProperties().GetVariant(0xabe36d13u));
    }
    return result;
}

// Linux XP2 RVA 0x269c8d0
GameCore::EraTypes Heroes::GetCurrentEra() const {
    const GameCore::EraTypes era = Game::Eras::Get().GetCurrentEra();
    if (era == GameCore::EraTypes::NO_ERA || era == static_cast<GameCore::EraTypes>(0))
        return Rules::Era::Get().GetFirstEra();
    return era;
}

// Linux XP2 RVA 0x269cad0
bool Heroes::AIAttemptDiscoverHero() {
    if (!m_pkParent->IsMajor()) return false;

    GameCore::Game::Instance* const pkGame = Context::Globals::GetGame();
    if (!pkGame) return false;

    FixedPoint xMinTurns(
        Context::Globals::GetParameters()->HERO_AI_DISCOVERY_MIN_TURN_STANDARD() < 0
            ? 0
            : Context::Globals::GetParameters()->HERO_AI_DISCOVERY_MIN_TURN_STANDARD());
    if (xMinTurns > FixedPoint(0)) {
        xMinTurns = Rules::Economic::Get().AdjustForGameSpeed(xMinTurns);

        const int iTurn = pkGame->GetCurrentGameTurn();
        if (iTurn < xMinTurns.AsInt()) return false;
    }

    FixedPoint xOverallChance(
        Context::Globals::GetParameters()->HERO_AI_DISCOVERY_OVERALL_CHANCE_STANDARD() < 0
            ? 0
            : Context::Globals::GetParameters()->HERO_AI_DISCOVERY_OVERALL_CHANCE_STANDARD());
    if (xOverallChance > FixedPoint(0)) {
        const int iRoll = pkGame->GetRandNum(
            100, "Rolling for AI overall chance to discover Heroes");
        if (xOverallChance.AsInt() < iRoll) return false;
    }
    return true;
}

// Linux XP2 RVA 0x269c6f0
void Heroes::RebuildHeroDiscoveryOrder() {
    auto& order = m_aeHeroDiscoveryOrder.edit();
    order.clear();

    if (m_pkParent->IsMajor() && IsAllowedToUse()) {
        const GameCore::EraTypes eCurrentEra = GetCurrentEra();
        const auto* const pkCurrentEraInfo = Definitions::GetEraDefinitions().At(
            static_cast<unsigned int>(eCurrentEra));
        if (pkCurrentEraInfo) {
            const int iCurrentEraChronologyIdx = static_cast<int>(pkCurrentEraInfo->GetChronologyIndex());
            const auto& heroDefinitions = Definitions::GetHeroClassDefinitions();
            for (const auto* const pkHeroInfo : heroDefinitions) {
                const GameCore::HeroClassTypes eHeroClassType =
                    static_cast<GameCore::HeroClassTypes>(pkHeroInfo->GetCollectionIndex());
                if (IsHeroDiscovered(eHeroClassType)) continue;

                GameCore::Player::HeroDiscoveryWeightData weightData;
                weightData.m_eHeroClass = eHeroClassType;
                weightData.m_iWeight = 0;
                if (CouldClaimHeroNow(eHeroClassType)) {
                    const auto* const pkMinEraInfo = pkHeroInfo->GetDiscoveryMinEraReference();
                    const bool bMinEraMet = !pkMinEraInfo ||
                        static_cast<int>(pkMinEraInfo->GetChronologyIndex()) <=
                            iCurrentEraChronologyIdx;
                    if (bMinEraMet) weightData.m_iWeight += 100;
                    if (weightData.m_iWeight > 0) {
                        const int iRandomVariance = Context::Globals::GetGame()->GetRandNum(
                            20, "[Player_Heroes::RebuildHeroDiscoveryOrder] Random Weight Variance");
                        weightData.m_iWeight += iRandomVariance - 10;
                    }
                }
                order.push_back(weightData);
            }

            eastl::sort(order.begin(), order.end(),
                [](const GameCore::Player::HeroDiscoveryWeightData& lhs,
                   const GameCore::Player::HeroDiscoveryWeightData& rhs) {
                    return lhs.m_iWeight > rhs.m_iWeight;
                });

            GameCore::Game::HeroesManager::Get().LogEvent(
                static_cast<GameCore::HeroClassTypes>(-1), m_pkParent->GetID(),
                String::Basic("Rebuilt Discovery Order"));
        }
    }
}

// Linux XP2 RVA 0x269c900
bool Heroes::CouldClaimHeroNow(GameCore::HeroClassTypes eHeroClassType) const {
    const auto& manager = Game::HeroesManager::Get();
    if (!manager.IsHeroClassValid(eHeroClassType)) return false;
    if (manager.GetHeroClaimPlayer(eHeroClassType) != GameCore::PlayerTypes::NO_PLAYER) return false;

    const auto* const pkHeroInfo = Definitions::GetHeroClassDefinitions().At(
        static_cast<unsigned int>(eHeroClassType));
    if (!pkHeroInfo) return false;

    const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(m_pkParent->GetID());
    const auto* const pkCreationProjectInfo = Definitions::GetProjectDefinitions().Find(
        pkHeroInfo->GetCreationProjectTypeHash());
    if (!pkCreationProjectInfo) return false;
    const auto* const pkUnitInfo = pkHeroInfo->GetUnitReference();
    if (!pkUnitInfo) return false;

    const GameCore::DomainTypes eDomain =
        Definition::Utility::NameToDomainType(pkUnitInfo->GetDomainHash());
    bool bDomainMet = eDomain == static_cast<GameCore::DomainTypes>(2);
    const auto* const pkDistrictInfo = pkCreationProjectInfo->GetPrereqDistrictReference();
    bool bDistrictMet = pkDistrictInfo == nullptr;
    for (const auto& kCity : kPlayer.GetCities()) {
        if (bDomainMet && bDistrictMet) break;
        if (pkDistrictInfo && kCity.GetDistricts().HasPrereqDistrict(
                static_cast<GameCore::DistrictTypes>(pkDistrictInfo->GetCollectionIndex())))
            bDistrictMet = true;
        if (eDomain != static_cast<GameCore::DomainTypes>(2) && kCity.CanBuildUnitsOfDomain(eDomain))
            bDomainMet = true;
    }
    return bDomainMet && bDistrictMet;
}

// Linux XP2 RVA 0x269cc40
void Heroes::DiscoverHeroOnEncounter(GameCore::HeroClassTypes eHeroClass) {
    if (m_pkParent->IsMajor() && !IsHeroDiscovered(eHeroClass)) {
        GameCore::Player::HeroDiscoverySourceData source;
        source.eSource = GameCore::HeroDiscoverySources::DISCOVERY_SOURCE_ENCOUNTER;
        SetHeroDiscovered(eHeroClass, true, source);
        Game::HeroesManager::Get().LogEvent(eHeroClass, m_pkParent->GetID(),
            String::Basic("Discovered by: Encounter"));
    }
}

// Linux XP2 RVA 0x269cd40
GameCore::HeroClassTypes Heroes::GoodyHutAttemptDiscoverHero(bool bForce) {
    if (!CanDiscoverHeroes()) return static_cast<GameCore::HeroClassTypes>(-1);

    if (m_pkParent->IsAI() && !AIAttemptDiscoverHero())
        return static_cast<GameCore::HeroClassTypes>(-1);

    GameCore::Game::Instance* const pkGame = Context::Globals::GetGame();
    bool bSuccess = false;
    if (bForce) {
        bSuccess = true;
    } else {
        FixedPoint iTotalChance(m_iGoodyHutDiscoveryChance.get());
        FixedPoint iChanceIncrement(
            Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_GOODY_HUT() < 0
                ? 0
                : Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_GOODY_HUT());
        iChanceIncrement = Rules::Economic::Get().AdjustForGameSpeedInverted(iChanceIncrement);
        iTotalChance += iChanceIncrement;
        m_iGoodyHutDiscoveryChance = iTotalChance.AsInt();

        if (m_iGoodyHutDiscoveryChance.get() >= 100) {
            bSuccess = true;
        } else {
            const int iRoll = pkGame->GetRandNum(
                100, "Rolling for chance to discover a Hero via Goody Hut");
            if (iRoll <= m_iGoodyHutDiscoveryChance.get()) bSuccess = true;
        }
    }

    if (!bSuccess) return static_cast<GameCore::HeroClassTypes>(-1);
    const GameCore::HeroClassTypes eDiscoveredHero = GetNextHeroClassDiscovery();
    if (eDiscoveredHero == static_cast<GameCore::HeroClassTypes>(-1))
        return static_cast<GameCore::HeroClassTypes>(-1);

    GameCore::Player::HeroDiscoverySourceData kSourceData;
    kSourceData.eSource = GameCore::HeroDiscoverySources::DISCOVERY_SOURCE_GOODY_HUT;
    SetHeroDiscovered(eDiscoveredHero, true, kSourceData);
    if (!bForce) m_iGoodyHutDiscoveryChance = 0;

    Game::HeroesManager::Get().LogEvent(eDiscoveredHero, m_pkParent->GetID(),
        String::Basic("Discovered by: Goody Hut"));
    return eDiscoveredHero;
}

// Linux XP2 RVA 0x269cf90
GameCore::HeroClassTypes Heroes::InfluenceCityStateAttemptDiscoverHero(
    GameCore::Player::Instance* pkToPlayer, bool bForce) {
    GameCore::HeroClassTypes eDiscoveredHero = static_cast<GameCore::HeroClassTypes>(-1);
    if (!pkToPlayer) return eDiscoveredHero;

    const GameCore::PlayerTypes eToPlayer = pkToPlayer->GetID();
    const int iPlayerIDX = static_cast<int>(eToPlayer);
    if (iPlayerIDX < 0 || iPlayerIDX > 63 || !CanDiscoverHeroes()) return eDiscoveredHero;
    if (m_pkParent->IsAI() && !AIAttemptDiscoverHero()) return eDiscoveredHero;

    GameCore::Game::Instance* const pkGame = Context::Globals::GetGame();
    bool bSuzerain = pkToPlayer->GetInfluence().GetSuzerain() == m_pkParent->GetID();
    if (bSuzerain) {
        const int iSuzerainPlayerIDX = static_cast<int>(pkToPlayer->GetID());
        if (iSuzerainPlayerIDX >= 0 &&
            iSuzerainPlayerIDX < static_cast<int>(m_aiPlayerSuzerainCount.get().size())) {
            int& iSuzerainCount = m_aiPlayerSuzerainCount.edit()[iSuzerainPlayerIDX];
            ++iSuzerainCount;
            bSuzerain = m_aiPlayerSuzerainCount.get()[iSuzerainPlayerIDX] == 1;
        } else {
            bSuzerain = false;
        }
    }

    bool bSuccess = bForce;
    if (!bForce) {
        FixedPoint xChance(0);
        if (bSuzerain) {
            if (Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_CITY_STATE_SUZERAIN() >= 0)
                xChance = Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_CITY_STATE_SUZERAIN();
            xChance = Rules::Economic::Get().AdjustForGameSpeedInverted(xChance);
        } else {
            FixedPoint xChanceIncrement(
                Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_CITY_STATE_INFLUENCE() >= 0
                    ? Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_CITY_STATE_INFLUENCE()
                    : 0);
            xChanceIncrement = Rules::Economic::Get().AdjustForGameSpeedInverted(xChanceIncrement);
            FixedPoint xTotalChance(m_aiPlayerInfluenceChances.get()[iPlayerIDX]);
            xTotalChance += xChanceIncrement;
            m_aiPlayerInfluenceChances.edit()[iPlayerIDX] = xTotalChance.AsInt();
            xChance = xTotalChance;
        }

        if (xChance >= FixedPoint(100)) {
            bSuccess = true;
        } else {
            const int iRoll = pkGame->GetRandNum(
                100, "Rolling for chance to discover a Hero when adding influence to a City State");
            bSuccess = xChance.AsInt() >= iRoll;
        }
    }

    if (!bSuccess) return eDiscoveredHero;
    eDiscoveredHero = GetNextHeroClassDiscovery();
    if (eDiscoveredHero == static_cast<GameCore::HeroClassTypes>(-1)) return eDiscoveredHero;

    GameCore::Player::HeroDiscoverySourceData kSourceData;
    kSourceData.eSource = bSuzerain
        ? GameCore::HeroDiscoverySources::DISCOVERY_SOURCE_CITY_STATE_SUZERAIN
        : GameCore::HeroDiscoverySources::DISCOVERY_SOURCE_CITY_STATE_INFLUENCE;
    kSourceData.iSourceID = static_cast<int>(pkToPlayer->GetID());
    SetHeroDiscovered(eDiscoveredHero, true, kSourceData);
    if (!bSuzerain && !bForce) m_aiPlayerInfluenceChances.edit()[iPlayerIDX] = 0;

    Game::HeroesManager::Get().LogEvent(eDiscoveredHero, m_pkParent->GetID(),
        String::Basic("Discovered by: Influence City State"));
    return eDiscoveredHero;
}

// Linux XP2 RVA 0x269d390
GameCore::HeroClassTypes Heroes::NewContinentAttemptDiscoverHero(
    GameCore::ContinentTypes eContinent, bool bForce) {
    if (!CanDiscoverHeroes())
        return static_cast<GameCore::HeroClassTypes>(-1);
    if (m_pkParent->IsAI() && !AIAttemptDiscoverHero())
        return static_cast<GameCore::HeroClassTypes>(-1);

    GameCore::Game::Instance* const pkGame = Context::Globals::GetGame();
    if (pkGame->GetCurrentGameTurn() < 2) return static_cast<GameCore::HeroClassTypes>(-1);

    bool bSuccess = bForce;
    if (!bForce) {
        FixedPoint iChance(Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_NEW_CONTINENT() < 0
            ? 0 : Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_NEW_CONTINENT());
        iChance = Rules::Economic::Get().AdjustForGameSpeedInverted(iChance);
        if (iChance >= FixedPoint(100)) {
            bSuccess = true;
        } else {
            const int iRoll = pkGame->GetRandNum(
                100, "Rolling for chance to discover a Hero via New Continent");
            bSuccess = iChance.AsInt() >= iRoll;
        }
    }

    if (!bSuccess) return static_cast<GameCore::HeroClassTypes>(-1);
    const GameCore::HeroClassTypes eDiscoveredHero = GetNextHeroClassDiscovery();
    if (eDiscoveredHero == static_cast<GameCore::HeroClassTypes>(-1))
        return static_cast<GameCore::HeroClassTypes>(-1);

    GameCore::Player::HeroDiscoverySourceData kSourceData;
    kSourceData.eSource = GameCore::HeroDiscoverySources::DISCOVERY_SOURCE_NEW_CONTINENT;
    kSourceData.iSourceID = static_cast<int>(eContinent);
    SetHeroDiscovered(eDiscoveredHero, true, kSourceData);
    Game::HeroesManager::Get().LogEvent(eDiscoveredHero, m_pkParent->GetID(),
        String::Basic("Discovered by: New Continent"));
    return eDiscoveredHero;
}

// Linux XP2 RVA 0x269d590
GameCore::HeroClassTypes Heroes::NaturalWonderAttemptDiscoverHero(
    GameCore::FeatureTypes eNaturalWonderFeature, bool bForce) {
    if (!CanDiscoverHeroes()) return static_cast<GameCore::HeroClassTypes>(-1);
    if (m_pkParent->IsAI() && !AIAttemptDiscoverHero())
        return static_cast<GameCore::HeroClassTypes>(-1);

    GameCore::Game::Instance* const pkGame = Context::Globals::GetGame();
    bool bSuccess = bForce;
    if (!bForce) {
        FixedPoint iChance(Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_NATURAL_WONDER() < 0
            ? 0 : Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_NATURAL_WONDER());
        iChance = Rules::Economic::Get().AdjustForGameSpeedInverted(iChance);
        if (iChance >= FixedPoint(100)) {
            bSuccess = true;
        } else {
            const int iRoll = pkGame->GetRandNum(
                100, "Rolling for chance to discover a Hero via Natural Wonder");
            bSuccess = iChance.AsInt() >= iRoll;
        }
    }

    if (!bSuccess) return static_cast<GameCore::HeroClassTypes>(-1);
    const GameCore::HeroClassTypes eDiscoveredHero = GetNextHeroClassDiscovery();
    if (eDiscoveredHero == static_cast<GameCore::HeroClassTypes>(-1))
        return static_cast<GameCore::HeroClassTypes>(-1);

    GameCore::Player::HeroDiscoverySourceData kSourceData;
    kSourceData.eSource = GameCore::HeroDiscoverySources::DISCOVERY_SOURCE_NATURAL_WONDER;
    kSourceData.iSourceID = static_cast<int>(eNaturalWonderFeature);
    SetHeroDiscovered(eDiscoveredHero, true, kSourceData);
    Game::HeroesManager::Get().LogEvent(eDiscoveredHero, m_pkParent->GetID(),
        String::Basic("Discovered by: Natural Wonder"));
    return eDiscoveredHero;
}

// Linux XP2 RVA 0x269d790
void Heroes::RegisterClaimData(GameCore::HeroClassTypes eHeroClassType) {
    HeroClaimData data;
    data.m_eHeroClass = eHeroClassType;
    data.m_iClaimTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    data.m_eClaimEra = GetCurrentEra();
    data.m_eLastAppearanceEra = data.m_eClaimEra;
    m_aeHeroClaims.edit().push_back(data);
}

// Linux XP2 RVA 0x269d7f0
bool Heroes::CanAIClaimHeroNow(GameCore::HeroClassTypes eHeroClassType) const {
    if (!m_pkParent->IsAI()) return true;

    const auto& claims = m_aeHeroClaims.get();
    if (claims.size() == 0) return true;

    const GameCore::Player::HeroClaimData& kLastClaimData = claims.back();
    const GameCore::EraTypes eCurrentEra = GetCurrentEra();
    if (kLastClaimData.m_eClaimEra != eCurrentEra) {
        FixedPoint xMinTurns(
            Context::Globals::GetParameters()->HERO_AI_CLAIM_MIN_TURN_INTERVAL_STANDARD() < 0
                ? 0
                : Context::Globals::GetParameters()->HERO_AI_CLAIM_MIN_TURN_INTERVAL_STANDARD());
        xMinTurns = Rules::Economic::Get().AdjustForGameSpeed(xMinTurns);

        const int iCurrentGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        if (iCurrentGameTurn - kLastClaimData.m_iClaimTurn >= xMinTurns.AsInt()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x269d8e0
void Heroes::SetHeroLastAppearanceEra(GameCore::HeroClassTypes eHeroClassType,
                                     GameCore::EraTypes eEraType) {
    auto& claims = m_aeHeroClaims.edit();
    for (auto& claim : claims) {
        if (claim.m_eHeroClass == eHeroClassType) {
            claim.m_eLastAppearanceEra = eEraType;
            break;
        }
    }
}

// Linux XP2 RVA 0x269d940
GameCore::EraTypes Heroes::GetHeroLastAppearanceEra(GameCore::HeroClassTypes eHeroClassType) const {
    const auto& claims = m_aeHeroClaims.get();
    for (const auto& claim : claims) {
        if (claim.m_eHeroClass == eHeroClassType) return claim.m_eLastAppearanceEra;
    }
    return static_cast<GameCore::EraTypes>(-1);
}

// Linux XP2 RVA 0x269d990
bool Heroes::IsHeroUnitAlive(GameCore::HeroClassTypes eHeroClassType) const {
    if (eHeroClassType == static_cast<GameCore::HeroClassTypes>(-1)) return false;
    for (const auto& unit : m_pkParent->GetUnits()) {
        if (unit.GetHero().GetClass() == eHeroClassType) return true;
    }
    return false;
}

// Linux XP2 RVA 0x269da70
void Heroes::OnPlayerPropertyChanged(const GameCore::Player::Instance* pkPlayer,
                                     uint uiKey, int iDelta) {
    if (pkPlayer->GetID() != m_pkParent->GetID() || uiKey != 0x625f6199u)
        return;

    for (const auto& kUnit : m_pkParent->GetUnits()) {
        if (!kUnit.IsHero()) continue;

        const int iBaseLifespan = Rules::Units::Shared::Instance::GetUnitBaseLifespan(kUnit.GetType());
        const FixedPoint xLifespanDelta = FixedPoint(iBaseLifespan).ScaleByPercentage(
            FixedPoint(iDelta), nullptr);
        GameCore::Unit::Instance* pkEditUnit = GameCore::Unit::CManager::EditUnit(kUnit.GetComponentID());
        const int iCurLifespan = static_cast<int>(pkEditUnit->GetDynamicProperties().GetVariant(0xb16c65f9u));
        if (iCurLifespan == 0) continue;

        const int iNewLifespan = iCurLifespan + xLifespanDelta.AsInt();
        pkEditUnit->EditDynamicProperties().SetVariant(0xb16c65f9u, iNewLifespan);
        Context::Globals::GetGame()->GetSignals().OnUnitPropertyChanged.Dispatch(pkEditUnit, 0xb16c65f9u);
        Reporting::Event::Send(Reporting::Event::Type(0xbba42db5u), pkEditUnit->GetComponentID(),
                              static_cast<int>(uiKey));
    }
}

// Linux XP2 RVA 0x269dc40
void Heroes::OnCityPropertyChanged(const GameCore::City::Instance* pkCity,
                                   uint uiKey, int iDelta) {
    if (pkCity->GetOwner() != m_pkParent->GetID() || uiKey != 0xabe36d13u)
        return;

    const GameCore::Game::HeroesManager& kHeroesManager = Game::HeroesManager::Get();
    for (const auto& kUnit : m_pkParent->GetUnits()) {
        if (!kUnit.IsHero()) continue;

        const GameCore::HeroClassTypes eHeroClass =
            Game::HeroesManager::GetUnitHeroClassType(kUnit.GetType());
        if (eHeroClass == static_cast<GameCore::HeroClassTypes>(-1)) continue;
        if (kHeroesManager.GetHeroOriginCityID(eHeroClass) != pkCity->GetComponentID()) continue;

        const int iBaseLifespan = Rules::Units::Shared::Instance::GetUnitBaseLifespan(kUnit.GetType());
        const FixedPoint xLifespanDelta = FixedPoint(iBaseLifespan).ScaleByPercentage(
            FixedPoint(iDelta), nullptr);
        GameCore::Unit::Instance* pkEditUnit = GameCore::Unit::CManager::EditUnit(kUnit.GetComponentID());
        const int iCurLifespan = static_cast<int>(pkEditUnit->GetDynamicProperties().GetVariant(0xb16c65f9u));
        if (iCurLifespan == 0) continue;

        const int iNewLifespan = iCurLifespan + xLifespanDelta.AsInt();
        pkEditUnit->EditDynamicProperties().SetVariant(0xb16c65f9u, iNewLifespan);
        Context::Globals::GetGame()->GetSignals().OnUnitPropertyChanged.Dispatch(pkEditUnit, 0xb16c65f9u);
        Reporting::Event::Send(Reporting::Event::Type(0xbba42db5u), pkEditUnit->GetComponentID(),
                              static_cast<int>(uiKey));
    }
}

// Linux XP2 RVA 0x269de80
void Heroes::OnBuildingConstructed(GameCore::City::Instance* pkCity,
                                   GameCore::BuildingTypes eBuilding, int, bool) {
    if (pkCity->GetOwner() != m_pkParent->GetID() ||
        eBuilding == static_cast<GameCore::BuildingTypes>(-1) ||
        m_eDiscoverHeroProject == ProjectTypes::NO_PROJECT)
        return;

    const auto* project = Definitions::GetProjectDefinitions().At(
        static_cast<unsigned int>(m_eDiscoverHeroProject));
    if (!project) return;
    const auto* building = project->GetRequiredBuildingReference();
    if (!building || building->GetCollectionIndex() != static_cast<unsigned int>(eBuilding)) return;
    RefreshHeroDiscoveryProject();
}

// Linux XP2 RVA 0x265b010
GameCore::Player::HeroDiscoveryWeightArray Heroes::GetDiscoveryOrder() const {
    return m_aeHeroDiscoveryOrder.get();
}

// Linux XP2 RVA 0x269be30
void Heroes::UnsubscribeFromSignals() {
    m_kOnPlayerInitialized.Unsubscribe();
    m_kOnPlayerPropertyChanged.Unsubscribe();
    m_kOnCityPropertyChanged.Unsubscribe();
    m_kOnBuildingConstructed.Unsubscribe();
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x269be70
void GameCore::Player::Heroes::DoTurn() {}

namespace GameCore::Player {

// Linux XP2 RVA 0x269bb60
bool Heroes::IsAllowedToUse() const {
    return Game::HeroesManager::Get().IsAllowedToUse(m_pkParent->GetID());
}

// Linux XP2 RVA 0x269c320
bool Heroes::CanDiscoverHeroes() const {
    return IsAllowedToUse() && m_aeHeroDiscoveryOrder.get().size() != 0;
}

// Linux XP2 RVA 0x269da30
void Heroes::OnPlayerInitialized(GameCore::Player::Instance * pkPlayer) {
    if (pkPlayer && pkPlayer == m_pkParent && IsAllowedToUse() &&
        m_aeHeroDiscoveryOrder.get().size() == 0)
        RebuildHeroDiscoveryOrder();
}

// Linux XP2 RVA 0x269c290
void Heroes::RefreshHeroDiscoveryProject() {
    if (m_eDiscoverHeroProject == ProjectTypes::NO_PROJECT) return;
    if (!CanDiscoverHeroes()) {
        Context::Globals::EditPlayer(m_pkParent->GetID()).RemoveSpecialAllowedProject(m_eDiscoverHeroProject);
    } else if (!Context::Globals::GetPlayer(m_pkParent->GetID()).GetSpecialAllowedProject(m_eDiscoverHeroProject)) {
        Context::Globals::EditPlayer(m_pkParent->GetID()).AddSpecialAllowedProject(m_eDiscoverHeroProject);
    }
}

// Linux XP2 RVA 0x269bdb0
void Heroes::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    m_abHeroesDiscovered.edit().clear();
    m_aiPlayerInfluenceChances.edit().clear();
    m_aiPlayerSuzerainCount.edit().clear();
    m_aeHeroDiscoveryOrder.edit().clear();
    m_aeHeroClaims.edit().clear();
    UnsubscribeFromSignals();
}

} // namespace GameCore::Player
