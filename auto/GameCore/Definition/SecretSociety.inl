#pragma once
#include "GameCore/Definition/SecretSociety.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::SecretSociety::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::SecretSociety::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::SecretSociety::SetDiscoverAtBarbarianCampBaseChance(int32 discoverAtBarbarianCampBaseChance) {
    this->m_DiscoverAtBarbarianCampBaseChance = discoverAtBarbarianCampBaseChance;
}
inline void GameCore::Definition::SecretSociety::SetDiscoverAtCityStateBaseChance(int32 discoverAtCityStateBaseChance) {
    this->m_DiscoverAtCityStateBaseChance = discoverAtCityStateBaseChance;
}
inline void GameCore::Definition::SecretSociety::SetDiscoverAtGoodyHutBaseChance(int32 discoverAtGoodyHutBaseChance) {
    this->m_DiscoverAtGoodyHutBaseChance = discoverAtGoodyHutBaseChance;
}
inline void GameCore::Definition::SecretSociety::SetDiscoverAtNaturalWonderBaseChance(int32 discoverAtNaturalWonderBaseChance) {
    this->m_DiscoverAtNaturalWonderBaseChance = discoverAtNaturalWonderBaseChance;
}
inline int32 GameCore::Definition::SecretSociety::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::SecretSociety::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::SecretSociety::GetTypeHash() const {
    return m_SecretSocietyTypeHash;
}
inline int32 GameCore::Definition::SecretSociety::GetDiscoverAtNaturalWonderBaseChance() const {
    return m_DiscoverAtNaturalWonderBaseChance;
}
inline int32 GameCore::Definition::SecretSociety::GetDiscoverAtBarbarianCampBaseChance() const {
    return m_DiscoverAtBarbarianCampBaseChance;
}
inline int32 GameCore::Definition::SecretSociety::GetDiscoverAtCityStateBaseChance() const {
    return m_DiscoverAtCityStateBaseChance;
}
inline int32 GameCore::Definition::SecretSociety::GetDiscoverAtGoodyHutBaseChance() const {
    return m_DiscoverAtGoodyHutBaseChance;
}
namespace GameCore::Definition {
inline void SecretSociety::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}
}
namespace GameCore::Definition {
inline void SecretSociety::SetDiscoveryText(const char * discoveryText) {
    if (discoveryText) m_DiscoveryText = discoveryText;
    else m_DiscoveryText.Empty();
}
}
namespace GameCore::Definition {
inline void SecretSociety::SetGovernorType(const char * governorType) {
    if (governorType) m_GovernorType = governorType;
    else m_GovernorType.Clear();
}
}
namespace GameCore::Definition {
inline void SecretSociety::SetIconString(const char * iconString) {
    if (iconString) m_IconString = iconString;
    else m_IconString.Empty();
}
}
namespace GameCore::Definition {
inline void SecretSociety::SetMembershipText(const char * membershipText) {
    if (membershipText) m_MembershipText = membershipText;
    else m_MembershipText.Empty();
}
}
namespace GameCore::Definition {
inline void SecretSociety::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void SecretSociety::SetSecretSocietyType(const char * secretSocietyType) {
    if (secretSocietyType) {
        m_SecretSocietyType = secretSocietyType;
        m_SecretSocietyTypeHash = GameCore::Utilities::MakeHash(secretSocietyType);
    } else {
        m_SecretSocietyType.Empty();
        m_SecretSocietyTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void SecretSociety::SetSmallIcon(const char * smallIcon) {
    if (smallIcon) m_SmallIcon = smallIcon;
    else m_SmallIcon.Empty();
}
}
namespace GameCore::Definition {
inline void SecretSociety::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * SecretSociety::GetTypeName() const {
    return m_SecretSocietyType.c_str();
}
}
namespace GameCore::Definition {
inline void SecretSociety::SetGovernorReference(const GameCore::Definition::Governor * governorReference) { m_GovernorReference = governorReference; }
}
namespace GameCore::Definition {
inline const char * SecretSociety::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Governor * SecretSociety::GetGovernorReference() const { return m_GovernorReference; }
}
namespace GameCore::Definition {
inline SecretSociety::~SecretSociety() = default;
}
