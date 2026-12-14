#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Policy : public IProperties {
public:
    std::optional<bool> m_RequiresGovernmentUnlock{};

    // Linux XP2 RVA 0x2a80e60
    [[nodiscard]] std::optional<bool> IsRequiresGovernmentUnlock() const { return m_RequiresGovernmentUnlock; }

    std::string m_PolicyType{};
    bool m_ExplicitUnlock{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};
    const GovernmentSlot* m_SlotReference{};

    // Linux XP2 RVA 0x203b140
    [[nodiscard]] const char* GetPolicyType() const { return m_PolicyType.c_str(); }
    // Linux XP2 RVA 0x20368f0
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x26ae220
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x2036800
    [[nodiscard]] const GovernmentSlot* GetSlotReference() const { return m_SlotReference; }
    // Linux XP2 RVA 0x231d480
    [[nodiscard]] const char* GetTypeName() const { return m_PolicyType.c_str(); }
    // Linux XP2 RVA 0x2a80e50
    [[nodiscard]] bool IsExplicitUnlock() const { return m_ExplicitUnlock; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_PolicyTypeHash{};

    // Linux XP2 RVA 0x20364d0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x21d5fb0
    [[nodiscard]] std::uint32_t GetPolicyTypeHash() const { return m_PolicyTypeHash; }
    // Linux XP2 RVA 0x2036890
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_PolicyTypeHash; }

public:
    // XP2 declaration 0x210c7d0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2205320
    void SetDescription(const char * description);
    // XP2 declaration 0x2205380
    void SetGovernmentSlotType(const char * governmentSlotType);
    // XP2 declaration 0x22053a0
    void SetName(const char * name);
    // XP2 declaration 0x22053c0
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x2205400
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2205460
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2241660
    static void Construct();
    // XP2 declaration 0x2241750
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2241760
    void SetIsExplicitUnlock(bool explicitUnlock);
    // XP2 declaration 0x2241770
    // DWARF: void SetIsRequiresGovernmentUnlock(const GameCore::Optional<bool> & requiresGovernmentUnlock);
    void SetIsRequiresGovernmentUnlock(const ::xp2::Type<"GameCore::Optional<bool>"> & requiresGovernmentUnlock);
    // XP2 declaration 0x227e890
    // XP2 declaration 0x227e8f0
    void Destruct();
    // XP2 declaration 0x229aa20
    void SetPolicyModifiers(GameCore::Definition::PolicyModifierReferenceCollection && policyModifiers);
    // XP2 declaration 0x229aae0
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x229ab10
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x229ab40
    void SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference);
    // XP2 declaration 0x22ef820
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d450
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2849c90
    const char * GetGovernmentSlotType() const;
    // XP2 declaration 0x295ba60
    const char * GetName() const;
};
}
