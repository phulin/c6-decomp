#pragma once
#include "GameCore/Player/Governors.hpp"
#include "FAutoVariableAccess.inl"
#include "c6elems.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Governor/Instance.inl"
#include "GameCore/Context/Logging.inl"
#include "Types/Vector.inl"
#include "String/BasicT.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Processor.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Manager.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/IInstance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/ParentPtr.inl"
#include "RecycledIDContainer.inl"
#include "AutoVariable/Functions.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorPromotionReference.hpp"
#include "GameCore/Definition/GovernorReference.hpp"
#include "GameCore/Definition/GovernorCannotAssign.hpp"
#include "GameCore/Definition/GovernorPromotionCondition.hpp"
#include "GameCore/Definition/GovernorReplace.hpp"
#include "GameCore/Definition/Governor_XP2.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "Localization/Functions.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
namespace GameCore::Player {
inline GameCore::Player::Governors::const_iterator Governors::begin() const {
    return m_aPlayerGovernors.begin();
}
}
namespace GameCore::Player {
inline GameCore::Player::Governors::const_iterator Governors::end() const {
    return m_aPlayerGovernors.end();
}
}
namespace GameCore::Player {
inline const GameCore::Player::GovernorList & Governors::GetGovernors() const {
    return m_aPlayerGovernors;
}
}
namespace GameCore::Player {
inline void Governors::SetTargetGovernor(GameCore::GovernorTypes eGovernor) {
    m_eFavoredGovernor = eGovernor;
}
}
namespace GameCore::Player {
inline void Governors::ChangeDiplomaticFavor(int iDelta) {
    m_iDiplomaticFavor += iDelta;
}
}
namespace GameCore::Player {
inline const int Governors::GetGovernorPoints() const {
    return m_iGovernorPoints.get();
}
}
namespace GameCore::Player {
inline bool Governors::HasTitleBeenConsidered() const {
    return m_bTitleConsidered.get();
}
}
namespace GameCore::Player {
inline const int Governors::GetNumGovernors() const {
    return m_aPlayerGovernors.Size();
}
}
namespace GameCore::Player {
inline bool Governors::GetNeutralizedIndefinitely() const {
    return m_iNeutralizedIndefinitely.get() > 0;
}
}
namespace GameCore::Player {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Governors::ChangeNeutralizedIndefinitely(int delta) {
    auto& count = m_iNeutralizedIndefinitely.edit();
    count = static_cast<int>(static_cast<unsigned>(count) + delta);
    for (auto itr = m_aPlayerGovernors.Begin(); itr != m_aPlayerGovernors.End(); ++itr) {
        Reporting::Event::Send(0xcb6c9e05u,
            static_cast<int>(m_pPlayer->GetID()), static_cast<int>(itr->GetType()));
    }
}
}
inline void GameCore::Player::Governors::Uninitialize() {
}
namespace GameCore::Player {
inline bool Governors::IsGovernorEstablished(GameCore::Governor::Instance * governor) {
    return governor && governor->IsEstablished();
}
}
namespace GameCore::Player {
inline GameCore::GovernorTypes Governors::GetTargetGovernor() {
    return m_eFavoredGovernor.get();
}
}
namespace GameCore::Player {
inline int Governors::GetDiplomaticFavor() {
    return m_iDiplomaticFavor.get();
}
}
namespace GameCore::Player {
inline bool Governors::HaveIdleGovernors() const {
    const int cities = static_cast<int>(m_pPlayer->GetCities().GetCount());
    int assigned = 0;
    bool idle = false;
    auto envoy = GovernorTypes::NO_GOVERNOR;
    for (auto it = m_aPlayerGovernors.Begin(); it != m_aPlayerGovernors.End(); ++it) {
        if (const auto* city = it->GetAssignedCity()) {
            const auto owner = city->GetOwner();
            if (owner == m_pPlayer->GetID()) ++assigned;
        } else if (it->GetNeutralizedTurns() <= 0) {
            idle = true;
            if (it->IsGovernCityState()) envoy = it->GetType();
        }
    }
    if (idle && cities > assigned) return true;
    if (envoy == GovernorTypes::NO_GOVERNOR) return false;
    for (auto* const& minor : Manager::GetInstance().GetAliveMinors()) {
        if (!minor->GetInfluence().CanReceiveInfluence() ||
            !m_pPlayer->GetDiplomacy().HasMet(minor->GetID())) continue;
        for (const auto& city : minor->GetCities())
            if (CanAssignGovernor(envoy, city.GetComponentID(), nullptr)) return true;
    }
    return false;
}
}
namespace GameCore::Player {
inline bool Governors::IsAwareOfSecretSociety(GameCore::SecretSocietyTypes eSecretSociety) const {
    return GameCore::Game::SecretSocietyManager::Get().IsAware(m_pPlayer->GetID(), eSecretSociety);
}
}
namespace GameCore::Player {
inline GameCore::SecretSocietyTypes Governors::GetSecretSociety() const {
    return GameCore::Game::SecretSocietyManager::Get().GetSocietyMembership(m_pPlayer->GetID());
}
}
namespace GameCore::Player {
inline const bool Governors::CanPromoteGovernor(GameCore::GovernorTypes eGovernor) const {
    if (!CanPromote()) return false;
    const GameCore::Definition::Governor * const pkGovernorInfo =
        Definitions::GetGovernorDefinitions().Find(static_cast<uint>(eGovernor));
    if (!pkGovernorInfo) return false;
    for (const auto & promotion : pkGovernorInfo->GetPromotionCollection()) {
        if (promotion && CanEarnPromotion(eGovernor,
            static_cast<GameCore::GovernorPromotionTypes>(promotion->GetCollectionIndex()))) return true;
    }
    return false;
}
}
