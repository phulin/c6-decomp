#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class Type : public GameCore::Definition::IProperties {
public:
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetHash(std::int32_t hash);

    void SetKind(const char * kind);
    void SetType(const char * type);
    Type();
    virtual ~Type();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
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
