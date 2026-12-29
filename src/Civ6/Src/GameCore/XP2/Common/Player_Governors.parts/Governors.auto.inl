#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorCannotAssign.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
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
