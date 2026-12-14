#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class SettlementPreference : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x210a4a0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226e500
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x210a490
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2304ca0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x23051c0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_PreferenceTypeHash; }

    // XP2 declaration 0x2217ac0
    void SetPreferenceType(const char * preferenceType);
    SettlementPreference();
    virtual ~SettlementPreference();
    // XP2 declaration 0x231e3d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e400
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_PreferenceTypeHash;  // 0x18
    std::optional<std::string> m_PreferenceType;  // 0x20
};

} // namespace GameCore::Definition
