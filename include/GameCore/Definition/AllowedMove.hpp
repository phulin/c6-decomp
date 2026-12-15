#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class AllowedMove : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetIsIsHomeland(bool isHomeland);
    void SetIsIsTactical(bool isTactical);
    void SetValue(std::int32_t value);

    void SetAllowedMoveType(const char * allowedMoveType);
    AllowedMove();
    virtual ~AllowedMove();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_AllowedMoveTypeHash;  // 0x18
    std::int32_t m_Value;  // 0x1c
    std::string m_AllowedMoveType;  // 0x20
    bool m_IsHomeland;  // 0x28
    bool m_IsTactical;  // 0x28
};

} // namespace GameCore::Definition
