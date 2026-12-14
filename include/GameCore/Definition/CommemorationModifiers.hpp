#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class CommemorationModifiers : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x228b420
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x222a980
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b9650
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // XP2 declaration 0x21f0490
    void SetCommemorationType(const char * commemorationType);
    // XP2 declaration 0x21f04b0
    void SetModifierId(const char * modifierId);
    CommemorationModifiers();
    virtual ~CommemorationModifiers();
    // XP2 declaration 0x231b4c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_CommemorationType;  // 0x18
    std::string m_ModifierId;  // 0x20
};

} // namespace GameCore::Definition
