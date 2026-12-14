#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205320
void Policy::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x2205380
void Policy::SetGovernmentSlotType(const char* governmentSlotType) {
    m_GovernmentSlotType = governmentSlotType ? governmentSlotType : "";
}

// Linux XP2 RVA 0x22053a0
void Policy::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22053c0
void Policy::SetPolicyType(const char* policyType) {
    m_PolicyType = policyType ? policyType : "";
    m_PolicyTypeHash = policyType ? GameCore::Utilities::MakeHash(policyType) : 0;
}

// Linux XP2 RVA 0x2205400
void Policy::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x2205460
void Policy::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x2241660
Policy::Policy() = default;

// Linux XP2 RVA 0x227e890
// Linux XP2 RVA 0x227e8f0
Policy::~Policy() = default;

// Linux XP2 RVA 0x231d450
void Policy::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2849c90
const char* Policy::GetGovernmentSlotType() const {
    return m_GovernmentSlotType.c_str();
}

// Linux XP2 RVA 0x295ba60
const char* Policy::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
