#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/SecretSociety.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2118ee0
uint32 GameCore::Definition::SecretSociety::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x226e370
void GameCore::Definition::SecretSociety::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226e380
void GameCore::Definition::SecretSociety::SetDiscoverAtBarbarianCampBaseChance(int32 discoverAtBarbarianCampBaseChance) {
    this->m_DiscoverAtBarbarianCampBaseChance = discoverAtBarbarianCampBaseChance;
}

// Linux XP2 RVA 0x226e390
void GameCore::Definition::SecretSociety::SetDiscoverAtCityStateBaseChance(int32 discoverAtCityStateBaseChance) {
    this->m_DiscoverAtCityStateBaseChance = discoverAtCityStateBaseChance;
}

// Linux XP2 RVA 0x226e3a0
void GameCore::Definition::SecretSociety::SetDiscoverAtGoodyHutBaseChance(int32 discoverAtGoodyHutBaseChance) {
    this->m_DiscoverAtGoodyHutBaseChance = discoverAtGoodyHutBaseChance;
}

// Linux XP2 RVA 0x226e3b0
void GameCore::Definition::SecretSociety::SetDiscoverAtNaturalWonderBaseChance(int32 discoverAtNaturalWonderBaseChance) {
    this->m_DiscoverAtNaturalWonderBaseChance = discoverAtNaturalWonderBaseChance;
}

// Linux XP2 RVA 0x2295350
int32 GameCore::Definition::SecretSociety::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2304480
void GameCore::Definition::SecretSociety::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x23049a0
uint32 GameCore::Definition::SecretSociety::GetTypeHash() const {
    return m_SecretSocietyTypeHash;
}

// Linux XP2 RVA 0x2dcec30
int32 GameCore::Definition::SecretSociety::GetDiscoverAtNaturalWonderBaseChance() const {
    return m_DiscoverAtNaturalWonderBaseChance;
}

// Linux XP2 RVA 0x2dcec40
int32 GameCore::Definition::SecretSociety::GetDiscoverAtBarbarianCampBaseChance() const {
    return m_DiscoverAtBarbarianCampBaseChance;
}

// Linux XP2 RVA 0x2dcec50
int32 GameCore::Definition::SecretSociety::GetDiscoverAtCityStateBaseChance() const {
    return m_DiscoverAtCityStateBaseChance;
}

// Linux XP2 RVA 0x2dcec60
int32 GameCore::Definition::SecretSociety::GetDiscoverAtGoodyHutBaseChance() const {
    return m_DiscoverAtGoodyHutBaseChance;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217750
void SecretSociety::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}

// Linux XP2 RVA 0x2217770
void SecretSociety::SetDiscoveryText(const char * discoveryText) {
    if (discoveryText) m_DiscoveryText = discoveryText;
    else m_DiscoveryText.Empty();
}

// Linux XP2 RVA 0x2217790
void SecretSociety::SetGovernorType(const char * governorType) {
    if (governorType) m_GovernorType = governorType;
    else m_GovernorType.Clear();
}

// Linux XP2 RVA 0x22177f0
void SecretSociety::SetIconString(const char * iconString) {
    if (iconString) m_IconString = iconString;
    else m_IconString.Empty();
}

// Linux XP2 RVA 0x2217810
void SecretSociety::SetMembershipText(const char * membershipText) {
    if (membershipText) m_MembershipText = membershipText;
    else m_MembershipText.Empty();
}

// Linux XP2 RVA 0x2217830
void SecretSociety::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2217850
void SecretSociety::SetSecretSocietyType(const char * secretSocietyType) {
    if (secretSocietyType) {
        m_SecretSocietyType = secretSocietyType;
        m_SecretSocietyTypeHash = GameCore::Utilities::MakeHash(secretSocietyType);
    } else {
        m_SecretSocietyType.Empty();
        m_SecretSocietyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2217890
void SecretSociety::SetSmallIcon(const char * smallIcon) {
    if (smallIcon) m_SmallIcon = smallIcon;
    else m_SmallIcon.Empty();
}

// Linux XP2 RVA 0x231e370
void SecretSociety::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e3a0
const char * SecretSociety::GetTypeName() const {
    return m_SecretSocietyType.c_str();
}

// Linux XP2 RVA 0x2320f60
void SecretSociety::SetGovernorReference(const GameCore::Definition::Governor * governorReference) { m_GovernorReference = governorReference; }

// Linux XP2 RVA 0x295d800
const char * SecretSociety::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2dceba0
const GameCore::Definition::Governor * SecretSociety::GetGovernorReference() const { return m_GovernorReference; }

// Linux XP2 RVA 0x226e250
SecretSociety::SecretSociety() = default;

// Linux XP2 RVA 0x2280370
// Linux XP2 RVA 0x22803e0
SecretSociety::~SecretSociety() = default;

} // namespace GameCore::Definition
