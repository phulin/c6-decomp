#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class Type : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2273310
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x230eeb0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x230f3e0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TypeHash; }
    // Linux XP2 RVA 0x2273320
    void SetHash(std::int32_t hash) { m_Hash = hash; }

    // XP2 declaration 0x221ae00
    void SetKind(const char * kind);
    // XP2 declaration 0x221ae20
    void SetType(const char * type);
    Type();
    virtual ~Type();
    // XP2 declaration 0x231ec40
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ec70
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_TypeHash;  // 0x18
    std::int32_t m_Hash;  // 0x1c
    std::string m_Kind;  // 0x20
    std::string m_Type;  // 0x28
};

} // namespace GameCore::Definition
