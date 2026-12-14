#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class Flavor : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f9970
    void SetFlavorType(const char * flavorType);
    // XP2 declaration 0x2235050
    Flavor();
    // XP2 declaration 0x2235090
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227c090
    // XP2 declaration 0x227c0c0
    virtual ~Flavor();
    // XP2 declaration 0x22cd590
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22cdac0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231c0a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c0d0
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_FlavorTypeHash;  // 0x18
    std::string m_FlavorType;  // 0x20
};

} // namespace GameCore::Definition
