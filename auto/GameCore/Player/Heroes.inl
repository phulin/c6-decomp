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
inline void Heroes::UnsubscribeFromSignals() {
    m_kOnPlayerInitialized.Unsubscribe();
    m_kOnPlayerPropertyChanged.Unsubscribe();
    m_kOnCityPropertyChanged.Unsubscribe();
    m_kOnBuildingConstructed.Unsubscribe();
}
}
