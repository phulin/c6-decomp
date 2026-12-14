#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"
#include "GameCore/Definition/references.hpp"

#include <string>

namespace GameCore::Definition {

class DiplomaticTrigger : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2096d50
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x2097240
    const GameCore::Definition::DiplomaticStateReferenceCollection & GetRequiredStateCollection() const;
    // XP2 declaration 0x21f3c00
    void SetTriggerType(const char * triggerType);
    // XP2 declaration 0x222d3f0
    DiplomaticTrigger();
    // XP2 declaration 0x222d440
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227a9e0
    // XP2 declaration 0x227aa10
    virtual ~DiplomaticTrigger();
    // XP2 declaration 0x228ca70
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228ca90
    void SetRequiredStateCollection(GameCore::Definition::DiplomaticStateReferenceCollection && requiredStateCollection);
    // XP2 declaration 0x22c04f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22c0a10
    uint32_t GetTypeHash() const;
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
