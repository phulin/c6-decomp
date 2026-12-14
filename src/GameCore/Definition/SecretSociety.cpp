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
