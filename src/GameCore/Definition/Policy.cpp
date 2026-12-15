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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x210c7d0
    [[nodiscard]] std::int32_t Policy::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2241750
    void Policy::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ef820
    void Policy::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2241760
    void Policy::SetIsExplicitUnlock(bool explicitUnlock) { m_ExplicitUnlock = explicitUnlock; }

    // Linux XP2 RVA 0x2241770
    void Policy::SetIsRequiresGovernmentUnlock(const std::optional<bool>& requiresGovernmentUnlock) { m_RequiresGovernmentUnlock = requiresGovernmentUnlock; }

    // Linux XP2 RVA 0x229aa20
    void Policy::SetPolicyModifiers(PolicyModifierReferenceCollection&& policyModifiers) { m_PolicyModifiers = std::move(policyModifiers); }

    // Linux XP2 RVA 0x229aae0
    void Policy::SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

    // Linux XP2 RVA 0x229ab10
    void Policy::SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    // Linux XP2 RVA 0x229ab40
    void Policy::SetSlotReference(const GovernmentSlot* slotReference) { m_SlotReference = slotReference; }

    // Linux XP2 RVA 0x2a80e60
    [[nodiscard]] std::optional<bool> Policy::IsRequiresGovernmentUnlock() const { return m_RequiresGovernmentUnlock; }

    // Linux XP2 RVA 0x203b140
    [[nodiscard]] const char* Policy::GetPolicyType() const { return m_PolicyType.c_str(); }

    // Linux XP2 RVA 0x20368f0
    [[nodiscard]] const Civic* Policy::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

    // Linux XP2 RVA 0x26ae220
    [[nodiscard]] const Technology* Policy::GetPrereqTechReference() const { return m_PrereqTechReference; }

    // Linux XP2 RVA 0x2036800
    [[nodiscard]] const GovernmentSlot* Policy::GetSlotReference() const { return m_SlotReference; }

    // Linux XP2 RVA 0x231d480
    [[nodiscard]] const char* Policy::GetTypeName() const { return m_PolicyType.c_str(); }

    // Linux XP2 RVA 0x2a80e50
    [[nodiscard]] bool Policy::IsExplicitUnlock() const { return m_ExplicitUnlock; }

    // Linux XP2 RVA 0x20364d0
    [[nodiscard]] std::uint32_t Policy::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x21d5fb0
    [[nodiscard]] std::uint32_t Policy::GetPolicyTypeHash() const { return m_PolicyTypeHash; }

    // Linux XP2 RVA 0x2036890
    [[nodiscard]] std::uint32_t Policy::GetTypeHash() const { return m_PolicyTypeHash; }

}
