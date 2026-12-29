#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Reconstruction/src/GameCore/Governor/GrievanceScores.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/InstanceEstablished.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
inline void GameCore::Governor::Instance::SetID(int value) { this->m_iGovernorID = value; }
inline void GameCore::Governor::Instance::SetType(GameCore::GovernorTypes value) { this->m_eGovernorType = value; }
inline void GameCore::Governor::Instance::SetOwner(GameCore::PlayerTypes value) { this->m_eOwningPlayer = value; }
inline void GameCore::Governor::Instance::SetGovernCityState(bool value) { this->m_bGovernCityState = value; }
inline void GameCore::Governor::Instance::SetAssignToMajorCiv(bool value) { this->m_bAssignToMajor = value; }
inline void GameCore::Governor::Instance::ChangeAlliancePoints(int value) { this->m_iAlliancePoints += value; }
inline void GameCore::Governor::Instance::ChangeIgnoreIdentityPressure(int value) { this->m_iIgnoreIdentityPressure += value; }
inline int GameCore::Governor::Instance::GetFeatureNoImprovementAppealModifier() const { return m_iFeatureNoImprovementAppealModifier; }
inline void GameCore::Governor::Instance::ChangeFeatureNoImprovementAppealModifier(int value) { this->m_iFeatureNoImprovementAppealModifier += value; }
inline void GameCore::Governor::Instance::ChangePreventStructuralDamage(int value) { this->m_iPreventStructuralDamage += value; }
inline int GameCore::Governor::Instance::GetResourcePowerProvidedChange() const { return m_iResourcePowerProvidedChange; }
inline void GameCore::Governor::Instance::ChangeResourcePowerProvidedChange(int value) { this->m_iResourcePowerProvidedChange += value; }
inline void GameCore::Governor::Instance::ChangeFaithPurchaseDistricts(int value) { this->m_iFaithPurchaseDistricts += value; }
inline int GameCore::Governor::Instance::GetExtraHeal() const { return m_iExtraHeal; }
inline void GameCore::Governor::Instance::ChangeExtraHeal(int value) { this->m_iExtraHeal += value; }
namespace GameCore::Governor {
inline const int Instance::GetID() const {
    return m_iGovernorID;
}
}
namespace GameCore::Governor {
inline const ::String::Basic Instance::GetName() const {
    return m_sGovernorName;
}
}
namespace GameCore::Governor {
inline void Instance::SetName(::String::Basic sName) {
    m_sGovernorName = sName;
}
}
namespace GameCore::Governor {
inline const GameCore::Player::CityID Instance::GetAssignedCityID() const {
    return m_AssignedCityID;
}
}
namespace GameCore::Governor {
inline void Instance::SetAssignedCityID(GameCore::Player::CityID cityID) {
    m_AssignedCityID = cityID;
}
}
namespace GameCore::Governor {
inline const GameCore::PlayerTypes Instance::GetOwner() const {
    return m_eOwningPlayer;
}
}
namespace GameCore::Governor {
inline const GameCore::Player::GovernorID Instance::GetComponentID() const {
    return Player::GovernorID(m_eOwningPlayer, m_iGovernorID);
}
}
namespace GameCore::Governor {
inline const bool Instance::IsGovernCityState() const {
    return m_bGovernCityState;
}
}
namespace GameCore::Governor {
inline const bool Instance::CanAssignToMajorCiv() const {
    return m_bAssignToMajor;
}
}
namespace GameCore::Governor {
inline void Instance::SetPromotion(GameCore::GovernorPromotionTypes ePromotion) {
    m_abPromotionsEarned[static_cast<int>(ePromotion)] = true;
}
}
namespace GameCore::Governor {
inline const int Instance::GetIdentityPressureDomestic() const {
    return m_iDomesticIdentityPressure;
}
}
namespace GameCore::Governor {
inline const int Instance::GetIdentityPressureForeign() const {
    return m_iForeignIdentityPressure;
}
}
namespace GameCore::Governor {
inline const int Instance::GetIdentityPressureDomesticOncePerCity() const {
    return m_iDomesticIdentityPressureOncePerCity;
}
}
namespace GameCore::Governor {
inline const int Instance::GetIdentityPressureForeignOncePerCity() const {
    return m_iForeignIdentityPressureOncePerCity;
}
}
namespace GameCore::Governor {
inline const int Instance::GetAlliancePoints() const {
    return m_iAlliancePoints;
}
}
namespace GameCore::Governor {
inline bool Instance::GetIgnoreIdentityPressure() const {
    return m_iIgnoreIdentityPressure > 0;
}
}
namespace GameCore::Governor {
inline bool Instance::GetPreventStructuralDamage() const {
    return m_iPreventStructuralDamage > 0;
}
}
namespace GameCore::Governor {
inline bool Instance::GetCanFaithPurchaseDistricts() const {
    return m_iFaithPurchaseDistricts > 0;
}
}
namespace GameCore::Governor {
inline void Instance::ClearAssignedCityID() {
    m_AssignedCityID.Reset();
}
}
namespace GameCore::Governor {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Instance::EditIdentityPressureDomesticOncePerCity(int delta) {
    m_iDomesticIdentityPressureOncePerCity += delta;
    GameCore::Reporting::Event::Send(0xcb6c9e05u,
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}
}
namespace GameCore::Governor {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Instance::EditIdentityPressureForeignOncePerCity(int delta) {
    m_iForeignIdentityPressureOncePerCity += delta;
    GameCore::Reporting::Event::Send(0xcb6c9e05u,
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}
}
namespace GameCore::Governor {
inline const int Instance::GetIdentityPerTitle() const {
    return m_iIdentityPerTitle;
}
}
namespace GameCore::Governor {
inline void Instance::Uninitialize() {
    m_EstablishedCities.clear();
    m_abPromotionsEarned.clear();
    m_aGrievanceScore.clear();
}
}
namespace GameCore::Governor {
inline void Instance::ResetTurnsOnSite(const GameCore::Player::CityID cityID) {
    if (!cityID.IsValid())
        return;
    auto it = m_EstablishedCities.find(cityID);
    const auto end = m_EstablishedCities.end();
    if (it == end)
        m_EstablishedCities[cityID] = 0;
    it->second = 0;
}
}
