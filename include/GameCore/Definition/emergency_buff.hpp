#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class EmergencyBuff : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const EmergencyAlliance* m_EmergencyRef{};

    // Linux XP2 RVA 0x228fd70
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2231a00
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c65e0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2290c30
    void SetEmergencyRef(const EmergencyAlliance* emergencyRef) { m_EmergencyRef = emergencyRef; }

    std::string m_ModifierID{};

    // Linux XP2 RVA 0x2939100
    [[nodiscard]] const char* GetModifierID() const { return m_ModifierID.c_str(); }

    std::uint32_t m_ModifierIDHash{};

    // Linux XP2 RVA 0x2939130
    [[nodiscard]] std::uint32_t GetModifierIDHash() const { return m_ModifierIDHash; }

    // XP2 declaration 0x21f65b0
    void SetDescription(const char * description);
    // XP2 declaration 0x21f6610
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x21f6650
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x2231980
    static void Construct();
    // XP2 declaration 0x227b530
    // XP2 declaration 0x227b570
    void Destruct();
    // XP2 declaration 0x231bc20
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x272e920
    const char * GetDescription() const;
};
}
