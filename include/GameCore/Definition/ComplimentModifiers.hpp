#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class ComplimentModifiers : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f0a90
    void SetCommemorationType(const char * commemorationType);
    // XP2 declaration 0x21f0ab0
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x222af10
    ComplimentModifiers();
    // XP2 declaration 0x222af70
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227a320
    // XP2 declaration 0x227a350
    virtual ~ComplimentModifiers();
    // XP2 declaration 0x228b7a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22ba170
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b530
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_CommemorationType;  // 0x18
    std::string m_ModifierId;  // 0x20
};

} // namespace GameCore::Definition
