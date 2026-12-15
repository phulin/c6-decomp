#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217750
void SecretSociety::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2217770
void SecretSociety::SetDiscoveryText(const char* discoveryText) {
    m_DiscoveryText = discoveryText ? discoveryText : "";
}

// Linux XP2 RVA 0x2217790
void SecretSociety::SetGovernorType(const char* governorType) {
    if (governorType) m_GovernorType = governorType;
    else m_GovernorType.reset();
}

// Linux XP2 RVA 0x22177f0
void SecretSociety::SetIconString(const char* iconString) {
    m_IconString = iconString ? iconString : "";
}

// Linux XP2 RVA 0x2217810
void SecretSociety::SetMembershipText(const char* membershipText) {
    m_MembershipText = membershipText ? membershipText : "";
}

// Linux XP2 RVA 0x2217830
void SecretSociety::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2217850
void SecretSociety::SetSecretSocietyType(const char* secretSocietyType) {
    m_SecretSocietyType = secretSocietyType ? secretSocietyType : "";
    m_SecretSocietyTypeHash = secretSocietyType ? GameCore::Utilities::MakeHash(secretSocietyType) : 0;
}

// Linux XP2 RVA 0x2217890
void SecretSociety::SetSmallIcon(const char* smallIcon) {
    m_SmallIcon = smallIcon ? smallIcon : "";
}

// Linux XP2 RVA 0x226e250
SecretSociety::SecretSociety() = default;

// Linux XP2 RVA 0x2280370
// Linux XP2 RVA 0x22803e0
SecretSociety::~SecretSociety() = default;

// Linux XP2 RVA 0x231e370
void SecretSociety::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e3a0
const char* SecretSociety::GetTypeName() const {
    return m_SecretSocietyType.c_str();
}

// Linux XP2 RVA 0x295d800
const char* SecretSociety::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2295350
    [[nodiscard]] std::int32_t SecretSociety::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226e370
    void SecretSociety::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2118ee0
    [[nodiscard]] std::uint32_t SecretSociety::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2304480
    void SecretSociety::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x23049a0
    [[nodiscard]] std::uint32_t SecretSociety::GetTypeHash() const { return m_SecretSocietyTypeHash; }

    // Linux XP2 RVA 0x2dcec40
    [[nodiscard]] std::int32_t SecretSociety::GetDiscoverAtBarbarianCampBaseChance() const { return m_DiscoverAtBarbarianCampBaseChance; }

    // Linux XP2 RVA 0x226e380
    void SecretSociety::SetDiscoverAtBarbarianCampBaseChance(std::int32_t discoverAtBarbarianCampBaseChance) { m_DiscoverAtBarbarianCampBaseChance = discoverAtBarbarianCampBaseChance; }

    // Linux XP2 RVA 0x2dcec50
    [[nodiscard]] std::int32_t SecretSociety::GetDiscoverAtCityStateBaseChance() const { return m_DiscoverAtCityStateBaseChance; }

    // Linux XP2 RVA 0x226e390
    void SecretSociety::SetDiscoverAtCityStateBaseChance(std::int32_t discoverAtCityStateBaseChance) { m_DiscoverAtCityStateBaseChance = discoverAtCityStateBaseChance; }

    // Linux XP2 RVA 0x2dcec60
    [[nodiscard]] std::int32_t SecretSociety::GetDiscoverAtGoodyHutBaseChance() const { return m_DiscoverAtGoodyHutBaseChance; }

    // Linux XP2 RVA 0x226e3a0
    void SecretSociety::SetDiscoverAtGoodyHutBaseChance(std::int32_t discoverAtGoodyHutBaseChance) { m_DiscoverAtGoodyHutBaseChance = discoverAtGoodyHutBaseChance; }

    // Linux XP2 RVA 0x2dcec30
    [[nodiscard]] std::int32_t SecretSociety::GetDiscoverAtNaturalWonderBaseChance() const { return m_DiscoverAtNaturalWonderBaseChance; }

    // Linux XP2 RVA 0x226e3b0
    void SecretSociety::SetDiscoverAtNaturalWonderBaseChance(std::int32_t discoverAtNaturalWonderBaseChance) { m_DiscoverAtNaturalWonderBaseChance = discoverAtNaturalWonderBaseChance; }

    // Linux XP2 RVA 0x2dceba0
    [[nodiscard]] const Governor* SecretSociety::GetGovernorReference() const { return m_GovernorReference; }

    // Linux XP2 RVA 0x2320f60
    void SecretSociety::SetGovernorReference(const Governor* governorReference) { m_GovernorReference = governorReference; }

}
