#pragma once
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Governor/Instance.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "Localization/String.hpp"
#include "GameCore/Player/GovernorID.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Governor/GrievanceScores.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/Governor/InstanceEstablished.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "String/Functions.hpp"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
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
inline const int Instance::GetNeutralizedTurns() const {
    auto& player = GameCore::Context::Globals::GetPlayer(m_eOwningPlayer);
    const auto& governors = GameCore::Player::Governors::Edit(player);
    if (m_iNeutralizedTurns > 0)
        return m_iNeutralizedTurns;
    return governors.GetNeutralizedIndefinitely() ? 99 : 0;
}
}
namespace GameCore::Governor {
inline void Instance::EditIdentityPressureDomesticOncePerCity(int delta) {
    m_iDomesticIdentityPressureOncePerCity += delta;
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xcb6c9e05u),
                                     static_cast<int>(GetOwner()),
                                     static_cast<int>(GetType()));
}
}
namespace GameCore::Governor {
inline void Instance::EditIdentityPressureForeignOncePerCity(int delta) {
    m_iForeignIdentityPressureOncePerCity += delta;
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xcb6c9e05u),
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
