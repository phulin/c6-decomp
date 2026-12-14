#include "GameCore/Definition/EmergencyText.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f7570
void EmergencyText::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f75d0
void EmergencyText::SetDescriptionShorter(const char* descriptionShorter) {
    if (descriptionShorter) m_DescriptionShorter = descriptionShorter;
    else m_DescriptionShorter.reset();
}

// Linux XP2 RVA 0x21f7630
void EmergencyText::SetExtraEffects(const char* extraEffects) {
    if (extraEffects) m_ExtraEffects = extraEffects;
    else m_ExtraEffects.reset();
}

// Linux XP2 RVA 0x21f7690
void EmergencyText::SetExtraFailureRewards(const char* extraFailureRewards) {
    if (extraFailureRewards) m_ExtraFailureRewards = extraFailureRewards;
    else m_ExtraFailureRewards.reset();
}

// Linux XP2 RVA 0x21f76f0
void EmergencyText::SetExtraRewards(const char* extraRewards) {
    if (extraRewards) m_ExtraRewards = extraRewards;
    else m_ExtraRewards.reset();
}

// Linux XP2 RVA 0x21f7750
void EmergencyText::SetFlavor(const char* flavor) {
    if (flavor) m_Flavor = flavor;
    else m_Flavor.reset();
}

// Linux XP2 RVA 0x21f77b0
void EmergencyText::SetType(const char* type) {
    m_Type = type ? type : "";
    m_TypeHash = type ? c6::initialization::MakeHash(type) : 0;
}

// Linux XP2 RVA 0x2231fb0
EmergencyText::EmergencyText() = default;

// Linux XP2 RVA 0x227b6f0
// Linux XP2 RVA 0x227b750
EmergencyText::~EmergencyText() = default;

// XP2 pending 0x231bd60
void EmergencyText::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bd60: push   r14
    0x231bd62: push   rbx
    0x231bd63: push   rax
    0x231bd64: mov    r14,rsi
    0x231bd67: mov    rbx,rdi
    0x231bd6a: call   1ef4390 <GameCore::Definition::EmergencyText::GetTypeName() const@plt>
    0x231bd6f: mov    rdi,rbx
    0x231bd72: mov    rsi,r14
    0x231bd75: mov    rdx,rax
    0x231bd78: add    rsp,0x8
    0x231bd7c: pop    rbx
    0x231bd7d: pop    r14
    0x231bd7f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231bd60);
}

// Linux XP2 RVA 0x231bd90
const char* EmergencyText::GetTypeName() const {
    return m_Type.c_str();
}

// Linux XP2 RVA 0x272ea40
const char* EmergencyText::GetDescription() const {
    return m_Description ? m_Description->c_str() : nullptr;
}

// Linux XP2 RVA 0x272ea70
const char* EmergencyText::GetDescriptionShorter() const {
    return m_DescriptionShorter ? m_DescriptionShorter->c_str() : nullptr;
}

// Linux XP2 RVA 0x272ebd0
const char* EmergencyText::GetFlavor() const {
    return m_Flavor ? m_Flavor->c_str() : nullptr;
}

// Linux XP2 RVA 0x272ec00
const char* EmergencyText::GetExtraEffects() const {
    return m_ExtraEffects ? m_ExtraEffects->c_str() : nullptr;
}

// Linux XP2 RVA 0x272ec30
const char* EmergencyText::GetExtraRewards() const {
    return m_ExtraRewards ? m_ExtraRewards->c_str() : nullptr;
}

} // namespace GameCore::Definition
