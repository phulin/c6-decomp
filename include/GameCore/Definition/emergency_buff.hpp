#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class EmergencyBuff : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_EmergencyTypeHash{};
    std::uint32_t m_ModifierIDHash{};
    std::string m_EmergencyType{};
    std::string m_ModifierID{};
    std::optional<std::string> m_Description{};
    const EmergencyAlliance* m_EmergencyRef{};

    // Linux XP2 RVA 0x228fd70
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2231a00
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c65e0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2290c30
    void SetEmergencyRef(const EmergencyAlliance* emergencyRef) { m_EmergencyRef = emergencyRef; }

    // Linux XP2 RVA 0x2939100
    [[nodiscard]] const char* GetModifierID() const { return m_ModifierID.c_str(); }

    // Linux XP2 RVA 0x2939130
    [[nodiscard]] std::uint32_t GetModifierIDHash() const { return m_ModifierIDHash; }

    void SetDescription(const char * description);
    void SetEmergencyType(const char * emergencyType);
    void SetModifierID(const char * modifierID);
    EmergencyBuff();
    ~EmergencyBuff() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    const char * GetDescription() const;
};
}
