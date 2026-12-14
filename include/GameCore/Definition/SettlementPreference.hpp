#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class SettlementPreference : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x210a490
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x210a4a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2217ac0
    void SetPreferenceType(const char * preferenceType);
    // XP2 declaration 0x226e4c0
    SettlementPreference();
    // XP2 declaration 0x226e500
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2280400
    // XP2 declaration 0x2280430
    virtual ~SettlementPreference();
    // XP2 declaration 0x2304ca0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x23051c0
    uint32_t GetTypeHash() const;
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
