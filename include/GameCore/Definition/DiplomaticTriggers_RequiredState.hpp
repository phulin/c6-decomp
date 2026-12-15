#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class DiplomaticTriggers_RequiredState : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetStateReference(const DiplomaticState* stateReference);

    void SetRequiredState(const char * requiredState);
    void SetTriggerType(const char * triggerType);
    DiplomaticTriggers_RequiredState();
    virtual ~DiplomaticTriggers_RequiredState();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const DiplomaticState* state_reference() const;
private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_RequiredState;  // 0x18
    std::string m_TriggerType;  // 0x20
    const DiplomaticState* m_StateReference;  // 0x28
};

} // namespace GameCore::Definition
