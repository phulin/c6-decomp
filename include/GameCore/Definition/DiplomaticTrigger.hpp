#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/References.hpp"

#include <string>

namespace GameCore::Definition {

class DiplomaticTrigger : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] const DiplomaticStateReferenceCollection& GetRequiredStateCollection() const;
    void SetRequiredStateCollection(DiplomaticStateReferenceCollection&& requiredStateCollection);

    void SetTriggerType(const char * triggerType);
    DiplomaticTrigger();
    virtual ~DiplomaticTrigger();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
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
