#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class UnitAiType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x214f220
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x2159a40
    uint32_t GetAiTypeHash() const;
    // XP2 declaration 0x21a6270
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x21c1410
    // DWARF: GameCore::Optional<bool> IsPriority() const;
    xp2::Type<"GameCore::Optional<bool>"> IsPriority() const;
    // XP2 declaration 0x221c640
    void SetAiType(const char * aiType);
    // XP2 declaration 0x22755f0
    UnitAiType();
    // XP2 declaration 0x2275650
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2275660
    // DWARF: void SetIsPriority(const GameCore::Optional<bool> & priority);
    void SetIsPriority(const xp2::Type<"GameCore::Optional<bool>"> & priority);
    // XP2 declaration 0x2275670
    // DWARF: void SetTypeValue(const GameCore::Optional<int> & typeValue);
    void SetTypeValue(const xp2::Type<"GameCore::Optional<int>"> & typeValue);
    // XP2 declaration 0x2281580
    // XP2 declaration 0x22815b0
    virtual ~UnitAiType();
    // XP2 declaration 0x2312b80
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ef20
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ef50
    const char * GetTypeName() const;
    // XP2 declaration 0x2324d90
    int32_t GetDatabaseRowId() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_AiTypeHash;  // 0x18
    std::optional<std::int32_t> m_TypeValue;  // 0x1c
    std::string m_AiType;  // 0x28
    std::optional<bool> m_Priority;  // 0x30
};

} // namespace GameCore::Definition
