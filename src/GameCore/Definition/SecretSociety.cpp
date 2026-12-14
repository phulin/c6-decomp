#include "GameCore/Definition/SecretSociety.hpp"
#include "c6/initialization/make_hash.hpp"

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
    m_SecretSocietyTypeHash = secretSocietyType ? c6::initialization::MakeHash(secretSocietyType) : 0;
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

// XP2 pending 0x231e370
void SecretSociety::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e370: push   r14
    0x231e372: push   rbx
    0x231e373: push   rax
    0x231e374: mov    r14,rsi
    0x231e377: mov    rbx,rdi
    0x231e37a: call   1e52ba0 <GameCore::Definition::SecretSociety::GetTypeName() const@plt>
    0x231e37f: mov    rdi,rbx
    0x231e382: mov    rsi,r14
    0x231e385: mov    rdx,rax
    0x231e388: add    rsp,0x8
    0x231e38c: pop    rbx
    0x231e38d: pop    r14
    0x231e38f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231e370);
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
