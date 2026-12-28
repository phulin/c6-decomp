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
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "au/GameCore/Player/Heroes.cpp.h"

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
    Reporting::Notification::Send(m_pkParent->GetID(), 0x6dc4c5fau,
                                  message, summary, variables);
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

































} // namespace GameCore::Player



namespace GameCore::Player {











} // namespace GameCore::Player

#include "AutoVariableBodies.hpp"

namespace GameCore::Player {

}
