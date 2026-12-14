#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class SavingType : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x210d560
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226dc00
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x210d550
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x23020d0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x23025f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_SavingTypeHash; }

    // XP2 declaration 0x2216ec0
    void SetSavingType(const char * savingType);
    SavingType();
    virtual ~SavingType();
    // XP2 declaration 0x231e1c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e1f0
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_SavingTypeHash;  // 0x18
    std::string m_SavingType;  // 0x20
};

} // namespace GameCore::Definition
