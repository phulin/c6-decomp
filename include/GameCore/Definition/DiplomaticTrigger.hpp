#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"
#include "GameCore/Definition/references.hpp"

#include <string>

namespace GameCore::Definition {

class DiplomaticTrigger : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x228ca70
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x222d440
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2096d50
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22c04f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22c0a10
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TriggerTypeHash; }
    // Linux XP2 RVA 0x2097240
    [[nodiscard]] const DiplomaticStateReferenceCollection& GetRequiredStateCollection() const { return m_RequiredStateCollection; }
    // Linux XP2 RVA 0x228ca90
    void SetRequiredStateCollection(DiplomaticStateReferenceCollection&& requiredStateCollection) { m_RequiredStateCollection = std::move(requiredStateCollection); }

    // XP2 declaration 0x21f3c00
    void SetTriggerType(const char * triggerType);
    DiplomaticTrigger();
    virtual ~DiplomaticTrigger();
    // XP2 declaration 0x231b910
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b940
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_TriggerTypeHash;  // 0x18
    std::string m_TriggerType;  // 0x20
    DiplomaticStateReferenceCollection m_RequiredStateCollection;  // 0x28
};

} // namespace GameCore::Definition
