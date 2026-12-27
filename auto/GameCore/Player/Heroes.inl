#pragma once
#include "GameCore/Player/Heroes.hpp"
#include "FAutoVariableAccess.inl"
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
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Player {
inline void Heroes::Initialize(GameCore::Player::Instance* pkPlayer) {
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
}
namespace GameCore::Player {
inline bool Heroes::IsHeroDiscovered(GameCore::HeroClassTypes eHeroClass) const {
    const GameCore::HeroClassTypes index = Types::GetIndex(eHeroClass);
    return index != static_cast<GameCore::HeroClassTypes>(-1) &&
        m_abHeroesDiscovered.get()[static_cast<unsigned int>(index)];
}
}
namespace GameCore::Player {
inline GameCore::HeroClassTypes Heroes::GetNextHeroClassDiscovery() const {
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
}
namespace GameCore::Player {
inline int Heroes::GetHeroTotalLifespanMod(GameCore::HeroClassTypes eHeroClass) const {
    int result = static_cast<int>(m_pkParent->GetDynamicProperties().GetVariant(0x625f6199u));
    const auto origin = Game::HeroesManager::Get().GetHeroOriginCityID(eHeroClass);
    if (origin.IsValid() && origin.GetOwner() == m_pkParent->GetID()) {
        const auto* city = m_pkParent->GetCities().Find(origin.GetID());
        if (city)
            result += static_cast<int>(city->GetDynamicProperties().GetVariant(0xabe36d13u));
    }
    return result;
}
}
namespace GameCore::Player {
inline GameCore::EraTypes Heroes::GetCurrentEra() const {
    const GameCore::EraTypes era = Game::Eras::Get().GetCurrentEra();
    if (era == GameCore::EraTypes::NO_ERA || era == static_cast<GameCore::EraTypes>(0))
        return Rules::Era::Get().GetFirstEra();
    return era;
}
}
namespace GameCore::Player {
inline void Heroes::DiscoverHeroOnEncounter(GameCore::HeroClassTypes eHeroClass) {
    if (m_pkParent->IsMajor() && !IsHeroDiscovered(eHeroClass)) {
        GameCore::Player::HeroDiscoverySourceData source;
        source.eSource = GameCore::HeroDiscoverySources::DISCOVERY_SOURCE_ENCOUNTER;
        SetHeroDiscovered(eHeroClass, true, source);
        Game::HeroesManager::Get().LogEvent(eHeroClass, m_pkParent->GetID(),
            String::Basic("Discovered by: Encounter"));
    }
}
}
namespace GameCore::Player {
inline void Heroes::RegisterClaimData(GameCore::HeroClassTypes eHeroClassType) {
    HeroClaimData data;
    data.m_eHeroClass = eHeroClassType;
    data.m_iClaimTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    data.m_eClaimEra = GetCurrentEra();
    data.m_eLastAppearanceEra = data.m_eClaimEra;
    m_aeHeroClaims.edit().push_back(data);
}
}
namespace GameCore::Player {
inline bool Heroes::CanAIClaimHeroNow(GameCore::HeroClassTypes eHeroClassType) const {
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
}
namespace GameCore::Player {
inline void Heroes::SetHeroLastAppearanceEra(GameCore::HeroClassTypes eHeroClassType,
                                     GameCore::EraTypes eEraType) {
    auto& claims = m_aeHeroClaims.edit();
    for (auto& claim : claims) {
        if (claim.m_eHeroClass == eHeroClassType) {
            claim.m_eLastAppearanceEra = eEraType;
            break;
        }
    }
}
}
namespace GameCore::Player {
inline GameCore::EraTypes Heroes::GetHeroLastAppearanceEra(GameCore::HeroClassTypes eHeroClassType) const {
    const auto& claims = m_aeHeroClaims.get();
    for (const auto& claim : claims) {
        if (claim.m_eHeroClass == eHeroClassType) return claim.m_eLastAppearanceEra;
    }
    return static_cast<GameCore::EraTypes>(-1);
}
}
namespace GameCore::Player {
inline bool Heroes::IsHeroUnitAlive(GameCore::HeroClassTypes eHeroClassType) const {
    if (eHeroClassType == static_cast<GameCore::HeroClassTypes>(-1)) return false;
    for (const auto& unit : m_pkParent->GetUnits()) {
        if (unit.GetHero().GetClass() == eHeroClassType) return true;
    }
    return false;
}
}
namespace GameCore::Player {
inline void Heroes::OnBuildingConstructed(GameCore::City::Instance* pkCity,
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
}
namespace GameCore::Player {
inline GameCore::Player::HeroDiscoveryWeightArray Heroes::GetDiscoveryOrder() const {
    return m_aeHeroDiscoveryOrder.get();
}
}
inline void GameCore::Player::Heroes::DoTurn() {}
namespace GameCore::Player {
inline bool Heroes::CanDiscoverHeroes() const {
    return IsAllowedToUse() && m_aeHeroDiscoveryOrder.get().size() != 0;
}
}
namespace GameCore::Player {
inline void Heroes::OnPlayerInitialized(GameCore::Player::Instance * pkPlayer) {
    if (pkPlayer && pkPlayer == m_pkParent && IsAllowedToUse() &&
        m_aeHeroDiscoveryOrder.get().size() == 0)
        RebuildHeroDiscoveryOrder();
}
}
namespace GameCore::Player {
inline void Heroes::RefreshHeroDiscoveryProject() {
    if (m_eDiscoverHeroProject == ProjectTypes::NO_PROJECT) return;
    if (!CanDiscoverHeroes()) {
        Context::Globals::EditPlayer(m_pkParent->GetID()).RemoveSpecialAllowedProject(m_eDiscoverHeroProject);
    } else if (!Context::Globals::GetPlayer(m_pkParent->GetID()).GetSpecialAllowedProject(m_eDiscoverHeroProject)) {
        Context::Globals::EditPlayer(m_pkParent->GetID()).AddSpecialAllowedProject(m_eDiscoverHeroProject);
    }
}
}
