#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class DiplomaticTriggers_RequiredState : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x228cc10
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x222da80
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c0ff0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x228cc30
    void SetStateReference(const DiplomaticState* stateReference) { m_StateReference = stateReference; }

    // XP2 declaration 0x21f3eb0
    void SetRequiredState(const char * requiredState);
    // XP2 declaration 0x21f3ed0
    void SetTriggerType(const char * triggerType);
    DiplomaticTriggers_RequiredState();
    virtual ~DiplomaticTriggers_RequiredState();
    // XP2 declaration 0x231b960
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_RequiredState;  // 0x18
    std::string m_TriggerType;  // 0x20
    const DiplomaticState* m_StateReference;  // 0x28
};

} // namespace GameCore::Definition
